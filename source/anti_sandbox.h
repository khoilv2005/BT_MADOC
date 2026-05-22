#ifndef ANTI_SANDBOX_H
#define ANTI_SANDBOX_H

#include <windows.h>

// Biến toàn cục để giả lập bypass/skip sleep khi test
extern bool g_SimulateSleepSkip;

// ============================================================
// Anti-Sandbox Module
// Nghiên cứu 3 kỹ thuật, triển khai 1 kỹ thuật:
//   1. User interaction check (TRIỂN KHAI)
//   2. Sleep/time acceleration check (nghiên cứu)
//   3. Sandbox artifact check (nghiên cứu)
// ============================================================

// --- Kỹ thuật 1: User interaction check (triển khai) ---

// Kiểm tra mouse movement trong khoảng thời gian ngắn
// Sandbox tự động không mô phỏng mouse movement
bool CheckSandbox_MouseMovement();

// --- Kỹ thuật 2: Sleep acceleration check (advanced) ---

// Kiểm tra sandbox có skip/accelerate sleep không
bool CheckSandbox_SleepAcceleration();

// --- Tổng hợp ---

// Bản basic: chỉ mouse movement
bool IsSandboxDetected_Basic();

// Bản advanced: mouse movement + sleep acceleration
bool IsSandboxDetected_Advanced();

#endif // ANTI_SANDBOX_H
