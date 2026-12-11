CC = g++
DEBUG = -g
LIB = -fopenmp
CFLAGS = -Wall -c -O3 $(DEBUG) $(LIB)
LFLAGS = $(DEBUG) $(LIB)
SRC_DIR = ./src
BUILD_DIR = ./build
OUTPUT_DIR = ./output

all: $(BUILD_DIR)/raycast | $(OUTPUT_DIR)

$(BUILD_DIR) $(OUTPUT_DIR):
	mkdir -p $@

$(BUILD_DIR)/raycast : $(BUILD_DIR)/raycast.o $(BUILD_DIR)/scene.o $(BUILD_DIR)/ppm.o $(BUILD_DIR)/v3math.o $(BUILD_DIR)/sceneParser.o $(BUILD_DIR)/objParser.o $(BUILD_DIR)/AABB.o $(BUILD_DIR)/BVH.o
	$(CC) $(LFLAGS) $^ -o $@

$(BUILD_DIR)/%.o : $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CC) -I./include $(CFLAGS) $< -o $@

clean:
	rm -f $(BUILD_DIR)/*.o $(BUILD_DIR)/raycast $(OUTPUT_DIR)/*.ppm