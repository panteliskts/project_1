CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O3 -Wall -Wextra -pedantic
CXXFLAGS += -MMD -MP -pthread -Iinclude

# OpenCV 4.x ships opencv4.pc, OpenCV 5.x ships opencv5.pc. Its headers are
# included as system headers so -pedantic only warns about our own code.
OPENCV_PC     := $(shell pkg-config --exists opencv4 && echo opencv4 || echo opencv5)
OPENCV_CFLAGS := $(patsubst -I%,-isystem %,$(shell pkg-config --cflags $(OPENCV_PC)))
OPENCV_LIBS   := $(shell pkg-config --libs $(OPENCV_PC))

EIGEN_CFLAGS := $(patsubst -I%,-isystem %,$(shell pkg-config --cflags eigen3))
CXXFLAGS     += $(EIGEN_CFLAGS)

CORE_SRC := $(wildcard src/core/*/*.cpp)
PIPE_SRC := $(wildcard src/pipeline/*/*.cpp)
CORE_OBJ := $(CORE_SRC:src/%.cpp=build/%.o)
PIPE_OBJ := $(PIPE_SRC:src/%.cpp=build/%.o)

.PHONY: all clean

all: search verify

# 1η εργασία
search: $(CORE_OBJ) $(PIPE_OBJ) build/main.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(OPENCV_LIBS)

# 2η εργασία: αναζήτηση C υποψηφίων και γεωμετρική επαλήθευση
verify: $(CORE_OBJ) $(PIPE_OBJ) build/project2/verify.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(OPENCV_LIBS)

build/core/%.o: src/core/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(OPENCV_CFLAGS) -c $< -o $@

build/project2/%.o: project2/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(OPENCV_CFLAGS) -c $< -o $@

clean:
	rm -rf build search verify

-include $(wildcard build/*.d build/*/*.d build/*/*/*.d)