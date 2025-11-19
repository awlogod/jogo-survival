CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
TARGET = survivor_terminal
SOURCE = main.cpp

# Detecta o sistema operacional
UNAME_S := $(shell uname -s)

# Flags específicas por sistema
ifeq ($(UNAME_S),Linux)
    CXXFLAGS += -DLINUX
endif
ifeq ($(UNAME_S),Darwin)
    CXXFLAGS += -DMACOS
endif

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE)

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run

