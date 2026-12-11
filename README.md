# CS450 Final Project: Parallel Raytracer with BVH

## Usage
- To build: Type `make` into the commmand line while in the root directory. Use `make clean` to clean build directory.


- To run use the command:<br>

        ./build/raycast image_width image_height input.scene output.ppm

- There are example scene/mesh files in the `examples` directory
- All example scenes cameras have an aspect ratio of 4:3, so set output dimensions accordingly to avoid squashing/stretching

- When running **don't** change directory, Run from project root as specified above

## Known Issues
- Scene file parser is unable to handle illegal files gracefully, please only use legal scene files
- OBJ file parser can only parse lines starting with v or f and that contain no slashes and exactly 3 entries

## Authors
Tyler Bryant, twb89@nau.edu
Tyler Jeffrey, tsj78@nau.edu
Aidan Sullivan, aps296@nau.edu
