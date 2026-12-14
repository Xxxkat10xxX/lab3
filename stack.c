#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

int stack_push(Elem **Top, int val)
{
    Elem *p = (Elem *)malloc(sizeof(Elem));
    if (p == NULL)
        return 0;
    p->val = val;
    p->link = *Top;
    *Top = p;
    return 1;
}

int stack_pop(Elem **Top)
{
    Elem *p = *Top;
    int val = p->val;
    *Top = p->link;
    free(p);
    return val;
}

void stack_push_elem(Elem **Top, Elem *p)
{
    p->link = *Top;
    *Top = p;
}

Elem *stack_pop_elem(Elem **Top)
{
    Elem *p = *Top;
    *Top = p->link;
    return p;
}

void stack_clear(Elem **Top)
{
    while (*Top != NULL)
        stack_pop(Top);
}

void stack_print(FILE *out, Elem **Top)
{
    Elem *p;

    if (*Top == NULL)
        return;
    p = stack_pop_elem(Top);
    stack_print(out, Top);
    fprintf(out, "%d ", p->val);
    stack_push_elem(Top, p);
}
