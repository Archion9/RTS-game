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

# OS detection
ifeq ($(OS),Windows_NT)
    OS_NAME := Windows
    NULL_OUT := nul
    PATH_SEP := \
    RM := del /s /Q
    MKDIR := mkdir
	TARGET := build/game.exe
else
    OS_NAME := $(shell uname -s)
    NULL_OUT := /dev/null
    PATH_SEP := /
    RM := rm -f
    MKDIR := mkdir -p
	TARGET := build/game
endif

# Finding all source in src and its subdirectories
ifeq ($(OS_NAME),Windows)
    # Finding all .cpp files and then processes each file, current object path and replaces \ to / in order to make it compatible with makefile
	SOURCE := $(shell powershell -NoProfile -Command \
	"Get-ChildItem src -Recurse -Filter *.cpp | ForEach-Object { $$_.FullName.Replace('\','/') }")
else
    SOURCE := $(shell find src -type f -name '*.cpp' 2>$(NULL_OUT))
endif

OBJECTS := $(SOURCE:.cpp=.o)

# Linker flags for windows
ifeq ($(OS_NAME),Windows)
LDLIBS := -lraylib -lwinmm -lgdi32
else
#Linker flags for linux
LDLIBS := -lraylib -lGL -lm -lpthread -lX11
endif

# Default rule
build: $(TARGET)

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
ifeq ($(OS_NAME),Windows)
	@del /s /q $(subst /,\,$(OBJECTS)) $(subst /,\,$(TARGET))
	@powershell -NoProfile -Command "Remove-Item 'build\*' -Recurse -Force"

else
	rm -f $(OBJECTS) $(TARGET) 
	rm -rf "./build/*"
endif

# Everything learnt from this site
# https://makefiletutorial.com/
# https://github.com/chaselambda/makefiletutorial
# Author is chaselambda
# Site was visited at 2026-04-02