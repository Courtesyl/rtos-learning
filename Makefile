CC     = gcc
CFLAGS = -Wall -Wextra -std=c99 -masm=intel
LDFLAGS =
OBJS   = main.o rtos.o

rtos: $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

main.o: main.c rtos.h
rtos.o: rtos.c rtos.h

.PHONY: clean
clean:
	rm -f rtos *.o