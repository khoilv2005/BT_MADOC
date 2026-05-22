#ifndef ANTI_VM_H
#define ANTI_VM_H

#include <windows.h>

// ============================================================
// Anti-VM Module
// Phát hiện máy ảo bằng 2 phương thức khác nhau:
//   Method 1: Artifact-based (Registry, Process, MAC address)
//   Method 2: Behavior/Hardware-based (Disk size, RAM, CPU cores)
// ============================================================

// --- Method 1: Artifact-based ---

// Kiểm tra registry keys đặc trưng của VMware/VirtualBox/Parallels guest
bool CheckVM_Registry();

// Kiểm tra process đặc trưng VM (vmtoolsd.exe, VBoxService.exe, ...)
bool CheckVM_Process();

// Kiểm tra MAC address prefix của VM
bool CheckVM_MACAddress();

// --- Method 2: Behavior/Hardware-based ---

// Kiểm tra dung lượng đĩa (VM thường có disk nhỏ)
bool CheckVM_DiskSize();

// Kiểm tra RAM (VM phân tích thường ít RAM)
bool CheckVM_RAM();

// Kiểm tra số lượng CPU cores (sandbox thường ít core)
bool CheckVM_CPUCores();

// --- Tổng hợp ---

// Bản basic: chỉ artifact-based
bool IsVMDetected_Basic();

// Bản advanced: artifact + hardware checks
bool IsVMDetected_Advanced();

#endif // ANTI_VM_H
