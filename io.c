#include <stdio.h>
#include <limits.h>
#include <windows.h>
#include <io.h>
#include "stack.h"
#include "io.h"

int skip_line(FILE *in, Elem **Top, int r)
{
    char c = 0;

    while (c != '\n' && fscanf(in, "%c", &c) == 1)
        ;
    stack_clear(Top);
    return r;
}

int read_numbers(FILE *in, Elem **Top)
{
    long long v;
    char c;

    if (fscanf(in, "%c", &c) != 1)
        return READ_EOF;
    while (c != '\n') {
        if (c == 0x1A) {
            stack_clear(Top);
            return READ_EOF;
        }
        if (c == ' ') {
            if (fscanf(in, "%c", &c) != 1)
                break;
            continue;
        }
        ungetc(c, in);
        if (fscanf(in, "%lld", &v) != 1)
            return skip_line(in, Top, READ_ERROR);
        if (v > INT_MAX || v < INT_MIN)
            return skip_line(in, Top, READ_OVERFLOW);
        if (!stack_push(Top, (int)v))
            return skip_line(in, Top, READ_NOMEM);
        if (fscanf(in, "%c", &c) != 1)
            break;
        if (c != ' ' && c != '\n' && c != 0x1A)
            return skip_line(in, Top, READ_ERROR);
    }
    return *Top == NULL ? READ_EMPTY : READ_OK;
}

void save_stack(char *filename, Elem **Top, char *mode)
{
    FILE *f = fopen(filename, mode);

    if (f != NULL) {
        stack_print(f, Top, 0);
        fclose(f);
    }
}

int load_rows(char *filename, Elem **orig, Elem **sorted)
{
    FILE *f = fopen(filename, "r");
    int ok;

    if (f == NULL)
        return 0;
    ok = read_numbers(f, orig) == READ_OK && read_numbers(f, sorted) == READ_OK;
    fclose(f);
    return ok ? 1 : -1;
}

void setup_console(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
}

int stdin_is_console(void)
{
    return _isatty(_fileno(stdin));
}
