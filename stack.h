#include <stdio.h>

typedef struct Elem {
    int inf;
    struct Elem *link;
} Elem;

int stack_push(Elem **Top, int val);
int stack_pop(Elem **Top);
void stack_push_elem(Elem **Top, Elem *p);
Elem *stack_pop_elem(Elem **Top);
void stack_clear(Elem **Top);

int stack_insert(Elem **Top, int pos, int val);
int stack_delete(Elem **Top, int pos);
int stack_edit(Elem **Top, int pos, int val);
void stack_print(FILE *out, Elem **Top, int numbered);
int stack_copy(Elem **dst, Elem **src);
