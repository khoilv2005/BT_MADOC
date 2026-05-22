/**
 * ============================================================
 * NT230 - Anti-Dynamic Analysis Demo
 * Nhóm: G10 Group
 * 
 * Chương trình demo các kỹ thuật chống phân tích động:
 * - Anti-debugging (API-based + Manual PEB + Timing)
 * - Anti-VM (Registry/Process/MAC + Disk/RAM/CPU)
 * - Anti-sandbox (Mouse movement + Sleep acceleration)
 * 
 * Logic:
 *   Nếu phát hiện môi trường phân tích → exit im lặng
 *   Nếu môi trường sạch → hiển thị MessageBox mã nhóm
 * 
 * Build:
 *   Basic:    cl /DBASIC_BUILD main.cpp ...
 *   Advanced: cl main.cpp ... (không define BASIC_BUILD)
 * ============================================================
 */

#include <windows.h>
#include "payload.h"
#include "anti_debug.h"
#include "anti_vm.h"
#include "anti_sandbox.h"
#include "utils.h"

/**
 * WinMain - Entry point (Windows subsystem, không có console)
 * 
 * Luồng xử lý:
 * 1. Kiểm tra anti-debugging
 * 2. Kiểm tra anti-VM
 * 3. Kiểm tra anti-sandbox
 * 4. Nếu phát hiện → exit im lặng
 * 5. Nếu sạch → chạy payload
 */
int WINAPI WinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPSTR lpCmdLine,
    _In_ int nCmdShow)
{
    // Không sử dụng các tham số này
    UNREFERENCED_PARAMETER(hInstance);
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(nCmdShow);

    // Phân tích command line để hỗ trợ test nhanh các module
    if (lpCmdLine != NULL && (strstr(lpCmdLine, "test-sleep") != NULL))
    {
        g_SimulateSleepSkip = true;
        DebugLog(L"[Test] Sleep skipping simulation enabled via command line.");
    }

    bool debuggerDetected = false;
    bool vmDetected = false;
    bool sandboxDetected = false;

    // ========================================================
    // STEP 1: Anti-Debugging Check
    // ========================================================
    DebugLog(L"=== Anti-Debugging Check ===");

    if (CheckDebugger_API_IsDebuggerPresent()) { debuggerDetected = true; }
    if (CheckDebugger_API_CheckRemote())       { debuggerDetected = true; }

#ifndef BASIC_BUILD
    // Bản Advanced: thêm Manual PEB + Timing
    if (CheckDebugger_Manual_PEB())            { debuggerDetected = true; }
    if (CheckDebugger_Timing())                { debuggerDetected = true; }
#endif

    // ========================================================
    // STEP 2: Anti-VM Check
    // Chạy từng check riêng lẻ để biết chính xác cái nào trigger
    // ========================================================
    DebugLog(L"=== Anti-VM Check ===");

    if (CheckVM_Registry())     { vmDetected = true; }
    if (CheckVM_Process())      { vmDetected = true; }
    if (CheckVM_MACAddress())   { vmDetected = true; }

#ifndef BASIC_BUILD
    // Bản Advanced thêm hardware checks
    if (CheckVM_DiskSize())     { vmDetected = true; }
    if (CheckVM_RAM())          { vmDetected = true; }
    if (CheckVM_CPUCores())     { vmDetected = true; }
#endif

    // ========================================================
    // STEP 3: Anti-Sandbox Check
    // ========================================================
    DebugLog(L"=== Anti-Sandbox Check ===");

    if (CheckSandbox_MouseMovement())       { sandboxDetected = true; }

#ifndef BASIC_BUILD
    // Bản Advanced: thêm sleep acceleration
    if (CheckSandbox_SleepAcceleration())   { sandboxDetected = true; }
#endif

    // ========================================================
    // STEP 4: Quyết định hành vi
    // ========================================================
    if (debuggerDetected || vmDetected || sandboxDetected)
    {
        // PHÁT HIỆN môi trường phân tích → exit im lặng, không chạy payload
        DebugLog(L"[!] Analysis environment detected!");
        DebugLog(L"[!] Exiting silently after detection...");
        ExitProcess(0);
    }
    else
    {
        // Môi trường SẠCH → chạy payload
        DebugLog(L"[+] Clean environment. Running payload...");
        
        // Hiển thị MessageBox mã nhóm
        RunPayload();

        // Mô phỏng lây nhiễm (tùy chọn, vô hại)
        SimulateInfection();
        
        DebugLog(L"[+] Payload executed successfully.");
    }

    return 0;
}
