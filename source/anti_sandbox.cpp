#include "anti_sandbox.h"
#include "utils.h"

// ============================================================
// KỸ THUẬT 1: User Interaction Check (TRIỂN KHAI)
// ============================================================

/**
 * CheckSandbox_MouseMovement()
 * 
 * Kiểm tra sự di chuyển của chuột để phát hiện sandbox.
 * 
 * Nguyên lý: Sandbox tự động (Cuckoo, Any.Run, VirusTotal, etc.)
 * thường chạy mẫu mà không có người dùng thật tương tác.
 * Do đó, vị trí chuột sẽ không thay đổi hoặc chỉ nhảy theo
 * pattern giả lập trong quá trình thực thi.
 * 
 * Thuật toán (dựa trên hành vi malware thực tế: Okrum, Darkhotel, Spark):
 *   1. Vào vòng lặp chờ (pre-payload phase)
 *   2. Định kỳ đọc vị trí con trỏ chuột bằng GetCursorPos
 *   3. Nếu vị trí khác lần đọc trước → tăng bộ đếm moveCount
 *   4. Khi moveCount >= MIN_MOUSE_MOVES trong MAX_WAIT_MS
 *      → coi là có user thật → cho phép chạy payload
 *   5. Nếu hết MAX_WAIT_MS mà chưa đủ → sandbox → return true
 * 
 * Ưu điểm:
 * - Khó mô phỏng hoàn hảo: hành vi chuột user rất ngẫu nhiên
 * - Sandbox tự động thường không tạo tương tác liên tục
 * - Có thể kết hợp thêm keystroke, click để tăng độ tin cậy
 * 
 * Nhược điểm:
 * - False positive nếu user không tương tác (minimize, server)
 * - Sandbox hiện đại (Any.Run interactive) có thể mô phỏng
 * - Dễ bị phát hiện qua YARA/Sigma (GetCursorPos + loop Sleep)
 * - Không chống được reverse engineering thủ công
 * 
 * Tham khảo:
 * - MITRE ATT&CK T1497.002 (User Activity Based Checks)
 * - Darkhotel: poll vị trí chuột liên tục
 * - Okrum: chỉ chạy payload sau >= 3 lần click chuột trái
 * - FIN7: yêu cầu double-click vào ảnh nhúng
 * - Spark: hiển splash screen đòi click trước khi giải mã payload
 */
bool CheckSandbox_MouseMovement()
{
    // --- Cấu hình ngưỡng ---
    const int MIN_MOUSE_MOVES  = 3;      // Số lần di chuột tối thiểu
    const DWORD SAMPLE_INTERVAL = 500;    // Kiểm tra mỗi 500ms
    const DWORD MAX_WAIT_MS    = 10000;   // Timeout tối đa 10 giây

    POINT lastPos, currentPos;
    int moveCount = 0;

    // Bước 1: Ghi nhận vị trí chuột ban đầu
    if (!GetCursorPos(&lastPos))
    {
        DebugLog(L"[Sandbox] GetCursorPos failed, skipping mouse check");
        return false; // Không lấy được vị trí → bỏ qua check
    }

    DebugLogf(L"[Sandbox] Mouse check started. Need %d moves in %lu ms",
              MIN_MOUSE_MOVES, MAX_WAIT_MS);

    // Bước 2: Vòng lặp chờ, định kỳ đọc vị trí chuột
    ULONGLONG startTime = GetTickCount64();

    while (true)
    {
        Sleep(SAMPLE_INTERVAL);

        // Kiểm tra timeout
        ULONGLONG elapsed = GetTickCount64() - startTime;
        if (elapsed >= MAX_WAIT_MS)
        {
            DebugLogf(L"[Sandbox] Timeout! Only %d/%d moves detected",
                      moveCount, MIN_MOUSE_MOVES);
            break; // Hết thời gian → kiểm tra kết quả
        }

        // Đọc vị trí chuột hiện tại
        if (!GetCursorPos(&currentPos))
            continue;

        // Bước 3: So sánh với vị trí trước đó
        if (currentPos.x != lastPos.x || currentPos.y != lastPos.y)
        {
            moveCount++;
            DebugLogf(L"[Sandbox] Mouse moved! (%ld,%ld)->(%ld,%ld) count=%d/%d",
                      lastPos.x, lastPos.y,
                      currentPos.x, currentPos.y,
                      moveCount, MIN_MOUSE_MOVES);

            // Cập nhật vị trí cũ
            lastPos = currentPos;

            // Bước 4: Đủ số lần di chuyển → user thật
            if (moveCount >= MIN_MOUSE_MOVES)
            {
                DebugLog(L"[Sandbox] Enough mouse movement detected. User is real.");
                return false; // Có user thật → KHÔNG phải sandbox
            }
        }
    }

    // Bước 5: Hết thời gian mà chưa đủ di chuyển → sandbox
    DebugLog(L"[Sandbox] Insufficient mouse movement. Likely sandbox.");
    return true; // Nghi ngờ sandbox
}

bool g_SimulateSleepSkip = false;

// ============================================================
// KỸ THUẬT 2: Sleep Acceleration Check (Advanced)
// ============================================================

/**
 * CheckSandbox_SleepAcceleration()
 * 
 * Kiểm tra sandbox có skip hoặc tăng tốc Sleep() không.
 * 
 * Nguyên lý: Nhiều sandbox tự động (đặc biệt Cuckoo) hook các
 * API delay (Sleep, NtDelayExecution, WaitForSingleObject) và
 * thay thế delay dài bằng giá trị rất nhỏ để ép malware lộ
 * hành vi nhanh hơn. Tuy nhiên, điều này vô tình trở thành
 * một indicator cho malware phát hiện sandbox.
 * 
 * Cách thực hiện:
 * 1. Gọi GetTickCount64() trước Sleep → t1
 * 2. Sleep(EXPECTED_DELAY_MS) — mong đợi delay ~2000ms
 * 3. Gọi GetTickCount64() sau Sleep → t2
 * 4. delta = t2 - t1
 * 5. Nếu delta < TOLERANCE_MS (VD: < 1500ms) → sleep bị skip
 *    → sandbox đã can thiệp → return true
 * 
 * Ưu điểm:
 * - Dễ cài đặt, chỉ dùng API có sẵn
 * - Rất hiệu quả với sandbox có sleep-skipping (Cuckoo cơ bản)
 * - Không cần artifact cụ thể
 * 
 * Nhược điểm:
 * - Thêm delay cho chương trình (ảnh hưởng UX)
 * - Sandbox hiện đại có thể mô phỏng thời gian chính xác
 * - Có thể dùng nhiều nguồn thời gian khác để đối chiếu
 *   (QueryPerformanceCounter, RDTSC, timeGetTime)
 */
bool CheckSandbox_SleepAcceleration()
{
    // Nếu chế độ giả lập được bật, tự động kích hoạt detection để test
    if (g_SimulateSleepSkip)
    {
        DebugLog(L"[Sandbox] Simulating Sleep Skip (MOCK Sandbox Triggered)");
        return true;
    }

    const DWORD EXPECTED_DELAY_MS = 2000;  // Sleep 2 giây
    const DWORD TOLERANCE_MS     = 1500;   // Ngưỡng chấp nhận

    ULONGLONG before = GetTickCount64();

    // Sleep theo thời gian mong đợi
    Sleep(EXPECTED_DELAY_MS);

    ULONGLONG after = GetTickCount64();
    ULONGLONG delta = after - before;

    DebugLogf(L"[Sandbox] Sleep acceleration check: expected=%lu ms, actual=%llu ms",
              EXPECTED_DELAY_MS, delta);

    // Nếu sleep bị skip (delta < tolerance thay vì ~expected)
    // → sandbox đã can thiệp thời gian
    if (delta < TOLERANCE_MS)
    {
        DebugLogf(L"[Sandbox] Sleep was accelerated! (%llu ms < %lu ms)",
                  delta, TOLERANCE_MS);
        return true; // Sleep bị accelerate → sandbox
    }

    DebugLog(L"[Sandbox] Sleep timing is normal.");
    return false;
}

// ============================================================
// Tổng hợp
// ============================================================

/**
 * IsSandboxDetected_Basic()
 * Bản basic: chỉ mouse movement check
 * Kiểm tra xem có đủ số lần di chuột trong khoảng thời gian
 * MAX_WAIT_MS không. Nếu không đủ → nghi ngờ sandbox.
 */
bool IsSandboxDetected_Basic()
{
    return CheckSandbox_MouseMovement();
}

/**
 * IsSandboxDetected_Advanced()
 * Bản advanced: mouse movement + sleep acceleration
 * Kết hợp cả hai kỹ thuật để tăng độ tin cậy phát hiện.
 * Nếu bất kỳ kỹ thuật nào phát hiện sandbox → return true.
 */
bool IsSandboxDetected_Advanced()
{
    if (CheckSandbox_MouseMovement()) return true;
    if (CheckSandbox_SleepAcceleration()) return true;
    return false;
}
