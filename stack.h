struct Elem {
    int val;
    struct Elem *link;
};

typedef struct Elem Elem;

Elem *stack_push(Elem *Top, int val);
Elem *stack_pop(Elem *Top, int *val);
char *stack_print(Elem *Top);
