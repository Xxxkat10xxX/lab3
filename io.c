#include <stdio.h>
#include <limits.h>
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
        // файл кончился: последняя строка может быть без перевода строки
        if (fscanf(in, "%c", &c) != 1)
            c = '\n';
        if (c == ' ' || c == '\t' || c == '\n') {
            // разделитель: число кончилось, кладём его в стек
            if (r == READ_OK && len > 0) {
                if (sign == -1 && len == 1)
                    r = READ_ERROR;    // один минус без цифр
                else if (sign * v < INT_MIN || sign * v > INT_MAX)
                    r = READ_ERROR;    // число вне диапазона int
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
    // ошибок нет, но и чисел нет: пустая строка
    if (r == READ_OK && st->Top == NULL)
        r = READ_ERROR;
    if (r != READ_OK)
        while (st->Top != NULL)
            stack_pop(st, &x);
    return r;
}

void setup_console(void) {
    SetConsoleOutputCP(CP_UTF8);
}
