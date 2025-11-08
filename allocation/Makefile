CC := g++
CFLAGS := -Wall -Wextra -O2 -std=c++17
LDFLAGS :=
SRC := $(wildcard *.cpp)
OBJ := $(SRC:.cpp=.o)
TARGET := allocator
.PHONY: all clean

all: $(TARGET)
$(TARGET): $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $^
%.o: %.cpp
	$(CC) $(CFLAGS) -c $< -o $@
clean:
	rm -f $(OBJ) $(TARGET)