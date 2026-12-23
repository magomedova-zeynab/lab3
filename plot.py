import csv
import matplotlib.pyplot as plt
import math

sizes = []
insertion_times = []
merge_times = []

with open("results.csv", "r") as file:
    reader = csv.DictReader(file)

    for row in reader:
        sizes.append(int(row["size"]))
        insertion_times.append(float(row["insertion_sort"]))
        merge_times.append(float(row["merge_sort"]))

log_sizes = [math.log10(x) for x in sizes]
log_insertion = [math.log10(x) for x in insertion_times]
log_merge = [math.log10(x) for x in merge_times]

plt.plot(log_sizes, log_insertion, marker="o",
         label="Сортировка вставками")
plt.plot(log_sizes, log_merge, marker="o",
         label="Сортировка слиянием")

plt.xlabel("log10(Количество элементов)")
plt.ylabel("log10(Время выполнения)")
plt.title("Сравнение времени работы сортировок")

plt.legend()
plt.grid(True)

plt.savefig("comparison.png")
plt.show()
k_insertion = (
    (log_insertion[-1] - log_insertion[0]) /
    (log_sizes[-1] - log_sizes[0])
)
k_merge = (
    (log_merge[-1] - log_merge[0]) /
    (log_sizes[-1] - log_sizes[0])
)

# print("Угловой коэффициент сортировки вставками:", k_insertion)
# print("Угловой коэффициент сортировки слиянием:", k_merge)