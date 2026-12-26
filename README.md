# BE SURE TO DO BEFORE BUIDLING/AND CREATING PROJECT

1: In the launch.json change program "PROJECT_NAME" to what project is called
    ("program": "${workspaceFolder}/build/"PROJECT_NAME".exe",)

2: In CMakeLists.txt change "PROJECT_NAME" to what project is called
    line 2: project("PROJECT_NAME" LANGUAGES CXX)
    line 10: add_executable("PROJECT_NAME" Source/main.cpp)
    line 11: set_property(TARGET "PROJECT_NAME" PROPERTY CXX_STANDARD 20)

3: In debug.sh change "PROJECT_NAME" to what project is called
    gdb ./build/"PROJECT_NAME.exe

4: In run.sh change "PROJECT_NAME" to what is called
    ./build/PROJECT_NAME.exe

5: In Source folder create a main.cpp
6: If no .EXE shows up type this command...."cmake --build build"

7: when using RenderDoc makes sure the 4 .dll's are in your build folder 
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
2: cmake --build build --config Debug