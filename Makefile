CXX      := g++
CXXFLAGS := -Wall -Wextra -g -O0
LDFLAGS  := -lglut -lGLU -lGL -lXrandr -lX11 -lm

SRCS     := main.cpp menu.cpp game.cpp settings.cpp window.cpp
OBJS     := $(SRCS:.cpp=.o)
BIN_DIR  := bin
TARGET   := $(BIN_DIR)/template

.PHONY: all run clean

all: $(TARGET)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BIN_DIR) $(OBJS)
