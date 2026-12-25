import csv
import math
import numpy as np
import matplotlib.pyplot as plt

LOG = False   # True - логарифмическая шкала, False - обычная (для graph_fit и graph_theory)
ZOOM_N = 64  # в обычной шкале показываем n только до этого значения
K = 1.0      # окрестность: оставляем замеры не дальше K отклонений от среднего
INS_COLOR = "#257de0"
MERGE_COLOR = "#f47230"

# все повторы из results.csv: для каждого n список времён
ins, merge = {}, {}
with open("results.csv") as f:
    for row in csv.DictReader(f):
        n = int(row["n"])
        ins.setdefault(n, []).append(float(row["insertion_ms"]))
        merge.setdefault(n, []).append(float(row["merge_ms"]))


def mean(v):
    return sum(v) / len(v)


def dev(v):
    m = mean(v)
    return math.sqrt(sum((x - m) ** 2 for x in v) / len(v))


def clean(v):
    # среднее, потом выкидываем выбросы вне окрестности и считаем среднее заново
    m, d = mean(v), dev(v)
    good = [x for x in v if abs(x - m) <= K * d]
    if not good:  # из-за округления могли выкинуть всё
        good = v
    return mean(good), dev(good)


def points(data, log):
    # n, среднее и допуск для каждой точки; в обычной шкале только n до ZOOM_N
    ns = sorted(data)
    if not log:
        ns = [n for n in ns if n <= ZOOM_N]
    ms, ds = [], []
    for n in ns:
        m, d = clean(data[n])
        ms.append(m)
        ds.append(d)
    return ns, ms, ds


def fit(ns, ts, f):
    # теория t = c * f(n), c - среднее отношение t / f(n) по всем точкам
    c = mean([t / f(n) for n, t in zip(ns, ts)])
    return [c * f(n) for n in ns]


def fact(ns, ts, f, xs):
    # фактическая кривая t = a * f(n) + b * n + c: теория плюс затраты на каждый
    # элемент и постоянная часть на вызов; a, b, c подбираются методом наименьших
    # квадратов по относительной ошибке, чтобы малые n тоже легли на кривую
    A = np.array([[f(n) / t, n / t, 1 / t] for n, t in zip(ns, ts)])
    a, b, c = np.linalg.lstsq(A, np.ones(len(ns)), rcond=None)[0]
    return [a * f(x) + b * x + c for x in xs]


def axes(ax, log, title):
    if log:
        ax.set_xscale("log")
        ax.set_yscale("log")
    ax.set_xlabel("Количество элементов n")
    ax.set_ylabel("Время одной сортировки, мс")
    ax.set_title(title)
    ax.grid(True, color="#e3e3e3")
    ax.legend()


def sort_n2(n):
    return n * n


def sort_nlogn(n):
    return n * math.log2(n)


# графики 1 и 2: точки с допусками и теория, в первом ещё фактическая кривая
def theory_graph(best, filename):
    fig, ax = plt.subplots()
    for data, f, color, name, theory in (
            (ins, sort_n2, INS_COLOR, "Прямое включение", "теория: c·n²"),
            (merge, sort_nlogn, MERGE_COLOR, "Слияние", "теория: c·n·log n")):
        ns, ms, ds = points(data, LOG)
        ax.errorbar(ns, ms, yerr=ds, fmt="o", color=color, ms=4, capsize=3, label=name)
        ax.plot(ns, fit(ns, ms, f), "--", color=color, label=theory)
        if best:
            xs = range(ns[0], ns[-1] + 1)
            ax.plot(xs, fact(ns, ms, f, xs), "-", color=color, lw=1, label=name + ": факт")
    axes(ax, LOG, "Случайный ряд: прямое включение и слияние")
    fig.tight_layout()
    fig.savefig(filename, dpi=110)
    print("График сохранён в " + filename)


# график 3: как до нововведений, обычная шкала и точки соединены, но с допусками
def old_graph(filename):
    fig, ax = plt.subplots()
    for data, color, mark, name in ((ins, INS_COLOR, "o-", "Прямое включение"),
                                    (merge, MERGE_COLOR, "s-", "Слияние")):
        ns, ms, ds = points(data, False)
        ax.errorbar(ns, ms, yerr=ds, fmt=mark, color=color, lw=2, ms=5, capsize=3, label=name)
    axes(ax, False, "Случайный ряд: n до %d" % ZOOM_N)
    fig.tight_layout()
    fig.savefig(filename, dpi=110)
    print("График сохранён в " + filename)


theory_graph(True, "graph_fit.png")
theory_graph(False, "graph_theory.png")
old_graph("graph_old.png")
