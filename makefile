CC = gcc
CFLAGS = -Wall -g
TARGET = ssi
SOURCES = ssi.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES) -lreadline

clean:
	rm -f $(TARGET)

