all: image main
	gcc -o exec image.o main.o

image:
	gcc -o image.o -c image.c

main:
	gcc -o main.o -c main.c

clean:
	rm exec *.o