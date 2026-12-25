cmake_minimum_required(VERSION 3.22...3.24)

file(READ "${CMAKE_CURRENT_SOURCE_DIR}/qpm2.json" QPM_MANIFEST)
string(JSON COMPILE_ID GET "${QPM_MANIFEST}" id)
string(JSON MOD_VERSION GET "${QPM_MANIFEST}" version)
set(MOD_ID "${COMPILE_ID}")

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    if(NOT DEFINED CMAKE_ANDROID_NDK)
        if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/ndkpath.txt")
            file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/ndkpath.txt" CMAKE_ANDROID_NDK LIMIT_COUNT 1)
        elseif(DEFINED ENV{ANDROID_NDK_HOME})
            set(CMAKE_ANDROID_NDK "$ENV{ANDROID_NDK_HOME}")
        elseif(DEFINED ENV{ANDROID_NDK_LATEST_HOME})
            set(CMAKE_ANDROID_NDK "$ENV{ANDROID_NDK_LATEST_HOME}")
        else()
            message(FATAL_ERROR "Run qpm2 ndk resolve or set ANDROID_NDK_HOME before building")
        endif()
    endif()
    file(TO_CMAKE_PATH "${CMAKE_ANDROID_NDK}" CMAKE_ANDROID_NDK)
    set(CMAKE_TOOLCHAIN_FILE "${CMAKE_ANDROID_NDK}/build/cmake/android.toolchain.cmake")
endif()
set(ANDROID_PLATFORM 24)
set(ANDROID_ABI arm64-v8a)
set(ANDROID_STL c++_static)
set(ANDROID_USE_LEGACY_TOOLCHAIN_FILE OFF)

project(${COMPILE_ID})
include(cmake/qpm-toolchain.cmake)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)
file(GLOB_RECURSE sources CONFIGURE_DEPENDS "src/*.cpp" "src/*.c")
add_library(${COMPILE_ID} SHARED ${sources})
target_include_directories(${COMPILE_ID} PRIVATE . src include shared)
target_compile_options(${COMPILE_ID} PRIVATE -O3 -fvisibility=hidden
    "$<$<COMPILE_LANGUAGE:CXX>:-frtti;-fexceptions>")
target_compile_definitions(${COMPILE_ID} PRIVATE VERSION="${MOD_VERSION}" MOD_ID="${MOD_ID}")
include(cmake/assets.cmake)
generate_assets("${CMAKE_CURRENT_SOURCE_DIR}/assets" "${CMAKE_CURRENT_SOURCE_DIR}/include/assets.hpp")
execute_process(COMMAND git rev-parse --short=7 HEAD WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
                OUTPUT_VARIABLE GIT_COMMIT OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
if(NOT GIT_COMMIT MATCHES "^[a-fA-F0-9]+$")
    set(GIT_COMMIT 0)
endif()
target_compile_definitions(${COMPILE_ID} PRIVATE GIT_COMMIT=0x${GIT_COMMIT})
target_link_libraries(${COMPILE_ID} PRIVATE -llog -lz)
qpm_apply_toolchain(${COMPILE_ID})
target_link_options(${COMPILE_ID} PRIVATE -Wl,--exclude-libs,ALL -Wl,--no-undefined)

add_custom_command(
    TARGET ${COMPILE_ID}
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "debug"
    COMMAND ${CMAKE_COMMAND} -E rename "lib${COMPILE_ID}.so" "debug/lib${COMPILE_ID}.so"
    COMMAND ${CMAKE_STRIP} -d --strip-all "debug/lib${COMPILE_ID}.so" -o "lib${COMPILE_ID}.so"
    COMMENT "Create stripped and debug libraries"
)
