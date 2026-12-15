CXX = g++
CXXFLAGS = -std=c++17 -Wall
TARGET = main
SRC = main.cpp jogo.cpp robo.cpp obstaculos.cpp arquivos.cpp desenho.cpp bfs.cpp

# Detecta Windows vs Unix (macOS/Linux)
ifeq ($(OS),Windows_NT)
    TARGET := $(TARGET).exe
    CXXFLAGS += -IC:/raylib/raylib/src
    LDFLAGS = -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
    RUN = $(TARGET)
    RM = del /Q
else
    UNAME_S := $(shell uname -s)
    RUN = ./$(TARGET)
    RM = rm -f
    ifeq ($(UNAME_S),Darwin) # macOS
        CXX = clang++
        BREW_PREFIX := $(shell brew --prefix)
        CXXFLAGS += -I$(BREW_PREFIX)/include
        LDFLAGS = -L$(BREW_PREFIX)/lib -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo
    else # Linux
        CXXFLAGS += $(shell pkg-config --cflags raylib)
        LDFLAGS = $(shell pkg-config --libs raylib) -lGL -lm -lpthread -ldl -lrt -lX11
    endif
endif

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

run: all
	$(RUN)

clean:
	$(RM) $(TARGET)
