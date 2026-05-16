#include "payload.h"
#include <fstream>
#include <string>

// ============================================================
// Payload khi môi trường sạch (không phát hiện phân tích động)
// ============================================================

/**
 * RunPayload() - Hiển thị MessageBox popup chứa mã nhóm
 * 
 * Đây là hành vi chính của "mã độc" khi không phát hiện
 * môi trường phân tích. Trong thực tế, payload có thể là
 * bất kỳ hành vi độc hại nào, nhưng trong lab demo này
 * chỉ hiện thông báo để minh hoạ.
 */
void RunPayload()
{
    MessageBoxW(
        NULL,
        L"G10 Group\n\n"
        L"NT230 - Cơ chế hoạt động của mã độc\n"
        L"Anti-Dynamic Analysis Demo\n\n"
        L"Payload executed successfully!\n"
        L"Không phát hiện môi trường phân tích.",
        L"G10 Group - Payload",
        MB_OK | MB_ICONINFORMATION
    );
}

/**
 * SimulateInfection() - Mô phỏng hành vi lây nhiễm (vô hại)
 * 
 * Tạo một file text đánh dấu trong thư mục lab demo.
 * Đây chỉ là hành vi mô phỏng, không gây hại thật.
 */
void SimulateInfection()
{
    // Tạo thư mục lab nếu chưa có
    CreateDirectoryW(L"C:\\LabDemo", NULL);

    // Tạo file marker
    std::ofstream marker("C:\\LabDemo\\infected_marker.txt");
    if (marker.is_open())
    {
        marker << "Simulated infection by G10 Group" << std::endl;
        marker << "NT230 - Anti-Dynamic Analysis Lab Demo" << std::endl;
        marker << "This file was created as part of a lab exercise." << std::endl;
        marker.close();
    }
}
