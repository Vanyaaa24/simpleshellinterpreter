CC = gcc
CFLAGS = -Wall -g
TARGET = hello

all: $(TARGET)

$(TARGET): hello.c
	$(CC) $(CFLAGS) hello.c -o $(TARGET)

clean:
	rm -f $(TARGET)