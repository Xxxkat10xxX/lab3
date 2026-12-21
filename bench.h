#define BENCH_COUNT 50   // сколько размеров тестов, это точки на графике
#define BENCH_MIN   4    // первый размер, дальше каждый больше на шестую часть: 4, 5, 6, 8, ... 14261
#define BENCH_WORK  10000 // примерно столько чисел набирается в файле из строк по n: при малых n строк много и время усредняется, при n больше 5000 строка одна
#define BENCH_REPEAT   5   // сколько раз повторять замер на малых n, берётся наименьшее время
#define BENCH_REPEAT_N 200 // до какого n повторять: дальше одна сортировка долгая и шум таймера не важен
#define BENCH_OK    0    // замер прошёл
#define BENCH_NOMEM 1    // не хватило памяти
#define BENCH_FILE  2    // тестовый файл не создался или испорчен
#define BENCH_CSV   3    // не удалось записать results.csv

int bench_size(int i);
// в t_ins и t_merge по BENCH_COUNT значений времени в мс, по одному на каждый размер
int bench_run(double *t_ins, double *t_merge);
