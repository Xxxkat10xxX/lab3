#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stack.h"

// длина "-2147483648 ": самое длинное число int с пробелом
#define NUM_LEN 12

Elem *stack_push(Elem *Top, int val)
{
    Elem *p = (Elem *)malloc(sizeof(Elem));

    if (p != NULL) {
        p->val = val;
        p->link = Top;
    }
    return p;
}

Elem *stack_pop(Elem *Top, int *val)
{
    Elem *p = Top->link;

    *val = Top->val;
    free(Top);
    return p;
}

char *stack_print(Elem *Top)
{
    char *s;
    char *t;

    // конец рекурсии: пустая строка
    if (Top == NULL) {
        s = (char *)malloc(sizeof(char));
        if (s != NULL)
            *s = '\0';
        return s;
    }
    // сначала строка нижних элементов, чтобы ряд шёл в порядке ввода
    s = stack_print(Top->link);
    if (s == NULL)
        return NULL;
    // место под ещё одно число
    t = (char *)realloc(s, (strlen(s) + NUM_LEN + 1) * sizeof(char));
    if (t == NULL) {
        free(s);
        return NULL;
    }
    sprintf(t + strlen(t), "%d ", Top->val);
    return t;
}
