CC      = gcc
CFLAGS  = -Wall -Wextra -O2 -pthread
TARGET  = hw2_page_reclamation
N      ?= 64
M      ?= 20

all: $(TARGET)

$(TARGET): hw2_page_reclamation.c
	$(CC) $(CFLAGS) -o $@ $<

run: $(TARGET)
	./$(TARGET) $(N) $(M)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
