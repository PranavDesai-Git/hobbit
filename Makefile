CXX = g++
CXXFLAGS = -Wall -Wextra -O2 -g -std=c++23 -Iinclude -MMD -MP

SRC_DIR = src
OBJ_DIR = obj
TARGET = hobbit

ALL_SRC = $(wildcard $(SRC_DIR)/*.cpp)
SRC = $(filter-out $(SRC_DIR)/main.cpp, $(ALL_SRC))

OBJ = $(OBJ_DIR)/main.o $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRC))
DEPS = $(OBJ:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET)

$(OBJ_DIR)/main.o: $(SRC_DIR)/main.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR) $(TARGET) compile_commands.json

-include $(DEPS)

.PHONY: all clean
