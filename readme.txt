# Setup #############

All programs were build in Windows with Msys2 build tools (UCRT64 environment).
Install Msys2 build tools:
$ pacman -S mingw-w64-ucrt-x86_64-gcc make mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-autotools

Install GLFW:
Download GLFW source files: https://www.glfw.org/
Build:
$ cd path/to/glfw
$ cmake -S . -B build -G Ninja
$ cd build
$ ninja
Copy include files and library to project folder:
$ cp build/src/libglfw3.a project_folder/res/lib/
$ cp include/GLFW/* project_folder/res/include/glfw/

Install GLAD:
get GLAD: https://glad.dav1d.de/
Select:
    Profile: Core
    API: gl: Version 4.6
    Don't select any extensions
Download zip and extract it.
$ cd path/to/glad
$ cp -r include/* project_folder/res/include/
$ cp src/glad.c project_folder/res/

Install Assimp:
$ pacman -S mingw-w64-ucrt-x86_64-assimp
Needed for projects: 11, 18, 19, 25, 29, 30

Install freetype:
$ pacman -S mingw-w64-ucrt-x86_64-freetype
Needed for project 31

# Building #############

To build all projects, use the Makefile in the root folder:
$ make -B -j 16
To clean all projects:
$ make clean
Each project can also be built/ cleaned with its own Makefile
