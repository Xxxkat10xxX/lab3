#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stack.h"

int stack_push(Stack *s, int val)
{
    Elem *p = (void *)malloc(sizeof(Elem));

    if (p == NULL)
        return 0;
    p->val = val;
    // новый элемент ссылается на старую вершину
    p->link = s->Top;
    s->Top = p;
    return 1;
}

void stack_pop(Stack *s, int *val)
{
    Elem *p;

    *val = s->Top->val;
    p = s->Top;
    // вершина на следующий элемент
    s->Top = p->link;
    free(p);
}

// строка из элементов от вершины до дна, нижние идут первыми
char *stack_print(Stack *s)
{
    // остаток стека под вершиной, тот же список, только без верхнего элемента
    Stack rest;
    char *str;
    char *t;
    int len, v;

    if (s->Top == NULL) {
        str = (void *)malloc(sizeof(char));
        if (str != NULL)
            *str = '\0';
        return str;
    }
    // сначала строка нижних элементов, чтобы ряд шёл в порядке ввода
    rest.Top = s->Top->link;
    str = stack_print(&rest);
    if (str == NULL)
        return NULL;
    // считаем цифры: делим на 10, пока не останется 0, у нуля одна цифра
    len = 1;
    v = s->Top->val / 10;
    while (v != 0) {
        len++;
        v = v / 10;
    }
    t = (void *)realloc(str, (strlen(str) + len + 3) * sizeof(char));
    if (t == NULL) {
        free(str);
        return NULL;
    }
    sprintf(t + strlen(t), "%d ", s->Top->val); 
    return t;
}

int cmp(Stack *s1, Stack *s2) {
    while
}