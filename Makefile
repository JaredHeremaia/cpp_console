CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2
TARGET := profile_app
SOURCES := main.cpp Person.cpp FactProvider.cpp Preference.cpp GraphRenderer.cpp InputService.cpp StringUtil.cpp

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

clean:
	rm -f $(TARGET)

.PHONY: clean
