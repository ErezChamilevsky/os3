CXX = g++
CXXFLAGS = -pthread -g
TARGET = ex3.out
SRCS = producer.cpp utilities.cpp screenManager.cpp coEditor.cpp dispatcher.cpp ex3.cpp

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET)