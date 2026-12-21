#ifndef PORTABILIDADE_H
#define PORTABILIDADE_H
#include <stddef.h>
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define RESET   "\033[0m"
#define BOLD "\033[1m"

void limpar_buffer(void);
int ler_linha(char *texto, size_t tamanho);
int ler_inteiro(int *valor, int minimo, int maximo);
void inicializar_terminal(void);
void limpar_tela(void);
void esperar(int ms);

#endif