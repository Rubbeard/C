l:
	gcc -c main5a.c io5a.c myf5a.c sort.c
	gcc main5a.o io5a.o myf5a.o sort.o  -o lab5a -lreadline

ST:
	valgrind ./lab5a -o txt /home/r/txt.txt
SB:
	valgrind ./lab5a -o bin /home/r/bin.txt
TB:
	valgrind ./lab5a -i txt /home/r/txt.txt -o bin /home/r/bin.txt
BT:
	valgrind ./lab5a -i bin /home/r/bin.txt -o txt /home/r/txt.txt
SS:
	valgrind ./lab5a
TT:
	valgrind ./lab5a -i txt /home/r/txt.txt -o txt /home/r/txt2.txt
TS:
	valgrind ./lab5a -i txt /home/r/txt.txt
BS:
	valgrind ./lab5a -i bin /home/r/bin.txt
BB:
	valgrind ./lab5a -i bin /home/r/bin.txt -o bin /home/r/bin2.txt
