#include <stdio.h>

#define READ_OK       0
#define READ_EMPTY    1
#define READ_ERROR    2
#define READ_OVERFLOW 3
#define READ_NOMEM    4
#define READ_EOF      5

int read_numbers(FILE *in, Elem **Top);
void save_stack(char *filename, Elem **Top, char *mode);
int load_rows(char *filename, Elem **orig, Elem **sorted);
void setup_console(void);
int stdin_is_console(void);
