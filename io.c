#include <stdio.h>
#include <limits.h>
#include <io.h>
#include <windows.h>
#include "stack.h"
#include "io.h"

    int read_numbers(FILE *in, Stack *st)
{
    char c;
    // модуль текущего числа, long long, чтобы поймать выход за int
    long long v = 0;
    // знак текущего числа и сколько в нём уже символов
    int sign = 1;
    int len = 0;
    int r = READ_OK;
    int x;

    st->Top = NULL;
    while (1) {
        // символы кончились или пришёл 0x1A: так консоль передаёт ctrl+z посреди
        // строки, перевода строки после него нет, поэтому строка тоже кончилась
        if (fscanf(in, "%c", &c) != 1 || c == 0x1A) {
            if (_isatty(_fileno(in)))
                r = READ_INVALID; // в консоли строка оборвалась на ctrl+z
            else if (r == READ_OK && len == 0 && st->Top == NULL)
                r = READ_END;     // во входном файле строк больше нет
            c = '\n';
        }
        if (c == ' ' || c == '\t' || c == '\n') {
            // разделитель: число кончилось, кладём его в стек
            if (r == READ_OK && len > 0) {
                if (sign == -1 && len == 1)
                    r = READ_ERROR;    // один минус без цифр
                else if (sign * v < INT_MIN || sign * v > INT_MAX)
                    r = READ_OVERFLOW;
                else if (!stack_push(st, (int)(sign * v)))
                    r = READ_NOMEM;
            }
            v = 0;
            sign = 1;
            len = 0;
            if (c == '\n')
                break;
        } else if (r == READ_OK) {
            // допустимы только цифры и минус в начале числа, остальное - ошибка
            if (c == '-' && len == 0)
                sign = -1;
            else if (c >= '0' && c <= '9' && v <= INT_MAX)
                v = v * 10 + (c - '0');
            else if (c >= '0' && c <= '9')
                v = (long long)INT_MAX + 2; // уже больше любого int, дальше не растим
            else
                r = READ_ERROR;
            len++;
        }
    }
    if (r == READ_OK && st->Top == NULL)
        r = READ_EMPTY;
    if (r != READ_OK)
        while (st->Top != NULL)
            stack_pop(st, &x);
    return r;
}

char *read_error(int r)
{
    if (r == READ_EMPTY)
        return "пустая строка";
    if (r == READ_ERROR)
        return "допускаются только целые числа через пробел";
    if (r == READ_INVALID)
        return "недопустимый ввод";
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
