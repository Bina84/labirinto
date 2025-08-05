all: labirinto

labirinto: labirinto.c pilha.c pilha.h
	gcc -Wall -o labirinto labirinto.c pilha.c

clean:
	rm -f labirinto
