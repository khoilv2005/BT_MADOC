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
    UNREFERENCED_PARAMETER(lpCmdLine);
    UNREFERENCED_PARAMETER(nCmdShow);

    bool isAnalysisEnvironment = false;

    // ========================================================
    // STEP 1: Anti-Debugging Check
    // ========================================================
    DebugLog(L"=== Anti-Debugging Check ===");

#ifdef BASIC_BUILD
    // Bản Basic: chỉ dùng Windows API
    if (IsDebuggerDetected_Basic())
    {
        DebugLog(L"[!] Debugger detected (Basic - API check)");
        isAnalysisEnvironment = true;
    }
#else
    // Bản Advanced: API + Manual PEB + Timing
    if (IsDebuggerDetected_Advanced())
    {
        DebugLog(L"[!] Debugger detected (Advanced - API + Manual)");
        isAnalysisEnvironment = true;
    }
#endif

    // ========================================================
    // STEP 2: Anti-VM Check
    // ========================================================
    if (!isAnalysisEnvironment)
    {
        DebugLog(L"=== Anti-VM Check ===");

#ifdef BASIC_BUILD
        // Bản Basic: chỉ artifact-based
        if (IsVMDetected_Basic())
        {
            DebugLog(L"[!] VM detected (Basic - Artifact check)");
            isAnalysisEnvironment = true;
        }
#else
        // Bản Advanced: artifact + hardware
        if (IsVMDetected_Advanced())
        {
            DebugLog(L"[!] VM detected (Advanced - Artifact + Hardware)");
            isAnalysisEnvironment = true;
        }
#endif
    }

    // ========================================================
    // STEP 3: Anti-Sandbox Check
    // ========================================================
    if (!isAnalysisEnvironment)
    {
        DebugLog(L"=== Anti-Sandbox Check ===");

#ifdef BASIC_BUILD
        // Bản Basic: mouse movement
        if (IsSandboxDetected_Basic())
        {
            DebugLog(L"[!] Sandbox detected (Basic - Mouse check)");
            isAnalysisEnvironment = true;
        }
#else
        // Bản Advanced: mouse + sleep acceleration
        if (IsSandboxDetected_Advanced())
        {
            DebugLog(L"[!] Sandbox detected (Advanced - Mouse + Sleep)");
            isAnalysisEnvironment = true;
        }
#endif
    }

    // ========================================================
    // STEP 4: Quyết định hành vi
    // ========================================================
    if (isAnalysisEnvironment)
    {
        // PHÁT HIỆN môi trường phân tích → exit im lặng
        DebugLog(L"[!] Analysis environment detected. Exiting silently...");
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
