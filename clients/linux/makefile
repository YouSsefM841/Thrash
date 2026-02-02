C= gcc
socketc = sockc

all : pilgrim 

pilgrim : main.o sockc.o
	$(C) main.o sockc.o -o pilgrim

main.o : main.c $(socketc)/sockc.h
	$(C) -c main.c -o main.o

sockc.o : $(socketc)/sockc.c $(socketc)/sockc.h	
	$(C) -c $(socketc)/sockc.c -o sockc.o

clean :
	rm -f *.o pilgrim	