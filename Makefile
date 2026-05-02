# Compiler settings
CC = cc
MPICC = cc
CFLAGS = -O3 -I.

# Object files
OBJS = arraymalloc.o sandio.o
SERIAL_OBJS = arraymalloc.o sandio.o

# Executables
PARALLEL = sandpile-2d
SERIAL = sandpile-newbcs

# Default target (parallel only)
all: $(PARALLEL)

# Build both parallel and serial
both: $(PARALLEL) $(SERIAL)

# Parallel executable
$(PARALLEL): sandpile-2d.o $(OBJS)
	$(MPICC) $(CFLAGS) -o $(PARALLEL) sandpile-2d.o $(OBJS)

# Serial executable
$(SERIAL): sandpile-newbcs.o $(SERIAL_OBJS)
	$(CC) $(CFLAGS) -o $(SERIAL) sandpile-newbcs.o $(SERIAL_OBJS)

# Object file rules
sandpile-2d.o: sandpile-2d.c sandpile-2d.h
	$(MPICC) $(CFLAGS) -c sandpile-2d.c

sandpile-newbcs.o: sandpile-newbcs.c sandpile.h
	$(CC) $(CFLAGS) -c sandpile-newbcs.c

arraymalloc.o: arraymalloc.c arraymalloc.h
	$(CC) $(CFLAGS) -c arraymalloc.c

sandio.o: sandio.c sandpile-2d.h
	$(CC) $(CFLAGS) -c sandio.c

# Clean
clean:
	rm -f $(PARALLEL) $(SERIAL) *.o

.PHONY: all both clean
