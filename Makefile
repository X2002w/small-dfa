CC = gcc
CFLAGS = -Wall -Og -std=c11
SRC = main.c
TARGET = dfa

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

