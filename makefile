# Compiler and flags
CXX := g++
CXXFLAGS := -std=c++20 -O2 -Wall -Wextra \
    -Iinclude -Isrc -Isrc/gui -Isrc/imgui -I/usr/include/SDL2



# Linker flags
LDFLAGS := -lSDL2 -lGL -ldl -lpthread -lSDL2_ttf -lSDL2_image -lSDL2_mixer -lssl -lcrypto -lz

# Additional libs
LIBS := -lboost_system -lboost_thread

# Directory structure
SRC_DIR := src
BUILD_DIR := build
BIN_DIR := $(BUILD_DIR)/bin
OBJ_DIR := $(BUILD_DIR)/obj

# Executable target
TARGET := $(BIN_DIR)/goquant_simulator

# ImGui sources
IMGUI_SRC = \
    src/imgui/imgui.cpp \
    src/imgui/imgui_draw.cpp \
    src/imgui/imgui_tables.cpp \
    src/imgui/imgui_widgets.cpp \
    src/imgui/backends/imgui_impl_sdl2.cpp \
    src/imgui/backends/imgui_impl_opengl3.cpp


# All .cpp source files
SRC := $(filter-out $(IMGUI_SRC), $(shell find $(SRC_DIR) -name '*.cpp' ! -path "*/imgui/*" ! -path "*/freetype/*"))
SRC += $(IMGUI_SRC)



OBJ := $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRC))

# Build target
$(TARGET): $(OBJ)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS) $(LIBS)

# Compile object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean
.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)
