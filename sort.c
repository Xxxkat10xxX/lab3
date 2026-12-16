#include <stdlib.h>
#include "stack.h"
#include "sort.h"

Elem *insertion_sort(Elem *Top)
{
    // отсортированная часть, максимум сверху
    Elem *sorted = NULL;
    int x, y;

    while (Top != NULL) {
        Top = stack_pop(Top, &x);
        while (sorted != NULL) {
            sorted = stack_pop(sorted, &y);
            // место для x найдено, y возвращаем обратно
            if (y <= x) {
                sorted = stack_push(sorted, y);
                break;
            }
            // y больше x, временно убираем его обратно в Top
            Top = stack_push(Top, y);
        }
        sorted = stack_push(sorted, x);
    }
    return sorted;
}

Elem *merge_sort(Elem *Top)
    {
    Elem *a = NULL;
    Elem *b = NULL;
    Elem *m = NULL;
    int x, y;

    // 0 или 1 элемент уже отсортированы
    if (Top == NULL || Top->link == NULL)
        return Top;
    // делим через один: в a, потом в b
    while (Top != NULL) {
        Top = stack_pop(Top, &x);
        a = stack_push(a, x);
        if (Top != NULL) {
            Top = stack_pop(Top, &x);
            b = stack_push(b, x);
        }
    }
    a = merge_sort(a);
    b = merge_sort(b);
    // сначала снимаем обе вершины, потом сравниваем
    while (a != NULL && b != NULL) {
        a = stack_pop(a, &x);
        b = stack_pop(b, &y);
        // больший в m, меньший обратно на свой стек
        if (x >= y) {
            m = stack_push(m, x);
            b = stack_push(b, y);
        } else {
            m = stack_push(m, y);
            a = stack_push(a, x);
        }
    }
    while (a != NULL) {
        a = stack_pop(a, &x);
        m = stack_push(m, x);
    }
    while (b != NULL) {
        b = stack_pop(b, &x);
        m = stack_push(m, x);
    }
    // в m минимум сверху, перекладываем, чтобы сверху был максимум
    while (m != NULL) {
        m = stack_pop(m, &x);
        Top = stack_push(Top, x);
    }
    return Top;
}
