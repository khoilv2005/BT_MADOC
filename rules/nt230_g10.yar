rule NT230_AntiDynamic_Demo_G10
{
    meta:
        description = "Detects NT230 anti-dynamic analysis demo sample by G10 Group"
        author = "G10 Group"
        course = "NT230 - Co che hoat dong cua ma doc"
        date = "2026-05"
        reference = "NT230 Lab Assignment - Anti-Dynamic Analysis"

    strings:
        // Mã nhóm trong payload
        $group_ascii = "G10 Group" ascii
        $group_wide = "G10 Group" wide

        // Anti-debugging API strings
        $api_debug1 = "IsDebuggerPresent" ascii
        $api_debug2 = "CheckRemoteDebuggerPresent" ascii
        $api_debug3 = "NtQueryInformationProcess" ascii

        // Anti-VM artifact strings
        $vm_vbox1 = "VBoxService" ascii wide
        $vm_vbox2 = "VBoxTray" ascii wide
        $vm_vbox3 = "VirtualBox Guest Additions" ascii wide
        $vm_vmware1 = "vmtoolsd" ascii wide
        $vm_vmware2 = "VMware Tools" ascii wide
        $vm_vmware3 = "VMware, Inc." ascii wide

        // Anti-sandbox strings
        $sandbox1 = "sandbox" ascii wide nocase
        $sandbox2 = "GetCursorPos" ascii
        
        // Simulated infection marker
        $infection = "Simulated infection" ascii wide
        $labdemo = "LabDemo" ascii wide

    condition:
        // File PE hợp lệ (MZ header)
        uint16(0) == 0x5A4D and

        // Phải có mã nhóm
        any of ($group*) and

        // Phải có ít nhất 1 anti-debug API
        any of ($api_debug*) and

        // Phải có ít nhất 1 VM artifact string
        any of ($vm_*) and

        // Có sandbox-related string
        any of ($sandbox*)
}

rule NT230_AntiDynamic_SimulatedInfection_G10
{
    meta:
        description = "Detects simulated infection marker file created by G10 demo"
        author = "G10 Group"
        course = "NT230"

    strings:
        $marker1 = "Simulated infection by G10 Group" ascii
        $marker2 = "Anti-Dynamic Analysis Lab Demo" ascii

    condition:
        all of them
}
