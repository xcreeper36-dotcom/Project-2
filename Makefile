CXX ?= g++
CXXFLAGS ?= -std=c++20 -Wall -Wextra -Wpedantic -Werror -O2
SOURCES := $(wildcard src/*.cpp)
HEADERS := $(wildcard src/*.hpp)
CORE := $(filter-out src/main.cpp,$(SOURCES))
.PHONY: all test clean
all: build/graph
build/graph: $(SOURCES) $(HEADERS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $@
build/check: $(CORE) $(HEADERS) tests/check.cpp tests/TestSupport.hpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(CORE) tests/check.cpp -o $@
test: all build/check
	./build/check
clean:
	rm -rf build
