CC = gcc
CFLAGS = -Wall -Wextra -g
OBJ = hash.o hashmap.o node.o main.o
TARGET = main

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

hash.o: hash.c hash.h
	$(CC) $(CFLAGS) -c hash.c

hashmap.o: hashmap.c hashmap.h node.h hash.h
	$(CC) $(CFLAGS) -c hashmap.c

node.o: node.c node.h
	$(CC) $(CFLAGS) -c node.c

main.o: main.c hashmap.h
	$(CC) $(CFLAGS) -c main.c

clean:
	rm -f $(OBJ) $(TARGET)
