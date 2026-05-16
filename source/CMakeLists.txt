cmake_minimum_required(VERSION 3.15)
project(NT230_AntiDynamic LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ============================================================
# Source files chung cho cả basic và advanced
# ============================================================
set(COMMON_SOURCES
    main.cpp
    payload.cpp
    anti_debug.cpp
    anti_vm.cpp
    anti_sandbox.cpp
    utils.cpp
)

set(COMMON_HEADERS
    payload.h
    anti_debug.h
    anti_vm.h
    anti_sandbox.h
    utils.h
)

# ============================================================
# Target: sample_basic
# Bản basic: chỉ API anti-debug + artifact anti-VM
# ============================================================
add_executable(sample_basic WIN32 ${COMMON_SOURCES} ${COMMON_HEADERS})
target_compile_definitions(sample_basic PRIVATE BASIC_BUILD)
target_link_libraries(sample_basic PRIVATE iphlpapi)

# ============================================================
# Target: sample_advanced
# Bản advanced: full tất cả checks
# ============================================================
add_executable(sample_advanced WIN32 ${COMMON_SOURCES} ${COMMON_HEADERS})
target_link_libraries(sample_advanced PRIVATE iphlpapi)

# ============================================================
# Compiler settings cho MSVC
# ============================================================
if(MSVC)
    # Unicode support
    target_compile_definitions(sample_basic PRIVATE UNICODE _UNICODE)
    target_compile_definitions(sample_advanced PRIVATE UNICODE _UNICODE)
    
    # Warning level
    target_compile_options(sample_basic PRIVATE /W4)
    target_compile_options(sample_advanced PRIVATE /W4)
    
    # Tối ưu kích thước PE
    target_compile_options(sample_basic PRIVATE $<$<CONFIG:Release>:/O1 /Os>)
    target_compile_options(sample_advanced PRIVATE $<$<CONFIG:Release>:/O1 /Os>)
    
    # Static link CRT để không cần runtime DLL
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

# ============================================================
# Output directory
# ============================================================
set_target_properties(sample_basic sample_advanced PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
