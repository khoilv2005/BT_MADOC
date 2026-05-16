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
 * Do đó, vị trí chuột sẽ không thay đổi trong quá trình
 * thực thi. Nếu chuột không di chuyển trong khoảng thời gian
 * nhất định → nghi ngờ sandbox.
 * 
 * Cách thực hiện:
 * 1. Ghi nhận vị trí chuột ban đầu (GetCursorPos)
 * 2. Đợi 3 giây (Sleep)
 * 3. Ghi nhận vị trí chuột sau đó
 * 4. So sánh: nếu vị trí không đổi → sandbox
 * 
 * Ưu điểm:
 * - Dễ triển khai, không cần quyền đặc biệt
 * - Sandbox tự động thường không mô phỏng mouse input
 * 
 * Nhược điểm:
 * - False positive nếu user không di chuột đúng lúc
 * - Sandbox hiện đại có thể mô phỏng mouse movement
 * - Cần đợi một khoảng thời gian → delay UX
 * 
 * Lưu ý: Trong demo, thời gian chờ được giảm xuống 3 giây
 * để thuận tiện test. Malware thật có thể đợi lâu hơn.
 */
bool CheckSandbox_MouseMovement()
{
    POINT pt1, pt2;

    // Bước 1: Ghi nhận vị trí chuột ban đầu
    if (!GetCursorPos(&pt1))
        return false; // Không lấy được vị trí → bỏ qua check

    // Bước 2: Đợi 3 giây
    Sleep(3000);

    // Bước 3: Ghi nhận vị trí chuột sau khi đợi
    if (!GetCursorPos(&pt2))
        return false;

    // Bước 4: So sánh vị trí
    // Nếu vị trí chuột không thay đổi → nghi ngờ sandbox
    if (pt1.x == pt2.x && pt1.y == pt2.y)
    {
        return true; // Chuột không di chuyển → sandbox
    }

    return false; // Chuột có di chuyển → user thật
}

// ============================================================
// KỸ THUẬT 2: Sleep Acceleration Check (Advanced)
// ============================================================

/**
 * CheckSandbox_SleepAcceleration()
 * 
 * Kiểm tra sandbox có skip hoặc tăng tốc Sleep() không.
 * 
 * Nguyên lý: Nhiều sandbox tự động skip hoặc rút ngắn
 * lệnh Sleep() để phân tích nhanh hơn. Ta có thể phát
 * hiện bằng cách:
 * 1. Gọi GetTickCount64() trước Sleep
 * 2. Sleep(2000) - mong đợi ~2000ms
 * 3. Gọi GetTickCount64() sau Sleep
 * 4. Nếu delta < 1500ms → sandbox đã skip/accelerate
 * 
 * Ưu điểm:
 * - Phát hiện sandbox có tính năng sleep skipping
 * - Không cần artifact cụ thể
 * 
 * Nhược điểm:
 * - Sandbox hiện đại có thể mô phỏng thời gian chính xác
 * - Thêm delay cho chương trình
 */
bool CheckSandbox_SleepAcceleration()
{
    ULONGLONG before = GetTickCount64();

    // Sleep 2 giây
    Sleep(2000);

    ULONGLONG after = GetTickCount64();
    ULONGLONG delta = after - before;

    // Nếu sleep bị skip (delta < 1500ms thay vì ~2000ms)
    // → sandbox đã can thiệp
    if (delta < 1500)
    {
        return true; // Sleep bị accelerate → sandbox
    }

    return false;
}

// ============================================================
// Tổng hợp
// ============================================================

/**
 * IsSandboxDetected_Basic()
 * Bản basic: chỉ mouse movement check
 */
bool IsSandboxDetected_Basic()
{
    return CheckSandbox_MouseMovement();
}

/**
 * IsSandboxDetected_Advanced()
 * Bản advanced: mouse movement + sleep acceleration
 */
bool IsSandboxDetected_Advanced()
{
    if (CheckSandbox_MouseMovement()) return true;
    if (CheckSandbox_SleepAcceleration()) return true;
    return false;
}
