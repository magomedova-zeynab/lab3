OBJ = main.o insertion_sort.o merge_sort.o stack.o

.PHONY: all clean

all: lab3

clean:
	rm -f lab3 *.o

main.o: main.c stack.h insertion_sort.h merge_sort.h
	gcc -c -o main.o main.c

insertion_sort.o: insertion_sort.c insertion_sort.h stack.h
	gcc -c -o insertion_sort.o insertion_sort.c

merge_sort.o: merge_sort.c merge_sort.h stack.h
	gcc -c -o merge_sort.o merge_sort.c

stack.o: stack.c stack.h
	gcc -c -o stack.o stack.c

lab3: $(OBJ)
	gcc -o lab3 $(OBJ)