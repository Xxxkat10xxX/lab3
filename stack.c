#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

int stack_push(Elem **Top, int val)
{
    Elem *p = (Elem *)malloc(sizeof(Elem));
    if (p == NULL)
        return 0;
    p->inf = val;
    p->link = *Top;
    *Top = p;
    return 1;
}

int stack_pop(Elem **Top)
{
    Elem *p = *Top;
    int val = p->inf;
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
    if (p != NULL)
        *Top = p->link;
    return p;
}

void stack_clear(Elem **Top)
{
    while (*Top != NULL)
        stack_pop(Top);
}

int insert_rec(Elem **Top, int pos, int val)
{
    Elem *p;
    int k;

    if (*Top == NULL) {
        if (pos == 1)
            stack_push(Top, val);
        return 0;
    }
    p = stack_pop_elem(Top);
    k = insert_rec(Top, pos, val) + 1;
    stack_push_elem(Top, p);
    if (pos == k + 1)
        stack_push(Top, val);
    return k;
}

int stack_insert(Elem **Top, int pos, int val)
{
    return pos <= insert_rec(Top, pos, val) + 1;
}

int delete_rec(Elem **Top, int pos)
{
    Elem *p;
    int k;

    if (*Top == NULL)
        return 0;
    p = stack_pop_elem(Top);
    k = delete_rec(Top, pos) + 1;
    if (k == pos)
        free(p);
    else
        stack_push_elem(Top, p);
    return k;
}

int stack_delete(Elem **Top, int pos)
{
    return pos <= delete_rec(Top, pos);
}

int edit_rec(Elem **Top, int pos, int val)
{
    Elem *p;
    int k;

    if (*Top == NULL)
        return 0;
    p = stack_pop_elem(Top);
    k = edit_rec(Top, pos, val) + 1;
    if (k == pos) {
        free(p);
        stack_push(Top, val);
    } else {
        stack_push_elem(Top, p);
    }
    return k;
}

int stack_edit(Elem **Top, int pos, int val)
{
    return pos <= edit_rec(Top, pos, val);
}

int print_rec(FILE *out, Elem **Top, int numbered)
{
    Elem *p;
    int k;

    if (*Top == NULL)
        return 0;
    p = stack_pop_elem(Top);
    k = print_rec(out, Top, numbered) + 1;
    if (numbered)
        fprintf(out, "%d) %d  ", k, p->inf);
    else
        fprintf(out, "%d ", p->inf);
    stack_push_elem(Top, p);
    return k;
}

void stack_print(FILE *out, Elem **Top, int numbered)
{
    print_rec(out, Top, numbered);
    fprintf(out, "\n");
}

int stack_copy(Elem **dst, Elem **src)
{
    Elem *tmp = NULL;
    Elem *p;
    int ok = 1;

    while (*src != NULL)
        stack_push_elem(&tmp, stack_pop_elem(src));
    while (tmp != NULL) {
        p = stack_pop_elem(&tmp);
        ok = ok && stack_push(dst, p->inf);
        stack_push_elem(src, p);
    }
    return ok;
}
