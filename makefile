CC = g++
CFLAGS = -c -std=c++11
OBJS = puzzlevania.o tests.o

puzzlevania: $(OBJS)
	$(CC) $(OBJS) -o puzzlevania

puzzlevania.o: puzzlevania.cpp puzzlevania.h
	$(CC) $(CFLAGS) puzzlevania.cpp

tests.o: tests.cpp puzzlevania.h
	$(CC) $(CFLAGS) tests.cpp

.PHONY: clean
clean:
	rm -f $(OBJS) puzzlevania
