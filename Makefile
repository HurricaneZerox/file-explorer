CC = g++
CFLAGS = --std=c++23 -g

SRC_DIR = src
MAIN_FILE = $(SRC_DIR)/main.cpp
CORE_SRC = $(shell find $(SRC_DIR) -name '*.cpp')

SRC = $(CORE_SRC)
LIBS = -lwayland-client -lxdg -lEGL -lwayland-egl -lxkbcommon  -lGL
OBJDIR = build/tmp
OBJ = $(SRC:%.cpp=$(OBJDIR)/%.o)
DEP = $(SRC:%.cpp=$(OBJDIR)/%.d)

TARGET = build/a

default: $(TARGET)

.PHONY: clean
.PHONY: docs
.PHONY: test

$(OBJDIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -c $< -o $@

$(TARGET): $(OBJ)
	$(CC) $(OBJ) $(LIBS) $(ENGINE_STATIC_LIB) -o $(TARGET)

-include $(DEP)

shaders:
	glslc resources/shader/main.vert -o resources/shader/bin/main.vert.spv
	glslc resources/shader/main.frag -o resources/shader/bin/main.frag.spv
