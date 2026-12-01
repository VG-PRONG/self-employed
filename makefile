CC = gcc
CFLAGS = -Wall -Wextra -g $(shell pkg-config --cflags gtk4)
LDLIBS = $(shell pkg-config --libs gtk4) -lbluetooth
autonomous_lock: src/autonomous_lock.c
	$(CC) $(CFLAGS) src/autonomous_lock.c -o Lock_PC $(LDLIBS)
clean:
	rm -f Lock_PC
.PHONY: clean
 
