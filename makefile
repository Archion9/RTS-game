# Tutorial to me
# $@ target
# $^ all prerequisites
# $< first prerequisite
# $? all prerequisites newer than the target


# = is recursive, := the imperative way
CXX := g++
CXXFLAGS := -Wall -Wextra -Wno-missing-field-initializers -fno-rtti -std=c++17 # Compiler flags
CPPFLAGS := -I./raylib/src/ # Includes
LDFLAGS := -L./raylib/src/ # Library path

# Linker flags for windows
ifeq ($(OS), Windows_NT)
LDLIBS := -lraylib -lwinmm -lgdi32
else
#Linker flags for linux
LDLIBS := -lraylib -lGL -lm -lpthread -lX11
endif

SOURCE := $(wildcard src/*.cpp) $(wildcard src/*/*.cpp) $(wildcard src/*/*/*.cpp)

OBJECTS := $(SOURCE:.cpp=.o)

ifeq ($(OS), Windows_NT)
	TARGET := build/game.exe
else
	TARGET := build/game
endif

# Default rule
all: $(TARGET) run

$(TARGET): $(OBJECTS) 
	$(CXX) $(CXXFLAGS) $^ $(LDFLAGS) $(LDLIBS) -o $(TARGET)

# Pattern rule to compile .cpp files to .o files
# I don't need Linker flags yet
%.o : %.cpp
	$(CXX) -c $(CXXFLAGS) $(CPPFLAGS) $< -o $@ 
	

raylib:
	@cd raylib/src/ && make clean && make
	
run: $(TARGET)
	$(TARGET)

.PHONY: clean raylib

clean:
ifeq ($(OS), Windows_NT)
# Windows command /s for all subdirectories and /q for not getting asked for confirmation
# subst is to replace / with \ so it won't break the path
	del /s /q  $(subst /,\,$(TARGET)) $(subst /,\,$(OBJECTS))
else
	rm -f $(TARGET) $(OBJECTS)
endif

# Everything learnt from this site
# https://makefiletutorial.com/
# https://github.com/chaselambda/makefiletutorial
# Author is chaselambda
# Site was visited at 2026-04-02