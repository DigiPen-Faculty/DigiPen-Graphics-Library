#--------------------------------------------------------------------------------------------------
# CMake build for the DigiPen Graphics Library on Windows, Linux, and macOS.
#
# Requirements:
#   - The Vulkan SDK (https://vulkan.lunarg.com), with the VULKAN_SDK environment variable set.
#     It provides the Vulkan loader and (on macOS) MoltenVK.
#   - vcpkg, with the VCPKG_ROOT environment variable set. It provides GLFW, glslang, stb,
#     and VMA.
#
# Build:
#   cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
#   cmake --build build
#
# Test (opens a window for a while, so don't use the computer until it finishes):
#   ctest --test-dir build --output-on-failure    (add "-C Debug" with Visual Studio)
#
# The library, the test and template programs, and their shaders folders are all
# put in build/bin (build/bin/<Config> with Visual Studio). Run the programs from that folder,
# since the default shaders are loaded from "shaders/" relative to the working folder.
#--------------------------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.21)

# Use vcpkg automatically if VCPKG_ROOT is set, using the manifest in the library folder
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE AND DEFINED ENV{VCPKG_ROOT})
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE FILEPATH "")
endif()
if(NOT DEFINED VCPKG_MANIFEST_DIR)
    set(VCPKG_MANIFEST_DIR "${CMAKE_CURRENT_SOURCE_DIR}/DigiPen_Graphics_Library" CACHE PATH "")
endif()
# Match the Visual Studio project: static dependencies with the dynamic C runtime
if(WIN32 AND NOT DEFINED VCPKG_TARGET_TRIPLET)
    set(VCPKG_TARGET_TRIPLET "x64-windows-static-md" CACHE STRING "")
endif()
# Set the oldest version of macOS that DGL supports, both for DGL and for its dependencies.
# This only affects macOS, and the folder only has settings for Apple silicon.
set(CMAKE_OSX_DEPLOYMENT_TARGET "12.0" CACHE STRING "")
if(NOT DEFINED VCPKG_OVERLAY_TRIPLETS)
    set(VCPKG_OVERLAY_TRIPLETS "${CMAKE_CURRENT_SOURCE_DIR}/cmake/triplets" CACHE STRING "")
endif()

project(DGL VERSION 2.0.0 LANGUAGES C CXX)

if(CMAKE_SIZEOF_VOID_P LESS 8)
    message(FATAL_ERROR "DGL only supports 64-bit builds. Use a 64-bit compiler, "
        "or add \"-A x64\" to the cmake command with Visual Studio.")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Put everything in one folder so programs can find the libraries and shaders
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

find_package(Vulkan REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glslang CONFIG REQUIRED)
find_package(Stb REQUIRED)
find_package(VulkanMemoryAllocator CONFIG REQUIRED)

#----------------------------------------------------------------------------------------- Library

set(DGL_SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/DigiPen_Graphics_Library/src")

add_library(DGL SHARED
    ${DGL_SRC_DIR}/Camera.cpp
    ${DGL_SRC_DIR}/DGL.cpp
    ${DGL_SRC_DIR}/Error.cpp
    ${DGL_SRC_DIR}/FrameRateController.cpp
    ${DGL_SRC_DIR}/GraphicsSystem.cpp
    ${DGL_SRC_DIR}/InputSystem.cpp
    ${DGL_SRC_DIR}/Math.cpp
    ${DGL_SRC_DIR}/Mesh.cpp
    ${DGL_SRC_DIR}/Shader.cpp
    ${DGL_SRC_DIR}/VulkanRenderer.cpp
    ${DGL_SRC_DIR}/WindowSystem.cpp
)

# Same names as the Visual Studio project: DGL and DGL_d
set_target_properties(DGL PROPERTIES
    DEBUG_POSTFIX "_d"
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
)

target_include_directories(DGL
    PUBLIC ${DGL_SRC_DIR}
    PRIVATE ${Stb_INCLUDE_DIR}
)

target_compile_definitions(DGL PRIVATE DGL_EXPORTS)
if(WIN32)
    target_compile_definitions(DGL PRIVATE WIN32_LEAN_AND_MEAN)
endif()
# MSVC defines _DEBUG for debug builds automatically; other compilers need it added
if(NOT MSVC)
    target_compile_definitions(DGL PRIVATE $<$<CONFIG:Debug>:_DEBUG>)
endif()

# glslang is first so its headers are used instead of the copy in the Vulkan SDK
target_link_libraries(DGL PRIVATE
    glslang::glslang
    glslang::glslang-default-resource-limits
    glslang::SPIRV
    Vulkan::Vulkan
    glfw
    GPUOpen::VulkanMemoryAllocator
)

# Apple's compiler searches /usr/local/include before "system" include folders, which is how CMake
# adds these by default. The Vulkan SDK puts its own version of the glslang headers there, and using
# them with vcpkg's glslang library crashes, so add the folders as normal include folders instead.
if(APPLE)
    set_target_properties(DGL PROPERTIES NO_SYSTEM_FROM_IMPORTED ON)
    # This also turns on warnings for those headers, and the Vulkan Memory Allocator has many of these
    target_compile_options(DGL PRIVATE -Wno-nullability-completeness)
endif()

#------------------------------------------------------------------------------------ macOS package

# Lays out the DGL folder for a release, used by package_macos.sh
if(APPLE)
    # The installed library looks for the Vulkan loader in its own folder, then where the Vulkan SDK's
    # system global installation puts it. The library in the build folder uses the SDK it was built with.
    set_target_properties(DGL PROPERTIES INSTALL_RPATH "@loader_path;/usr/local/lib")

    install(TARGETS DGL LIBRARY DESTINATION lib/macos)
    install(FILES "${DGL_SRC_DIR}/DGL.h" DESTINATION inc)
    install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/DGL/shaders" DESTINATION .)
endif()

#---------------------------------------------------------------------------------------- Programs

# Adds a program that uses DGL, copying its shaders folder next to it
if(APPLE)
    set(DGL_PROGRAM_RPATH "@executable_path")
else()
    set(DGL_PROGRAM_RPATH "$ORIGIN")
endif()

function(dgl_add_program name folder)
    add_executable(${name} "${CMAKE_CURRENT_SOURCE_DIR}/${folder}/main.cpp")
    target_link_libraries(${name} PRIVATE DGL)
    set_target_properties(${name} PROPERTIES
        DEBUG_POSTFIX "_d"
        VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:${name}>"
        # Find the DGL library in the program's own folder
        BUILD_RPATH "${DGL_PROGRAM_RPATH}"
        INSTALL_RPATH "${DGL_PROGRAM_RPATH}"
    )
    add_custom_command(TARGET ${name} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/${folder}/shaders" "$<TARGET_FILE_DIR:${name}>/shaders"
        COMMENT "Copying shaders for ${name}")
endfunction()

dgl_add_program(DGL_Template DGL_Template_Project)
dgl_add_program(DGL_Test DGL_Test_Project)

#------------------------------------------------------------------------------------------- Tests

# Run with ctest. The test opens a window and needs it to keep focus, so it can't run at the same time
# as other tests. The time limit stops it if a debug error message box is waiting for an answer.
enable_testing()
add_test(NAME DGL_SelfTest
    COMMAND DGL_Test --selftest
    WORKING_DIRECTORY "$<TARGET_FILE_DIR:DGL_Test>"
)
set_tests_properties(DGL_SelfTest PROPERTIES RUN_SERIAL TRUE TIMEOUT 120)
