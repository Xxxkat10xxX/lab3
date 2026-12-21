typedef struct Elem {
    int val;
    struct Elem *link;
}Elem;

typedef struct Stack {
    Elem *Top;
}Stack;

// 1 - число добавлено, 0 - не хватило памяти
int stack_push(Stack *s, int val);
// снимает вершину в *val, стек не должен быть пуст
void stack_pop(Stack *s, int *val);
char *stack_print(Stack *s);
