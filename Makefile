CXX = g++
CXXFLAGS = -g -std=c++17 -Wall -pedantic
LD = g++

SRC=$(wildcard src/*.cpp)
HDR=$(wildcard src/*.h)
OBJ=$(patsubst src/%.cpp, build/%.o, $(SRC))

.PHONY: all clean sromomic run doc

all: compile

sromomic: $(OBJ)
	$(LD) $(CXXFLAGS) -o $@ $^

compile: sromomic

build/%.o: src/%.cpp build
	$(CXX) $(CXXFLAGS) -c -o $@ $<

build:
	mkdir build

-include build/Makefile.d

build/Makefile.d: build $(SRC) $(HDR)
	$(CXX) -MM $(SRC) > $@

clean:
	rm -rf sromomic build doc

run: compile
	./sromomic

doc: doc/index.html

doc/index.html: Doxyfile examples/zadani.md $(wildcard src/*)
	doxygen Doxyfile
