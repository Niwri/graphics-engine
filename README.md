# graphics-engine
Just a lil personal sandbox using OpenGL 

# Set-up instructions for Linux 
1) Ensure you have GLFW3 by installing `sudo apt-get install libglfw3-dev`
2) Ensure you have GCC by installing `sudo apt-get install gcc`
3) Ensure you have GLM by installing from 'https://github.com/g-truc/glm' and ensure that there is "/usr/local/include/glm"
3) Run `mkdir build && cd build && cmake .. && make`
4) Then run `./graphics-engine.exe` 

# Set-up instructions for Window 
1) Run `mkdir build` in a terminal, then run `cd build`, and `cmake ..`
2) Open `Developer Command Prompt for VS 2022` and `cd /d` into the build directory
3) Run `msbuild graphics_engine.sln /p:Configuration=(Debug|Release)`
4) Then go to the root directory and run`.\build\(Debug or Release)\graphics-engine.exe` 

# Add scripts
1) In the `scripts` folder, look at `scripts/src/example.cpp` for an example of how to include a script. Ensure that the last line, `REGISTER_SCRIPT(...)` is added to register the script's functions. Thus far, only the `setup`, `input`, `loop`, and `exit` functions are supported. Helper functions may be added as desired. 