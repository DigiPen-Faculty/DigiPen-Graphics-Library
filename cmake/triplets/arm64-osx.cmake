# Replaces vcpkg's own arm64-osx settings, adding the minimum macOS version. Without it, the
# dependencies only support the version of macOS they were built on.
# Keep the version the same as CMAKE_OSX_DEPLOYMENT_TARGET in CMakeLists.txt.
set(VCPKG_TARGET_ARCHITECTURE arm64)
set(VCPKG_CRT_LINKAGE dynamic)
set(VCPKG_LIBRARY_LINKAGE static)

set(VCPKG_CMAKE_SYSTEM_NAME Darwin)
set(VCPKG_OSX_ARCHITECTURES arm64)
set(VCPKG_OSX_DEPLOYMENT_TARGET 12.0)
