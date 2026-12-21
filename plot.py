import csv
import matplotlib.pyplot as plt

sizes = []
insertion_times = []
merge_times = []

with open("results.csv", "r") as file:
    reader = csv.DictReader(file)

    for row in reader:
        sizes.append(int(row["size"]))
        insertion_times.append(float(row["insertion_sort"]))
        merge_times.append(float(row["merge_sort"]))

plt.plot(sizes, insertion_times, marker="o", label="Сортировка вставками")
plt.plot(sizes, merge_times, marker="o", label="Сортировка слиянием")

plt.xlabel("Количество элементов")
plt.ylabel("Время выполнения (сек.)")
plt.title("Сравнение времени работы сортировок")
plt.yscale("log")
plt.legend()
plt.grid(True)

plt.savefig("comparison.png")
plt.show()