CFLAGS=-Wall -Wextra -std=c99
LDLIBS=-lraylib -lGL -lm -lpthread -ldl -lrt -lX11

all:
	$(CC) $(CFLAGS) main.c -o game $(LDLIBS)