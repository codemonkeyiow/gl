CXX      := g++
CXXFLAGS := -Wall -Wextra -g -O0
LDFLAGS  := -lglut -lGLU -lGL -lXrandr -lX11 -lm

SRC      := template.cpp
BIN_DIR  := bin
TARGET   := $(BIN_DIR)/template

.PHONY: all run clean

all: $(TARGET)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(TARGET): $(SRC) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $< $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BIN_DIR)
