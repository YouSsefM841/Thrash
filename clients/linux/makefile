C= gcc
socketc = sockc
enum = enum

all : pilgrim 

pilgrim : main.o sockc.o enum.o
	$(C) main.o sockc.o enum.o -o pilgrim

enum.o : $(enum)/enum.c $(enum)/enum.h
	$(C) -c $(enum)/enum.c -o enum.o

main.o : main.c $(socketc)/sockc.h $(enum)/enum.h
	$(C) -c main.c -o main.o

sockc.o : $(socketc)/sockc.c $(socketc)/sockc.h	
	$(C) -c $(socketc)/sockc.c -o sockc.o

clean :
	rm -f *.o pilgrim	