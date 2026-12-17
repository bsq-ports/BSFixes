cmake_minimum_required(VERSION 3.22)

file(READ "${CMAKE_CURRENT_LIST_DIR}/qpm2.json" QPM_MANIFEST)
string(JSON PACKAGE_ID GET "${QPM_MANIFEST}" id)
string(JSON PACKAGE_VERSION GET "${QPM_MANIFEST}" version)

if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/ndkpath.txt")
    file(STRINGS "${CMAKE_CURRENT_LIST_DIR}/ndkpath.txt" ANDROID_NDK_PATH LIMIT_COUNT 1)
elseif(DEFINED ENV{ANDROID_NDK_HOME})
    set(ANDROID_NDK_PATH "$ENV{ANDROID_NDK_HOME}")
else()
    message(FATAL_ERROR "Run qpm2 ndk resolve before configuring")
endif()
file(TO_CMAKE_PATH "${ANDROID_NDK_PATH}" ANDROID_NDK_PATH)
set(CMAKE_TOOLCHAIN_FILE "${ANDROID_NDK_PATH}/build/cmake/android.toolchain.cmake")
set(ANDROID_PLATFORM 24)
set(ANDROID_ABI arm64-v8a)
set(ANDROID_STL c++_static)
set(ANDROID_USE_LEGACY_TOOLCHAIN_FILE OFF)

project(BSFixes LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)

include(cmake/qpm-toolchain.cmake)
file(GLOB_RECURSE sources CONFIGURE_DEPENDS src/*.c src/*.cpp)
add_library(BSFixes SHARED ${sources})
target_include_directories(BSFixes PRIVATE include)
target_compile_definitions(BSFixes PRIVATE MOD_ID="${PACKAGE_ID}" VERSION="${PACKAGE_VERSION}")
target_compile_options(BSFixes PRIVATE -frtti -fexceptions)
target_link_options(BSFixes PRIVATE -Wl,--exclude-libs,ALL -Wl,--no-undefined)
set_target_properties(BSFixes PROPERTIES
    INTERPROCEDURAL_OPTIMIZATION_RELEASE ON
    INTERPROCEDURAL_OPTIMIZATION_RELWITHDEBINFO ON
    INTERPROCEDURAL_OPTIMIZATION_MINSIZEREL ON
)
target_link_libraries(BSFixes PRIVATE log)
qpm_apply_toolchain(BSFixes)

add_custom_command(TARGET BSFixes POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:BSFixes>/debug"
    COMMAND ${CMAKE_COMMAND} -E copy "$<TARGET_FILE:BSFixes>" "$<TARGET_FILE_DIR:BSFixes>/debug/"
    COMMAND "${CMAKE_STRIP}" --strip-all "$<TARGET_FILE:BSFixes>"
    VERBATIM
)
