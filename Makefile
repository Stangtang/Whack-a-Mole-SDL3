CC = clang++
CFLAGS = -std=c++20 -Wall -Wextra -Wpedantic
LDLIBS = -lSDL3 -lSDL3_image
SOURCES = source/*.cpp
TARGET = Whack-a-Mole

.PHONY: all run clean

all: $(TARGET) run

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $@ $(LDLIBS)

run:
	./$(TARGET)

clean:
	rm -f $(TARGET)