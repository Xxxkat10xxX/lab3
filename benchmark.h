#define BENCHMARK_COUNT 50   // сколько размеров тестов, это точки на графике
#define BENCHMARK_MIN   4    // первый размер, дальше каждый больше на шестую часть: 4, 5, 6, 8, ... 14261
#define BENCHMARK_WORK  10000 // примерно столько чисел набирается в файле из строк по n: при малых n строк много и время усредняется, при n больше 5000 строка одна
#define BENCHMARK_REPEAT 5   // сколько раз повторять замер каждого размера, по повторам считается допуск точки
#define BENCHMARK_OK    0    // замер прошёл
#define BENCHMARK_NOMEM 1    // не хватило памяти
#define BENCHMARK_FILE  2    // тестовый файл не создался или испорчен
#define BENCHMARK_CSV   3    // не удалось записать results.csv

int benchmark_size(int i);
// в t_ins и t_merge по BENCHMARK_COUNT средних времён в мс, по одному на каждый размер
// все повторы пишутся в results.csv
int benchmark_run(double *t_ins, double *t_merge);
