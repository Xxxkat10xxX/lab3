#define READ_OK       0 // ряд прочитан
#define READ_EMPTY    1 // пустая строка
#define READ_ERROR    2 // в строке есть не только целые числа
#define READ_OVERFLOW 3 // число вне диапазона int
#define READ_NOMEM    4 // не хватило памяти
#define READ_END      5 // во входном файле строк больше нет
#define READ_INVALID  6 // недопустимый ввод в консоли

// читает строку чисел в стек st, возвращает код READ_*
int read_numbers(FILE *in, Stack *st);
// текст ошибки по коду READ_*
char *read_error(int r);
// записывает исходный и отсортированный ряды в файл, 1 - записано, 0 - файл не открылся
int save_rows(char *filename, char *a, char *b);
void setup_console(void);
