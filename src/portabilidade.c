#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif
#include "portabilidade.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#include <io.h>
#define terminal() _isatty(_fileno(stdin)) && _isatty(_fileno(stdout))
#else
#include <unistd.h>
#define terminal() (isatty(STDIN_FILENO) && isatty(STDOUT_FILENO))
#endif

void inicializar_terminal(void)
{
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
}

void limpar_tela(void)
{
    if (terminal())
        fputs("\033[2J\033[H", stdout);
}

void esperar(int ms)
{
    if (ms <= 0 || !terminal())
        return;
#ifdef _WIN32
    Sleep((DWORD)ms);
#else
    struct timespec intervalo = { ms / 1000, (ms % 1000) * 1000000L };
    while (nanosleep(&intervalo, &intervalo) == -1 && errno == EINTR) {}
#endif
}

void limpar_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int ler_linha(char *texto, size_t tamanho)
{
    if (!fgets(texto, tamanho, stdin))
        return 0;
    size_t n = strcspn(texto, "\r\n");
    if (!texto[n] && !feof(stdin)) {
        int c = getchar();
        if (c != '\n' && c != EOF) {
            limpar_buffer();
            return -1;
        }
    }
    texto[n] = '\0';
    return 1;
}

int ler_inteiro(int *valor, int minimo, int maximo)
{
    char linha[80], *fim;
    int estado;
    while ((estado = ler_linha(linha, sizeof linha)) != 0) {
        if (estado > 0) {
            errno = 0;
            long n = strtol(linha, &fim, 10);
            if (fim != linha && !*fim && !errno && n >= minimo && n <= maximo) {
                *valor = (int)n;
                return 1;
            }
        }
        puts("Entrada inválida. Digite novamente:");
    }
    return 0;
}
