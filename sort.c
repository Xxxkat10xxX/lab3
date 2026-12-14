#include "stack.h"
#include "sort.h"

void insertion_sort(Elem **Top)
{
    Elem *sorted = NULL;
    Elem *x;

    while (*Top != NULL) {
        x = stack_pop_elem(Top);
        while (sorted != NULL && sorted->val > x->val)
            stack_push_elem(Top, stack_pop_elem(&sorted));
        stack_push_elem(&sorted, x);
    }
    *Top = sorted;
}

void merge_sort(Elem **Top, int max_on_top)
{
    Elem *a = NULL;
    Elem *b = NULL;
    int to_a = 1;

    if (*Top == NULL || (*Top)->link == NULL)
        return;
    while (*Top != NULL) {
        stack_push_elem(to_a ? &a : &b, stack_pop_elem(Top));
        to_a = !to_a;
    }
    merge_sort(&a, !max_on_top);
    merge_sort(&b, !max_on_top);
    while (a != NULL && b != NULL) {
        if (max_on_top ? a->val <= b->val : a->val >= b->val)
            stack_push_elem(Top, stack_pop_elem(&a));
        else
            stack_push_elem(Top, stack_pop_elem(&b));
    }
    while (a != NULL)
        stack_push_elem(Top, stack_pop_elem(&a));
    while (b != NULL)
        stack_push_elem(Top, stack_pop_elem(&b));
}
