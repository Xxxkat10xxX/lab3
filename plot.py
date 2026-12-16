import csv
import matplotlib.pyplot as plt

titles = ["Случайный ряд", "Ряд по возрастанию", "Ряд по убыванию"]
data = [([], [], []) for _ in titles]
with open("results.csv") as f:
    for row in csv.DictReader(f):
        n, ins, merge = data[int(row["kind"])]
        n.append(int(row["n"]))
        ins.append(float(row["insertion_ms"]))
        merge.append(float(row["merge_ms"]))

fig, axes = plt.subplots(1, 3, figsize=(16, 5), sharey=True)

for ax, title, (n, ins, merge) in zip(axes, titles, data):
    ax.plot(n, ins, "o-", label="Прямое включение")
    ax.plot(n, merge, "s-", label="Слияние")
    ax.set_title(title)
    ax.set_xlabel("Количество элементов n")
    ax.grid(True)
    ax.legend()

axes[0].set_ylabel("Время одной сортировки, мс")
fig.tight_layout()
fig.savefig("graph.png")
print("График сохранён в graph.png")
