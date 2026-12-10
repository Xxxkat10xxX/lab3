#include <stdio.h>
#include "stack.h"
#include "sort.h"

void insertion_sort(Elem **Top)
{
    Elem *sorted = NULL;
    Elem *x;

    while (*Top != NULL) {
        x = stack_pop_elem(Top);
        while (sorted != NULL && sorted->inf > x->inf)
            stack_push_elem(Top, stack_pop_elem(&sorted));
        stack_push_elem(&sorted, x);
    }
    *Top = sorted;
}
