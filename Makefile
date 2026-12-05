CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
TARGET   = sms
SRC      = src/main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe students.txt

.PHONY: all run clean
