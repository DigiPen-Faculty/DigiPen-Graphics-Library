# DigiPen Graphics Library

This is a simple cross-platform library to handle input, graphics, and the application window. Documentation can be found on the [wiki](https://github.com/DigiPen-Faculty/DigiPen-Graphics-Library/wiki) or in the [docs folder](./docs/).

A zip file with the current version of the library files can be found on the [Releases](https://github.com/DigiPen-Faculty/DigiPen-Graphics-Library/releases) page. 

Feel free to create issues for bug reports or feature requests, or to submit pull requests, either for the code or for the documentation.

The repository is structured as follows:
- The [DGL Test folder](./DGL_Test_Project/) contains a Visual Studio project with various development tests. It can also be used as an example for setting up a Visual Studio project that uses DGL.
- The [DigiPen Graphics Library folder](./DigiPen_Graphics_Library/) contains the source code for the DGL and a Visual Studio project. 
- The [docs folder](./docs/) contains a copy of the documentation, which is also available on the [wiki](https://github.com/DigiPen-Faculty/DigiPen-Graphics-Library/wiki) tab of the GitHub repository website. 
- `DGL.sln` in the root folder is a Visual Studio solution which contains both the test and the DGL projects. It needs Visual Studio 2026 (the v145 build tools), and the Vulkan SDK and vcpkg set up as described below.
- `CMakeLists.txt` in the root folder builds the DGL and the test program on Windows, Linux, and macOS.

## Building with CMake (Windows, Linux, and macOS)

You need:
- The [Vulkan SDK](https://vulkan.lunarg.com), with the `VULKAN_SDK` environment variable set. It provides the Vulkan loader and, on macOS, a driver that runs Vulkan on top of Metal. On macOS, choose the system global installation so programs can find the driver, and see [macOS drivers](#macos-drivers) below.
- [vcpkg](https://vcpkg.io), with the `VCPKG_ROOT` environment variable set. It downloads GLFW, glslang (which compiles shaders), stb, and the Vulkan Memory Allocator.
- On macOS, `pkg-config`, which vcpkg needs to build GLFW. With [Homebrew](https://brew.sh): `brew install pkgconf`.
- On Linux, the packages GLFW needs to build, for example on Ubuntu: `sudo apt install pkg-config libxinerama-dev libxcursor-dev xorg-dev libglu1-mesa-dev libwayland-dev libxkbcommon-dev wayland-protocols`.

Then, from the root folder:

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
```

The library, the test program, and its `shaders` folder are put in `build/bin` (`build/bin/Debug` with Visual Studio). Run the program from that folder, since the default shaders are loaded from `shaders/` relative to the working folder. `DGL_Test_d --selftest` runs the automatic checks (`DGL_Test --selftest` for a Release build).

### macOS drivers

DGL works with two Vulkan drivers on macOS:
- **KosmicKrisp** is recommended. It needs Apple silicon and macOS 26 or later, and is included in the Vulkan SDK. Use SDK 1.4.370 or later.
- **MoltenVK** is needed for Intel Macs and for versions of macOS before 26. It is an optional package in recent versions of the SDK, so select it when installing.

If both are installed, DGL uses KosmicKrisp when it is available. To choose a different one, set the `DGL_VULKAN_DEVICE` environment variable to the index of the GPU to use (0, 1, and so on). DGL prints the name of the GPU it chose.

### Packaging a macOS release

On a Mac with Apple silicon, with the setup above, run this from the root folder:

```
./package_macos.sh
```

This creates `build/package/DGL-macOS.zip`, which has the header, the shaders, and the release and debug libraries (`libDGL.dylib` and `libDGL_d.dylib`). macOS doesn't use a separate `.lib` file, since programs link to the `.dylib`. The libraries work on macOS 12 and later, and don't support Intel Macs.

### Using the macOS release

Programs that use the release need the Vulkan SDK on the computer, installed with the system global installation option (see [macOS drivers](#macos-drivers)). The libraries aren't notarized by Apple, so macOS may block them after they are downloaded. To allow them, run this in the folder with the unzipped `DGL` folder:

```
xattr -dr com.apple.quarantine DGL
```

To build a program from that folder:

```
cp -R DGL/shaders .
clang++ -std=c++20 main.cpp -IDGL/inc -LDGL/lib/macos -lDGL -Wl,-rpath,@executable_path/DGL/lib/macos -o game
./game
```

### Platform differences

- The keyboard and mouse checks in the self-test only run on Windows.
- `createConsole` has no effect outside Windows. Output goes to the terminal the program was started from.
- macOS and Wayland (Linux) don't support window icons, and Wayland doesn't let programs set the window position. These calls are ignored there.
- On high resolution displays, Windows (with a display scale above 100%), macOS (Retina), and Wayland make the window larger and draw it with more pixels. Window sizes, mouse positions, and world coordinates aren't affected, but lines look thinner because they are always one pixel wide. X11 (Linux) doesn't make the window larger, so it looks smaller on these displays.
- `DGL_System_GetNativeWindowHandle()` returns NULL outside Windows.


