CFLAGS = -g -Wall
COMPILER = g++

lizard: lizard.cpp
	$(COMPILER) $(CFLAGS) -o lizard lizard.cpp

clean:
	rm -f lizard
	rm -f *.o