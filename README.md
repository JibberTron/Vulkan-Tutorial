# BE SURE TO DO BEFORE BUIDLING/AND CREATING PROJECT

---- Instead of manually filling out your project name in place of "PROJECT_NAME" we can use ${PROJECT_NAME}
---- in set() we have to manually set the project's name

1: In the launch.json change program "PROJECT_NAME" to what project is called
    (
        "program": "${workspaceFolder}/build/"PROJECT_NAME".exe",
        "cwd": "${workspaceFolder} (we do not want /build as a part of this as the debugger will never leave the /build version and could cause unexplained debugging false fails)
    )

2: In CMakeLists.txt change "PROJECT_NAME" to what project is called
    line 2: project("PROJECT_NAME" LANGUAGES CXX)
    line 10: add_executable("PROJECT_NAME" Source/main.cpp)
    line 11: set_property(TARGET "PROJECT_NAME" PROPERTY CXX_STANDARD 20)

3: In debug.sh change "PROJECT_NAME" to what project is called
    gdb ./build/"PROJECT_NAME.exe (THIS IS IF USING GDB AS A DEBUGGER)

4: In run.sh change "PROJECT_NAME" to what is called
    ./build/Debug/PROJECT_NAME.exe

5: In Source folder create a main.cpp
6: if a build file exists remove it with "rm -rf build"
7: have cmake set up debugger with "cmake --preset msvc-Debug"
8: have cmake create your build folder with "cmake --build build --config Debug

9: when using RenderDoc makes sure the 4 .dll's are in your build folder 
C:\msys64\mingw64\bin\libgcc_s_seh-1.dll
C:\msys64\mingw64\bin\libstdc++-6.dll
C:\msys64\mingw64\bin\glfw3.dll
C:\msys64\mingw64\bin\libwinpthread-1.dll

DO ALL OF THIS BEFORE YOU OPEN THE FOLDER IS VS CODE

## Adding Dependencies

find_package(PROJECT_NAME CONFIG REQUIRED)
      -  (replace PROJECT_NAME with your projects name)

target_link_libraries(PROJECT_NAME PRIVATE raylib) 
      -  (replace PROJECT_NAME with your projects name, replace "raylib" with the library your adding into the project)

## Initial Building Project
- this project is build for msvc debugger, uses Vulkan and has glfw installed on msvc
- first complete above steps setting up projects name
1: (if build file exists) rm -rf build
2: cmake --preset msvc-debug
3: cmake --build build --config Debug