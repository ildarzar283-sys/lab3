import csv
import matplotlib.pyplot as plt

n, sel, hoare = [], [], []
with open("benchmark.csv", newline="") as f:
    for row in csv.DictReader(f, delimiter=";"):
        n.append(int(row["n"]))
        sel.append(float(row["selection_sec"]))
        hoare.append(float(row["hoare_sec"]))

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 5))

# обычные оси
ax1.plot(n, sel, "o-", label="Прямой выбор")
ax1.plot(n, hoare, "s-", label="Хоар")
ax1.set_xlabel("Количество элементов n")
ax1.set_ylabel("Среднее время за 10 прогонов, с")
ax1.set_title("Линейные оси")
ax1.grid(True)
ax1.legend()

# логарифмические оси
ax2.loglog(n, sel, "o-", label="Прямой выбор")
ax2.loglog(n, hoare, "s-", label="Хоар")
ax2.set_xlabel("Количество элементов n")
ax2.set_ylabel("Среднее время за 10 прогонов, с")
ax2.set_title("Логарифмические оси")
ax2.grid(True, which="both")
ax2.legend()

plt.tight_layout()
plt.savefig("graph.png", dpi=150)
