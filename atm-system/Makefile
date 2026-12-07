CC = cc
CFLAGS = -Wall -Wextra -pedantic
objects = src/main.o src/system.o src/auth.o src/db.o
test_objects = src/auth.o src/db.o

.PHONY: all test clean

all: atm

atm : $(objects)
	$(CC) $(CFLAGS) -o atm $(objects) -lsqlite3

test : $(test_objects) tests/test_atm.c
	$(CC) $(CFLAGS) -o test_atm tests/test_atm.c $(test_objects) -lsqlite3
	./test_atm
	rm -f test_atm

%.o : %.c src/header.h
	$(CC) $(CFLAGS) -c -o $@ $<

clean :
	rm -f $(objects) atm test_atm data/fifo_*
