main:
	gcc -c -o main.o main.c
	gcc -c -o progetto.o progetto.c
	gcc main.o progetto.o -o main
