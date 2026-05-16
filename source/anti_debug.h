#ifndef ANTI_DEBUG_H
#define ANTI_DEBUG_H

#include <windows.h>

// ============================================================
// Anti-Debugging Module
// Phát hiện debugger bằng 2 phương thức khác nhau:
//   Method 1: Windows API-based (IsDebuggerPresent, CheckRemoteDebuggerPresent)
//   Method 2: Low-level/Manual (PEB BeingDebugged flag, Timing-based)
// ============================================================

// --- Method 1: Windows API-based ---

// Kiểm tra debugger bằng IsDebuggerPresent() API
bool CheckDebugger_API_IsDebuggerPresent();

// Kiểm tra debugger bằng CheckRemoteDebuggerPresent() API
bool CheckDebugger_API_CheckRemote();

// --- Method 2: Low-level / Manual ---

// Kiểm tra PEB->BeingDebugged flag trực tiếp (manual PEB access)
bool CheckDebugger_Manual_PEB();

// Kiểm tra timing anomaly (debugger single-step gây delay bất thường)
bool CheckDebugger_Timing();

// --- Tổng hợp ---

// Kiểm tra tất cả phương thức anti-debug (basic: chỉ API)
bool IsDebuggerDetected_Basic();

// Kiểm tra tất cả phương thức anti-debug (advanced: API + manual)
bool IsDebuggerDetected_Advanced();

#endif // ANTI_DEBUG_H
