#define READ_OK    0 // ряд прочитан
#define READ_ERROR 1 // строка не ряд целых чисел: пустая, с лишними символами или с числом вне int
#define READ_NOMEM 2 // не хватило памяти

// читает строку чисел из файла в стек st, возвращает код READ_*
int read_numbers(FILE *in, Stack *st);
void setup_console(void);
