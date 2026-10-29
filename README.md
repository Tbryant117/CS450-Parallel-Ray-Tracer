# IMG 410 Final Project: Rendering Triangles

## Usage
- To build: Type `make` into the commmand line while in the root directory. Use `make clean` to clean build directory.


- To run use the command:<br>

        ./build/raycast image_width image_height input.scene output.ppm

- There are example scene files in the `examples` directory
    
    **NOTE:** camera aspect ratio for `Earth_With_Moon.scene` is 2:1, set image_width and image_height accordingly to avoid a stretched image

- Textures are stored in base directory for simplicity.
- When running **don't** change directory, Run from project root as specified above

## Known Issues
- Scene file parser is unable to handle illegal files gracefully, please only use legal scene files

## Author
Tyler Bryant, twb89@nau.edu
