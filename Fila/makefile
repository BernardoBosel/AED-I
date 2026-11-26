cc = gcc
cflags = -Wall -Wextra -std=c99 -g

# compila tudo
all: estatica encadeada

# executavel da versao estatica
estatica: main.o pilha_estatica.o
	$(cc) main.o pilha_estatica.o -o pilha_estatica

# executavel da versao encadeada
encadeada: main.o pilha_encadeada.o
	$(cc) main.o pilha_encadeada.o -o pilha_encadeada

%.o: %.c pilha.h
	$(cc) $(cflags) -c $< -o $@

run_estatica: estatica
	./pilha_estatica

run_encadeada: encadeada
	./pilha_encadeada

clean:
	rm -f *.o pilha_estatica pilha_encadeada
