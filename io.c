#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <windows.h>
#include "stack.h"
#include "io.h"

// буфер под текст одного числа, с запасом для слишком длинных
#define BUF_LEN 32

Elem *read_numbers(FILE *in, int *r)
{
    char *s = (char *)malloc(BUF_LEN * sizeof(char));
    char *end;
    char c;
    int len, x;
    long v;
    Elem *Top = NULL;
    Elem *p;

    *r = READ_OK;
    if (s == NULL) {
        *r = READ_NOMEM;
        return NULL;
    }
    // не прочитали ни одного символа-> конец ввода
    if (fscanf(in, "%c", &c) != 1) {
        free(s);
        *r = READ_EOF;
        return NULL;
    }
    while (*r == READ_OK && c != '\n' && c != 0x1A) {
        // пробелы и табуляции между числами пропускаем
        if (c == ' ' || c == '\t') {
            if (fscanf(in, "%c", &c) != 1)
                c = '\n';
            continue;
        }
        // собираем символы одного числа до пробела, табуляции или конца строки
        len = 0;
        while (c != ' ' && c != '\t' && c != '\n' && c != 0x1A) {
            if (len < BUF_LEN - 1)
                *(s + len++) = c;
            if (fscanf(in, "%c", &c) != 1)
                c = '\n';
        }
        *(s + len) = '\0';
        // о переполнении strtol сообщает через errno
        errno = 0;
        v = strtol(s, &end, 10);
        // strtol остановился раньше конца: в числе посторонние символы
        if (*end != '\0') {
            *r = READ_ERROR;
        } else if (errno == ERANGE || v < INT_MIN || v > INT_MAX) { // число не влезло в int
            *r = READ_OVERFLOW;
        } else {
            p = stack_push(Top, v);
            if (p == NULL)
                *r = READ_NOMEM;
            else
                Top = p;
        }
    }
    free(s);
    // ctrl+z посреди строки тоже считаем eof
    if (c == 0x1A) {
        *r = READ_EOF;
    } else if (*r == READ_OK) {
        if (Top == NULL)
            *r = READ_EMPTY;
        return Top;
    }
    // после ошибки дочитываем остаток строки
    while (c != '\n' && c != 0x1A && fscanf(in, "%c", &c) == 1)
        ;
    // при ошибке освобождаем то, что успели прочитать
    while (Top != NULL)
        Top = stack_pop(Top, &x);
    return NULL;
}

char *read_error(int r)
{
    if (r == READ_EMPTY)
        return "пустая строка";
    if (r == READ_ERROR)
        return "допускаются только целые числа через пробел";
    if (r == READ_OVERFLOW)
        return "число вне диапазона от -2147483648 до 2147483647";
    return "недостаточно памяти";
}

int save_rows(char *filename, char *a, char *b)
{
    FILE *f = fopen(filename, "w");

    if (f == NULL)
        return 0;
    fprintf(f, "%s\n%s\n", a, b);
    fclose(f);
    return 1;
}

void setup_console(void) {
    SetConsoleOutputCP(CP_UTF8);
}
