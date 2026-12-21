#include <stdlib.h>
#include "stack.h"
#include "sort.h"

void insertion_sort(Stack *s)
{
    // отсортированная часть, максимум сверху
    Stack sorted;
    int x, y;

    sorted.Top = NULL;
    while (s->Top != NULL) {
        stack_pop(s, &x);
        while (sorted.Top != NULL) {
            stack_pop(&sorted, &y);
            // место для x найдено, y возвращаем обратно
            if (y <= x) {
                stack_push(&sorted, y);
                break;
            }
            // y больше x, временно убираем его обратно в s
            stack_push(s, y);
        }
        stack_push(&sorted, x);
    }
    // s пуст, его вершиной становится отсортированная часть
    s->Top = sorted.Top;
}

void merge_sort(Stack *s)
    {
    Stack a, b, m;
    int x, y;

    if (s->Top == NULL || s->Top->link == NULL)
        return;
    a.Top = NULL;
    b.Top = NULL;
    m.Top = NULL;
    // делим через один: в a, потом в b
    while (s->Top != NULL) {
        stack_pop(s, &x);
        stack_push(&a, x);
        if (s->Top != NULL) {
            stack_pop(s, &x);
            stack_push(&b, x);
        }
    }
    merge_sort(&a);
    merge_sort(&b);
    // сначала снимаем обе вершины, потом сравниваем
    while (a.Top != NULL && b.Top != NULL) {
        stack_pop(&a, &x);
        stack_pop(&b, &y);
        if (x >= y) {
            stack_push(&m, x);
            stack_push(&b, y);
        } else {
            stack_push(&m, y);
            stack_push(&a, x);
        }
    }
    while (a.Top != NULL) {
        stack_pop(&a, &x);
        stack_push(&m, x);
    }
    while (b.Top != NULL) {
        stack_pop(&b, &x);
        stack_push(&m, x);
    }
    // в m минимум сверху, перекладываем в s, чтобы сверху был максимум
    while (m.Top != NULL) {
        stack_pop(&m, &x);
        stack_push(s, x);
    }
}
