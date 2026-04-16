CXX = clang++
CXX_FLAGS = -Wall -fsanitize=thread -std=c++20 -O3

TARGET = warehouse
SOURCES = main.cpp Warehouse.cpp Truck.cpp helpers.cpp
OBJECTS = $(SOURCES:.cpp=.o)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXX_FLAGS) $(OBJECTS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXX_FLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) *.o

.PHONY: clean
