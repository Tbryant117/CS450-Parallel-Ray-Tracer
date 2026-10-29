CC = g++ # Compiler Command
DEBUG = -g
CFLAGS = -Wall -c $(DEBUG) # Compiler Flags
LFLAGS = $(DEBUG) # Linker Flags
SRC_DIR = ./src
BUILD_DIR = ./build
OUTPUT_DIR = ./output

$(BUILD_DIR) $(OUTPUT_DIR):
	mkdir -p $@

$(BUILD_DIR)/raycast : $(BUILD_DIR)/raycast.o $(BUILD_DIR)/scene.o $(BUILD_DIR)/ppm.o $(BUILD_DIR)/v3math.o $(BUILD_DIR)/sceneParser.o
	$(CC) $(LFLAGS) $^ -o $@

$(BUILD_DIR)/raycast.o : $(SRC_DIR)/raycast.cpp | $(BUILD_DIR)
	$(CC) -I./include $(CFLAGS) $< -o $@

$(BUILD_DIR)/scene.o : $(SRC_DIR)/scene.cpp | $(BUILD_DIR)
	$(CC) -I./include $(CFLAGS) $< -o $@

$(BUILD_DIR)/ppm.o : $(SRC_DIR)/ppm.cpp | $(BUILD_DIR)
	$(CC) -I./include $(CFLAGS) $< -o $@

$(BUILD_DIR)/v3math.o : $(SRC_DIR)/v3math.cpp | $(BUILD_DIR)
	$(CC) -I./include $(CFLAGS) $< -o $@

$(BUILD_DIR)/sceneParser.o : $(SRC_DIR)/sceneParser.cpp | $(BUILD_DIR)
	$(CC) -I./include $(CFLAGS) $< -o $@
clean:
	rm -f $(BUILD_DIR)/*.o $(BUILD_DIR)/raycast $(OUTPUT_DIR)/*.ppm