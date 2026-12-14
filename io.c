#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <windows.h>
#include "stack.h"
#include "io.h"

#define NUM_LEN 32

int read_numbers(FILE *in, Elem **Top)
{
    char *s = (char *)malloc(NUM_LEN);
    char *end;
    char c;
    int len;
    int r = READ_OK;
    long v;

    if (s == NULL)
        return READ_NOMEM;
    if (fscanf(in, "%c", &c) != 1) {
        free(s);
        return READ_EOF;
    }
    while (r == READ_OK && c != '\n' && c != 0x1A) {
        if (c == ' ') {
            if (fscanf(in, "%c", &c) != 1)
                c = '\n';
            continue;
        }
        len = 0;
        while (c != ' ' && c != '\n' && c != 0x1A) {
            if (len < NUM_LEN - 1)
                *(s + len++) = c;
            if (fscanf(in, "%c", &c) != 1)
                c = '\n';
        }
        *(s + len) = '\0';
        errno = 0;
        v = strtol(s, &end, 10);
        if (*end != '\0')
            r = READ_ERROR;
        else if (errno == ERANGE)
            r = READ_OVERFLOW;
        else if (!stack_push(Top, v))
            r = READ_NOMEM;
    }
    free(s);
    if (c == 0x1A)
        r = READ_EOF;
    else if (r == READ_OK)
        return *Top == NULL ? READ_EMPTY : READ_OK;
    while (c != '\n' && c != 0x1A && fscanf(in, "%c", &c) == 1)
        ;
    stack_clear(Top);
    return r;
}

void save_stack(char *filename, Elem **Top, char *mode)
{
    FILE *f = fopen(filename, mode);

    if (f != NULL) {
        stack_print(f, Top);
        fprintf(f, "\n");
        fclose(f);
    }
}

void setup_console(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
}
