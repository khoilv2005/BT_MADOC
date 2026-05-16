ĐẠI HỌC QUỐC GIA THÀNH PHỐ HỒ CHÍ MINH TRƯỜNG ĐẠI HỌC CÔNG NGHỆ THÔNG TIN 

![][image1]

Môn học: Cơ chế hoạt động của mã độc 

Mã môn học: NT230 

Học kì II \- Năm học 2025-2026 

Bài tập học phần lý thuyết:   
Kỹ thuật chống phân tích động của mã độc 

*GV phụ trách môn học:*   
TS. Phan Thế Duy   
Email: duypt@uit.edu.vn 

Ngày 29 tháng 4 năm 2026  
NỘI DUNG BÀI TẬP 

1 Mục tiêu bài tập 

Kỹ thuật anti-dynamic analysis là một trong những lớp phòng thủ quan trọng nhất của mã độc hiện đại. Bằng cách phát hiện môi trường phân tích động (debugger, máy ảo và sandbox), malware có thể thay đổi hoặc che giấu hành vi độc hại, khiến các công cụ dynamic analysis — phương pháp phát hiện mã độc phổ biến và hiệu quả nhất hiện nay — trở nên kém hiệu quả hoặc hoàn toàn thất bại. Đặc biệt, các kỹ thuật anti-sandbox giúp mã độc “lừa” được các hệ thống sandbox tự động, từ đó tăng đáng kể khả năng sống sót và lan truyền của mã độc trong môi trường thực tế. 

• Hiểu sâu các kỹ thuật anti-debugging, anti-VM và anti-sandbox trong mã độc. 

• Áp dụng thực tế lên mã độc virus đơn giản đã thực hiện ở các bài thực hành. 

• Phát triển tư duy red-team/blue-team: xây dựng evasion và detection rule. 

2 Yêu cầu chi tiết 

2.1 Hành vi payload khi không phát hiện môi trường phân tích 

Mã độc virus đơn giản đã được tiếp cận thông qua các bài Lab thực hành trước đó phải thực hiện một trong các hành vi sau (hoặc kết hợp) khi không phát hiện môi trường phân tích động: 

• Hiển thị MessageBox popup chứa thông tin “Mã nhóm đồ án” (VD: G05 Group) làm thông điệp minh hoạ chương trình mã độc. 

• Thực hiện hành vi lây nhiễm mô phỏng (hoặc các hành vi payload tùy chọn khác mà nhóm đã triển khai trong các bài Lab trước) \- tuỳ chọn. 

2.2 Phát triển tính năng phát hiện môi trường phân tích động 

Kỹ thuật anti-debugging là lớp phòng thủ quan trọng giúp mã độc phát hiện sự hiện diện của trình gỡ lỗi (debugger) như x64dbg, IDA Pro hay WinDbg. Khi phát hiện debugger, mã độc có thể thay đổi hành vi, thực hiện sleep dài, hoặc tự kết thúc nhằm làm giảm đáng kể hiệu quả của dynamic analysis và reverse engineering. 

Kỹ thuật anti-VM (anti-virtual machine) cho phép mã độc nhận biết liệu mình đang chạy trong môi trường máy ảo (VMWare, VirtualBox, Hyper-V, QEMU. . . ) hay trên hệ thống thật. Malware thường kiểm tra các artifact hệ thống như registry keys, file đặc trưng, process dịch vụ ảo hoặc fingerprint phần cứng để quyết định có thực hiện hành vi độc hại hay không. 

Dựa trên mã độc virus đơn giản đã được tiếp cận thông qua các bài Lab thực hành trước đó, sinh viên phải triển khai: 

• Phát hiện debugger (2 phương thức khác nhau): 

– Ít nhất 1 phương thức sử dụng Windows API (ví dụ: IsDebuggerPresent(), CheckRemoteDebuggerPresent(), NtQueryInformationProcess). 

– Ít nhất 1 phương thức low-level/manual (khuyến khích: Manual PEB check – BeingDebugged flag, Timing-based – RDTSC/GetTickCount delta, Exception-based, Hardware breakpoint detection). 

• Phát hiện máy ảo (VMWare / VirtualBox / Hyper-V / . . . ) (2 phương thức khác nhau): 

– Ít nhất 1 phương thức artifact-based (registry keys, files, processes, MAC address, CPUID). – Ít nhất 1 phương thức behavior/timing-based (instruction timing, disk size, hardware fingerprint). 

2.3 Thay đổi hành vi theo kết quả phát hiện 

• Nếu KHÔNG phát hiện môi trường phân tích động *→* Thực hiện hành vi payload đã mô tả ở phần trên (hiển thị MessageBox popup và/hoặc hành vi lây nhiễm). 

• Nếu PHÁT HIỆN *→* Che giấu hành vi (không hiển thị popup, không thực hiện lây nhiễm, chỉ exit im lặng hoặc thực hiện hành vi benign). 

1  
2.4 Nghiên cứu & Triển khai sandbox detection 

Kỹ thuật phát hiện sandbox là một trong những phương pháp quan trọng của anti-dynamic analysis. Malware sẽ kiểm tra xem mình đang chạy trong môi trường sandbox (Cuckoo, Any.Run, Joe Sandbox, VirusTotal Sand box,. . . ) hay trên máy thật bằng cách quan sát các đặc trưng đặc trưng của sandbox như: thiếu tương tác người dùng (mouse/keyboard), thời gian thực thi bị rút ngắn (sleep skipping), sự tồn tại của các process/file/registry đặc trưng, hoặc các artifact phần cứng ảo. 

• Tìm hiểu ít nhất 3 kỹ thuật phát hiện sandbox phổ biến. 

• Chọn 1 kỹ thuật và cài đặt lại vào mã độc (ví dụ: mouse movement, execution time, user-interaction check, sandbox-specific artifacts). 

• Phân tích ưu nhược điểm của kỹ thuật đã triển khai. 

3 Gợi ý tài liệu tham khảo 

• Sandbox detection and evasion techniques (PT Security). Link: https://www.group-ib.com/resources/knowledge hub/sandbox-evasion/ 

• Malware Sandbox Evasion: Techniques, Principles & Solutions (Apriorit). Link: https://www.apriorit.com/dev blog/545-sandbox-evading-malware 

• “CATCH ME IF YOU CAN\! — Detecting Sandbox Evasion Techniques” (USENIX Enigma 2020). • “Evolution of Malware Sandbox Evasion Tactics” (McAfee Labs). 

• Các tài liệu trong thư mục môn học: *Evasive Malware – A Field Guide*, *From Static to AI-Driven Detection of Obfuscated Malware*. 

4 Yêu cầu nộp bài (bắt buộc) 

Nộp chung 1 file .zip qua Moodle / GitLab, bao gồm: 

1\. Báo cáo (Word/PDF, 10-20 trang, font Times New Roman 12, cách dòng 1.5): 

• Trang bìa theo mẫu môn học. 

• Thông tin nhóm (MSSV \+ Họ tên đầy đủ – thiếu sẽ không chấm). 

• Mô tả từng bước thực hiện (code snippet quan trọng). 

• Screenshot kết quả test (debugger ON/OFF, VM vs bare-metal, sandbox). 

• Phân tích static/dynamic (IAT, strings, ProcMon, x64dbg). 

• YARA/Sigma rule đề xuất để detect kỹ thuật của nhóm. 

• Kết luận & bài học rút ra. 

2\. Source code đầy đủ (kèm hướng dẫn chạy tái hiện demo). 

3\. 2 file PE đã compile (x64/x86): phiên bản basic và advanced. 

4\. Video demo ngắn (*≤* 4 phút) ghi màn hình test các trường hợp (ghi rõ link video có thể xem). 

5 RUBRIC CHẤM ĐIỂM (tổng 100 điểm) 

Tổng điểm tối đa cho bài tập này là 100\. Chi tiết tiêu chí chấm và thang điểm, xem tại Bảng 1. Điểm bonus (tối đa \+10): Sử dụng reflective loading, environmental keying, hoặc kết hợp với các kỹ thuật nâng cao từ khác. 

Lưu ý quan trọng: Chỉ chạy trong lab isolated (FLARE VM/máy ảo chuyên dụng, cô lập). Đây là bài tập học thuật – nghiêm cấm sử dụng ngoài mục đích nghiên cứu. 

2  
Bảng 1: Yêu cầu và tiêu chí chấm điểm   
Phần Nội dung Điểm tối đa   
Tiêu chí đánh giá 

2.1 Payload thực hiện của mã độc 

2.2 Debugger (2 methods) \+ VM (2 

methods) 

2.3 Thay đổi hành vi đúng logic   
10 \- Triển khai đúng hành vi payload khi môi trường sạch (MessageBox popup Mã nhóm đồ án và/hoặc hành vi lây nhiễm hoặc tùy chọn) (10)   
30 \- Đúng 2 methods mỗi loại (15) \- Low-level/manual *≥* 1 (10) 

\- Code sạch, comment (5) 

20 \- Hành vi bình thường khi clean (10) \- Che giấu hoàn toàn khi detect (10) 

2.4 Sandbox detection 15 \- Nghiên cứu *≥* 3 kỹ thuật (5) \- Triển khai *≥* 1 kỹ thuật (10) 

Report & Analysis Báo cáo \+ phân tích 

Chất lượng tổng thể Code, demo, sáng tạo   
15 \- Đầy đủ, rõ ràng, có screenshot/code (8) 

\- YARA rule \+ detection engineering (7)   
10 \- PE nhỏ, không lỗi, sáng tạo (bonus \+10) 

3

