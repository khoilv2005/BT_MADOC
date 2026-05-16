#include "anti_debug.h"
#include "utils.h"
#include <winternl.h>

// ============================================================
// METHOD 1: Windows API-based Anti-Debugging
// ============================================================

/**
 * CheckDebugger_API_IsDebuggerPresent()
 * 
 * Sử dụng Windows API IsDebuggerPresent() để kiểm tra
 * xem process hiện tại có đang bị debugger attach không.
 * 
 * Nguyên lý: API này đọc trường BeingDebugged trong PEB
 * (Process Environment Block) của process hiện tại.
 * Nếu có debugger attach, trường này = 1.
 * 
 * Ưu điểm: Đơn giản, đáng tin cậy.
 * Nhược điểm: Dễ bị bypass bằng cách patch PEB hoặc hook API.
 */
bool CheckDebugger_API_IsDebuggerPresent()
{
    return IsDebuggerPresent() != FALSE;
}

/**
 * CheckDebugger_API_CheckRemote()
 * 
 * Sử dụng CheckRemoteDebuggerPresent() để kiểm tra
 * debugger trên process handle hiện tại.
 * 
 * Nguyên lý: API này gọi NtQueryInformationProcess() nội bộ
 * với ProcessDebugPort (class 7). Nếu debug port != 0,
 * nghĩa là có debugger.
 * 
 * Ưu điểm: Phát hiện cả debugger attach từ process khác.
 * Nhược điểm: Có thể bị hook tại ntdll level.
 */
bool CheckDebugger_API_CheckRemote()
{
    BOOL debuggerPresent = FALSE;
    if (CheckRemoteDebuggerPresent(GetCurrentProcess(), &debuggerPresent))
    {
        return debuggerPresent != FALSE;
    }
    return false;
}

// ============================================================
// METHOD 2: Low-level / Manual Anti-Debugging
// ============================================================

/**
 * CheckDebugger_Manual_PEB()
 * 
 * Truy cập trực tiếp PEB->BeingDebugged flag mà không qua API.
 * 
 * Nguyên lý:
 * - x86: PEB nằm tại FS:[0x30], BeingDebugged tại offset 0x02
 * - x64: PEB nằm tại GS:[0x60], BeingDebugged tại offset 0x02
 * 
 * Đây là cách kiểm tra "manual" vì không gọi Windows API,
 * mà đọc trực tiếp từ cấu trúc dữ liệu của OS.
 * 
 * Ưu điểm: Không bị hook API-level bypass.
 * Nhược điểm: Vẫn có thể bị patch PEB trực tiếp.
 */
bool CheckDebugger_Manual_PEB()
{
#ifdef _WIN64
    // x64: PEB được trỏ từ TEB (Thread Environment Block)
    // TEB->ProcessEnvironmentBlock nằm tại GS:[0x60]
    PPEB pPeb = (PPEB)__readgsqword(0x60);
#else
    // x86: PEB nằm tại FS:[0x30]
    PPEB pPeb = NULL;
    __asm {
        mov eax, fs:[0x30]
        mov pPeb, eax
    }
#endif

    if (pPeb != NULL)
    {
        // BeingDebugged nằm tại offset 0x02 trong PEB
        return pPeb->BeingDebugged != 0;
    }
    return false;
}

/**
 * CheckDebugger_Timing()
 * 
 * Phát hiện debugger qua timing anomaly.
 * 
 * Nguyên lý: Khi chạy dưới debugger với single-step hoặc
 * breakpoint, các instruction sẽ chậm hơn đáng kể so với
 * chạy bình thường. Ta đo khoảng thời gian thực thi một
 * đoạn code đơn giản bằng QueryPerformanceCounter().
 * Nếu delta quá lớn → nghi ngờ debugger.
 * 
 * Ngưỡng: 500ms cho một vòng lặp đơn giản là bất thường.
 * 
 * Ưu điểm: Phát hiện debugger đang single-step.
 * Nhược điểm: Có thể false positive trên máy chậm.
 */
bool CheckDebugger_Timing()
{
    LARGE_INTEGER freq, start, end;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start);

    // Đoạn code đơn giản để đo timing
    // Nếu debugger single-step qua đây, sẽ rất chậm
    volatile int dummy = 0;
    for (int i = 0; i < 1000; i++)
    {
        dummy += i;
    }

    QueryPerformanceCounter(&end);

    // Tính thời gian thực thi (ms)
    double elapsed_ms = (double)(end.QuadPart - start.QuadPart) * 1000.0 / (double)freq.QuadPart;

    // Ngưỡng: vòng lặp đơn giản này bình thường chạy < 1ms
    // Nếu > 500ms → debugger đang single-step
    return elapsed_ms > 500.0;
}

// ============================================================
// Tổng hợp
// ============================================================

/**
 * IsDebuggerDetected_Basic()
 * Bản basic: chỉ kiểm tra bằng API (Method 1)
 */
bool IsDebuggerDetected_Basic()
{
    if (CheckDebugger_API_IsDebuggerPresent()) return true;
    if (CheckDebugger_API_CheckRemote()) return true;
    return false;
}

/**
 * IsDebuggerDetected_Advanced()
 * Bản advanced: kiểm tra cả API lẫn manual/timing (Method 1 + 2)
 */
bool IsDebuggerDetected_Advanced()
{
    if (CheckDebugger_API_IsDebuggerPresent()) return true;
    if (CheckDebugger_API_CheckRemote()) return true;
    if (CheckDebugger_Manual_PEB()) return true;
    if (CheckDebugger_Timing()) return true;
    return false;
}
