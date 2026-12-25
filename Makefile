CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
TARGET = lab3
OBJS = main.o app.o dek.o sort.o file_io.o

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c app.h
	$(CC) $(CFLAGS) -c main.c -o main.o

app.o: app.c app.h dek.h sort.h file_io.h
	$(CC) $(CFLAGS) -c app.c -o app.o

dek.o: dek.c dek.h
	$(CC) $(CFLAGS) -c dek.c -o dek.o

sort.o: sort.c sort.h dek.h
	$(CC) $(CFLAGS) -c sort.c -o sort.o

file_io.o: file_io.c file_io.h dek.h
	$(CC) $(CFLAGS) -c file_io.c -o file_io.o

run: $(TARGET)
	./$(TARGET) $(ARGS)

clean:
	rm -f $(OBJS) $(TARGET)
