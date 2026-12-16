#define READ_OK       0 // ряд прочитан
#define READ_EMPTY    1 // пустая строка
#define READ_ERROR    2 // в строке есть не только целые числа
#define READ_OVERFLOW 3 // число вне диапазона int
#define READ_NOMEM    4 // не хватило памяти
#define READ_EOF      5 // конец ввода или ctrl+z

Elem *read_numbers(FILE *in, int *r);
char *read_error(int r);
int save_rows(char *filename, char *a, char *b);
void setup_console(void);
