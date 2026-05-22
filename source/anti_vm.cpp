#include "anti_vm.h"
#include "utils.h"
#include <string>
#include <vector>
#include <tlhelp32.h>
#include <iphlpapi.h>
#include <algorithm>

#pragma comment(lib, "iphlpapi.lib")

// ============================================================
// METHOD 1: Artifact-based Anti-VM Detection
// ============================================================

/**
 * CheckVM_Registry()
 * 
 * Kiểm tra sự tồn tại của registry keys đặc trưng
 * của các phần mềm ảo hoá phổ biến.
 * 
 * Nguyên lý: Khi cài VMware Tools, VirtualBox Guest Additions,
 * hoặc Hyper-V Integration Services, các phần mềm này tạo
 * registry keys đặc trưng. Nếu tìm thấy → đang trong VM.
 * 
 * Registry paths kiểm tra:
 * - VMware: HKLM\SOFTWARE\VMware, Inc.\VMware Tools
 * - VirtualBox: HKLM\SOFTWARE\Oracle\VirtualBox Guest Additions
 * - Hyper-V: HKLM\SOFTWARE\Microsoft\Virtual Machine\Guest\Parameters
 * - QEMU: HKLM\HARDWARE\DEVICEMAP\Scsi\Scsi Port 0\Scsi Bus 0\Target Id 0\Logical Unit Id 0 (Identifier chứa "QEMU")
 */
bool CheckVM_Registry()
{
    // Danh sách registry key CHỈ tồn tại BÊN TRONG VM guest
    // Lưu ý: KHÔNG check Hyper-V (máy thật bật WSL/Docker)
    // KHÔNG check vmci/vmhgfs (VMware Workstation cài trên host cũng có)
    const wchar_t* vmRegKeys[] = {
        // VMware Guest — chỉ có khi cài VMware Tools bên trong VM
        L"SOFTWARE\\VMware, Inc.\\VMware Tools",
        // VirtualBox Guest — chỉ có khi cài Guest Additions
        L"SOFTWARE\\Oracle\\VirtualBox Guest Additions",
        // Parallels Guest
        L"SOFTWARE\\Parallels\\Parallels Tools",
    };

    HKEY hKey;
    for (const auto& keyPath : vmRegKeys)
    {
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, keyPath, 0, KEY_READ, &hKey) == ERROR_SUCCESS)
        {
            RegCloseKey(hKey);
            DebugLogf(L"[VM] Registry key found: %s", keyPath);
            return true;
        }
    }

    // Service keys — CHỈ kiểm tra các service guest-only
    // (VBoxGuest, VBoxVideo, vmmouse, VMTools)
    // KHÔNG check vmci, vmhgfs vì VMware Workstation host cũng tạo
    const wchar_t* vmServiceKeys[] = {
        L"SYSTEM\\CurrentControlSet\\Services\\VBoxGuest",
        L"SYSTEM\\CurrentControlSet\\Services\\VBoxMouse",
        L"SYSTEM\\CurrentControlSet\\Services\\VBoxSF",
        L"SYSTEM\\CurrentControlSet\\Services\\VBoxVideo",
        L"SYSTEM\\CurrentControlSet\\Services\\vmmouse",
        L"SYSTEM\\CurrentControlSet\\Services\\VMTools",
    };

    for (const auto& keyPath : vmServiceKeys)
    {
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, keyPath, 0, KEY_READ, &hKey) == ERROR_SUCCESS)
        {
            RegCloseKey(hKey);
            DebugLogf(L"[VM] Service registry key found: %s", keyPath);
            return true;
        }
    }

    return false;
}

/**
 * CheckVM_Process()
 * 
 * Kiểm tra các process đang chạy có phải là tool VM không.
 * 
 * Nguyên lý: VMware Tools, VirtualBox Guest Additions, etc.
 * chạy các process dịch vụ liên tục. Nếu phát hiện các
 * process này → đang trong VM.
 * 
 * Process kiểm tra:
 * - VMware: vmtoolsd.exe, vmwaretray.exe, vmacthlp.exe
 * - VirtualBox: VBoxService.exe, VBoxTray.exe
 * - QEMU: qemu-ga.exe
 */
bool CheckVM_Process()
{
    // Lưu ý: KHÔNG check vmcompute.exe (Hyper-V) vì máy thật
    // Windows 10/11 có bật WSL/Docker sẽ có process này
    const wchar_t* vmProcesses[] = {
        // VMware
        L"vmtoolsd.exe",
        L"vmwaretray.exe",
        L"vmacthlp.exe",
        L"vmware.exe",
        // VirtualBox
        L"VBoxService.exe",
        L"VBoxTray.exe",
        // QEMU
        L"qemu-ga.exe",
    };

    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnapshot == INVALID_HANDLE_VALUE)
        return false;

    PROCESSENTRY32W pe32;
    pe32.dwSize = sizeof(PROCESSENTRY32W);

    if (Process32FirstW(hSnapshot, &pe32))
    {
        do
        {
            for (const auto& vmProc : vmProcesses)
            {
                if (_wcsicmp(pe32.szExeFile, vmProc) == 0)
                {
                    CloseHandle(hSnapshot);
                    DebugLogf(L"[VM] VM process found: %s", vmProc);
                    return true; // Tìm thấy process VM
                }
            }
        } while (Process32NextW(hSnapshot, &pe32));
    }

    CloseHandle(hSnapshot);
    return false;
}

/**
 * CheckVM_MACAddress()
 * 
 * Kiểm tra MAC address prefix (OUI) đặc trưng của VM.
 * 
 * Nguyên lý: Mỗi hãng ảo hoá có OUI riêng cho NIC ảo.
 * - VMware: 00:0C:29, 00:50:56, 00:05:69
 * - VirtualBox: 08:00:27
 * - Hyper-V: 00:15:5D
 * - Parallels: 00:1C:42
 * - QEMU/KVM: 52:54:00
 */
bool CheckVM_MACAddress()
{
    // OUI prefixes của VM (3 bytes đầu)
    // Lưu ý: Loại bỏ Hyper-V OUI (00:15:5D)
    const BYTE vmOUI[][3] = {
        {0x00, 0x0C, 0x29}, // VMware
        {0x00, 0x50, 0x56}, // VMware
        {0x00, 0x05, 0x69}, // VMware
        {0x08, 0x00, 0x27}, // VirtualBox
        {0x00, 0x1C, 0x42}, // Parallels
        {0x52, 0x54, 0x00}, // QEMU/KVM
    };

    ULONG bufLen = 0;
    GetAdaptersInfo(NULL, &bufLen);
    if (bufLen == 0) return false;

    std::vector<BYTE> buffer(bufLen);
    PIP_ADAPTER_INFO pAdapterInfo = (PIP_ADAPTER_INFO)buffer.data();

    if (GetAdaptersInfo(pAdapterInfo, &bufLen) != ERROR_SUCCESS)
        return false;

    // Logic: chỉ coi là VM nếu TẤT CẢ NIC đều có VM OUI
    // Máy host có VMware cũng tạo VMnet adapter (VM OUI)
    // nhưng luôn có ít nhất 1 NIC vật lý (non-VM OUI)
    int totalAdapters = 0;
    int vmAdapters = 0;

    PIP_ADAPTER_INFO pAdapter = pAdapterInfo;
    while (pAdapter)
    {
        if (pAdapter->AddressLength >= 3)
        {
            totalAdapters++;
            bool isVmMAC = false;

            for (const auto& oui : vmOUI)
            {
                if (pAdapter->Address[0] == oui[0] &&
                    pAdapter->Address[1] == oui[1] &&
                    pAdapter->Address[2] == oui[2])
                {
                    isVmMAC = true;
                    break;
                }
            }

            if (isVmMAC)
                vmAdapters++;
        }
        pAdapter = pAdapter->Next;
    }

    // VM: tất cả adapter đều là VM OUI
    // Host: có ít nhất 1 adapter vật lý (non-VM OUI)
    if (totalAdapters > 0 && vmAdapters == totalAdapters)
    {
        DebugLogf(L"[VM] All %d adapters have VM MAC OUI", totalAdapters);
        return true;
    }

    return false;
}

// ============================================================
// METHOD 2: Behavior/Hardware-based Anti-VM Detection
// ============================================================

/**
 * CheckVM_DiskSize()
 * 
 * Kiểm tra dung lượng đĩa cứng.
 * 
 * Nguyên lý: Sandbox và VM thường được cấu hình với
 * đĩa cứng nhỏ (< 60GB) để tiết kiệm tài nguyên.
 * Máy thật thường có disk >= 100GB.
 * 
 * Ngưỡng: < 60GB → nghi ngờ VM/sandbox.
 */
bool CheckVM_DiskSize()
{
    ULARGE_INTEGER totalBytes;
    if (GetDiskFreeSpaceExW(L"C:\\", NULL, &totalBytes, NULL))
    {
        // Chuyển sang GB
        double totalGB = (double)totalBytes.QuadPart / (1024.0 * 1024.0 * 1024.0);
        return totalGB < 60.0; // Disk < 60GB → nghi ngờ VM
    }
    return false;
}

/**
 * CheckVM_RAM()
 * 
 * Kiểm tra tổng dung lượng RAM.
 * 
 * Nguyên lý: Máy phân tích/sandbox thường chỉ có 1-2GB RAM.
 * Máy thật hiện nay thường >= 4GB.
 * 
 * Ngưỡng: <= 2GB → nghi ngờ VM/sandbox.
 */
bool CheckVM_RAM()
{
    MEMORYSTATUSEX memInfo;
    memInfo.dwLength = sizeof(MEMORYSTATUSEX);
    if (GlobalMemoryStatusEx(&memInfo))
    {
        // Chuyển sang GB
        double totalGB = (double)memInfo.ullTotalPhys / (1024.0 * 1024.0 * 1024.0);
        return totalGB <= 2.0; // RAM <= 2GB → nghi ngờ VM
    }
    return false;
}

/**
 * CheckVM_CPUCores()
 * 
 * Kiểm tra số lượng CPU cores.
 * 
 * Nguyên lý: Sandbox thường chỉ cấu hình 1-2 core.
 * Máy thật thường có >= 4 cores.
 * 
 * Ngưỡng: <= 2 cores → nghi ngờ sandbox/VM.
 */
bool CheckVM_CPUCores()
{
    SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);
    return sysInfo.dwNumberOfProcessors <= 2;
}

// ============================================================
// Tổng hợp
// ============================================================

/**
 * IsVMDetected_Basic()
 * Bản basic: chỉ artifact-based (Method 1)
 * Kiểm tra registry + process
 */
bool IsVMDetected_Basic()
{
    if (CheckVM_Registry()) return true;
    if (CheckVM_Process()) return true;
    // MAC cũng thuộc artifact-based
    if (CheckVM_MACAddress()) return true;
    return false;
}

/**
 * IsVMDetected_Advanced()
 * Bản advanced: artifact + hardware checks (Method 1 + 2)
 */
bool IsVMDetected_Advanced()
{
    // Artifact-based
    if (CheckVM_Registry()) return true;
    if (CheckVM_Process()) return true;
    if (CheckVM_MACAddress()) return true;

    // Hardware/behavior-based
    if (CheckVM_DiskSize()) return true;
    if (CheckVM_RAM()) return true;
    if (CheckVM_CPUCores()) return true;

    return false;
}
