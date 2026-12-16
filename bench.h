#define BENCH_COUNT 6    // сколько размеров тестов, это точки на графике
#define BENCH_STEP  1000 // шаг размера: 1000, 2000, ... 6000
#define BENCH_KINDS 3    // виды рядов: 0 - случайный, 1 - по возрастанию, 2 - по убыванию
#define BENCH_OK    0    // замер прошёл
#define BENCH_NOMEM 1    // не хватило памяти
#define BENCH_FILE  2    // тестовый файл не создался или испорчен
#define BENCH_CSV   3    // не удалось записать results.csv

// в t_ins и t_merge по BENCH_KINDS * BENCH_COUNT значений: сначала все размеры для вида 0, потом 1 и 2
int bench_run(double *t_ins, double *t_merge);
