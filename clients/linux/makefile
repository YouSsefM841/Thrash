C= gcc
socketc = sockc
enum = enum
filehandler = filehandler

all : pilgrim 

pilgrim : main.o sockc.o enum.o filehandler.o
	$(C) main.o sockc.o enum.o filehandler.o -o pilgrim

filehandler.o : $(filehandler)/filehandler.c $(filehandler)/filehandler.h
	$(C) -c $(filehandler)/filehandler.c -o filehandler.o
enum.o : $(enum)/enum.c $(enum)/enum.h
	$(C) -c $(enum)/enum.c -o enum.o

main.o : main.c $(socketc)/sockc.h $(enum)/enum.h $(filehandler)/filehandler.h
	$(C) -c main.c -o main.o

sockc.o : $(socketc)/sockc.c $(socketc)/sockc.h	
	$(C) -c $(socketc)/sockc.c -o sockc.o

clean :
	rm -f *.o pilgrim	