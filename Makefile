CC=gcc
CFLAGS=-O2 -Wall -Wextra
OBJS=twofish.o twofish_cli.o

all: twofish.exe

%.o: %.c std_defs.h
	$(CC) $(CFLAGS) -c $< -o $@

twofish.exe: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

clean:
	del /Q *.o twofish.exe 2>NUL || exit 0

.PHONY: all clean

