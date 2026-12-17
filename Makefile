CC = cc
CFLAGS = -Wall -Wextra -Iinclude
TARGET = distributeur
SRCS = main.c src/operation.c

all: $(TARGET)

$(TARGET): $(SRCS) include/struct.h include/operation.h
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET) a.out *.o

re: clean all

.PHONY: all clean re

#gcc -Wall -Wextra -Iinclude main.c src/operation.c -o distributeur