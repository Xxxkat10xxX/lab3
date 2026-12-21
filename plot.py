import csv
import matplotlib.pyplot as plt
from matplotlib.ticker import ScalarFormatter

INS_COLOR = "#257de0"
MERGE_COLOR = "#f47230"
TEXT = "#191919"
GRID = "#e3e3e3"
ZOOM_N = 64  # до какого n показывать увеличенный фрагмент на обычной шкале

n, ins, merge = [], [], []
with open("results.csv") as f:
    for row in csv.DictReader(f):
        n.append(int(row["n"]))
        ins.append(float(row["insertion_ms"]))
        merge.append(float(row["merge_ms"]))


def style(ax):
    # отступ 6% от краёв, чтобы линии не прилипали к осям
    ax.margins(0.06)
    ax.grid(True, color=GRID, lw=0.8)
    ax.set_axisbelow(True)
    for side in ("top", "right"):
        ax.spines[side].set_visible(False)


def draw(ax, xs, a, b, ms):
    ax.plot(xs, a, "o-", color=INS_COLOR, lw=2, ms=ms, label="Прямое включение")
    ax.plot(xs, b, "s-", color=MERGE_COLOR, lw=2, ms=ms, label="Слияние")


fig, (zoom, log) = plt.subplots(1, 2, figsize=(14, 6.2))

k = [i for i in range(len(n)) if n[i] <= ZOOM_N]
draw(zoom, [n[i] for i in k], [ins[i] for i in k], [merge[i] for i in k], 6)
zoom.set_title("Обычная шкала: n до %d" % ZOOM_N, color=TEXT)
zoom.set_xlabel("Количество элементов n", color=TEXT)
zoom.set_ylabel("Время одной сортировки, мс", color=TEXT)
style(zoom)
zoom.legend(loc="upper left")

draw(log, n, ins, merge, 5)
log.set_xscale("log")
log.set_yscale("log")
log.xaxis.set_major_formatter(ScalarFormatter())
log.set_title("Логарифмическая шкала", color=TEXT)
log.set_xlabel("Количество элементов n (лог. шкала)", color=TEXT)
log.set_ylabel("Время одной сортировки, мс (лог. шкала)", color=TEXT)
style(log)
log.grid(True, which="minor", color=GRID, lw=0.4)
log.legend(loc="lower right")

fig.suptitle("Случайный ряд: прямое включение и слияние", color=TEXT, fontsize=13)
fig.tight_layout()
fig.savefig("graph.png", dpi=110)
print("График сохранён в graph.png")
