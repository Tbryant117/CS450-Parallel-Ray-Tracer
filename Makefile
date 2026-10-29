CC = g++ # Compiler Command
DEBUG = -g
CFLAGS = -Wall -c $(DEBUG) # Compiler Flags
LFLAGS = $(DEBUG) # Linker Flags
SRC_DIR = ./src
BUILD_DIR = ./build
OUTPUT_DIR = ./output

raycast : raycast.o scene.o ppm.o v3math.o sceneParser.o
	$(CC) $(LFLAGS) $(BUILD_DIR)/raycast.o $(BUILD_DIR)/scene.o $(BUILD_DIR)/ppm.o $(BUILD_DIR)/v3math.o $(BUILD_DIR)/sceneParser.o -o $(BUILD_DIR)/raycast

raycast.o : $(SRC_DIR)/raycast.cpp 
	$(CC) -I./include $(CFLAGS) $(SRC_DIR)/raycast.cpp -o $(BUILD_DIR)/raycast.o

scene.o : $(SRC_DIR)/scene.cpp
	$(CC) -I./include $(CFLAGS) $(SRC_DIR)/scene.cpp -o $(BUILD_DIR)/scene.o

ppm.o : $(SRC_DIR)/ppm.cpp
	$(CC) -I./include $(CFLAGS) $(SRC_DIR)/ppm.cpp -o $(BUILD_DIR)/ppm.o

v3math.o : $(SRC_DIR)/v3math.cpp 
	$(CC) -I./include $(CFLAGS) $(SRC_DIR)/v3math.cpp -o $(BUILD_DIR)/v3math.o

sceneParser.o : $(SRC_DIR)/sceneParser.cpp
	$(CC) -I./include $(CFLAGS) $(SRC_DIR)/sceneParser.cpp -o $(BUILD_DIR)/sceneParser.o
clean:
	\rm $(BUILD_DIR)/*.o $(BUILD_DIR)/raycast $(OUTPUT_DIR)/*.ppm