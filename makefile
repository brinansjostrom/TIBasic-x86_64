OBJECTS = main.o loader.o lexer.o
CFLAGS = -Wall -g -c -Iinclude
CC = gcc
EXE = build/TIBasicM0
TEST_BUILDS = tests/test_loader.out

#Compile all
default: all
all: $(OBJECTS) 
	$(CC) -o $(EXE) $(OBJECTS)

main.o: src/main.c
	$(CC) $(CFLAGS) -o main.o src/main.c


loader.o: src/loader.c
	$(CC) $(CFLAGS) -o loader.o src/loader.c

lexer.o: src/lexer.c
	$(CC) $(CFLAGS) -o lexer.o src/lexer.c

clean:
	rm *.o $(OBJECTS) $(EXE) $(TEST_BUILDS)


# test cases
