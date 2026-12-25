CC     = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude
SRCS   = src/main.c src/input_browse.c src/query.c src/manage.c

ifeq ($(OS),Windows_NT)
    TARGET = flight_system.exe
    RM     = del /Q
else
    TARGET = flight_system
    RM     = rm -f
endif

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	-$(RM) $(TARGET)