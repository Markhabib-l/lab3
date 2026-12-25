from pathlib import Path
import matplotlib.pyplot as plt
import numpy as np
from scipy.optimize import curve_fit

out = Path(__file__).resolve().parent

# Экспериментальные данные
n = np.array([1000, 2000, 5000, 10000, 20000, 30000, 50000])

selection = np.array([
    0.009, 0.042, 0.280, 1.779, 8.522, 19.703, 54.103
])

hoare = np.array([
    0.009, 0.041, 0.272, 2.105, 10.910, 25.124, 69.721
])

fast = np.array([
    0.001, 0.000, 0.001, 0.002, 0.005, 0.009, 0.018
])


# Квадратичная зависимость
def quadratic(n, a):
    return a * n**2


# Линейно-логарифмическая зависимость
def nlogn(n, a):
    return a * n * np.log2(n)


# Подбор коэффициентов через curve_fit
params_selection, _ = curve_fit(
    quadratic, n.astype(float), selection
)

params_hoare, _ = curve_fit(
    quadratic, n.astype(float), hoare
)

params_fast, _ = curve_fit(
    nlogn, n.astype(float), fast
)

a = params_selection[0]
b = params_hoare[0]
c = params_fast[0]

print("Коэффициент прямого выбора:", a)
print("Коэффициент Хоара с двумя очередями:", b)
print("Коэффициент Хоара с тремя очередями:", c)


# Создание 1000 точек для плавных графиков
n_smooth = np.linspace(1000, 50000, 1000)


# Общий график
fig, axes = plt.subplots(2, 2, figsize=(16, 10))

# Прямой выбор и Хоара с двумя очередями
axes[0, 0].plot(
    n, selection,
    color="blue",
    marker="o",
    label="Прямой выбор"
)

axes[0, 0].plot(
    n, hoare,
    color="red",
    marker="s",
    label="Хоара с двумя очередями"
)

axes[0, 0].set_title("Экспериментальные данные")
axes[0, 0].set_xlabel("Количество элементов")
axes[0, 0].set_ylabel("Время, сек")
axes[0, 0].grid(True)
axes[0, 0].legend()


# Аппроксимация квадратичных зависимостей
axes[0, 1].scatter(
    n, selection,
    color="blue",
    label="Прямой выбор"
)

axes[0, 1].scatter(
    n, hoare,
    color="red",
    marker="s",
    label="Хоара с двумя очередями"
)

axes[0, 1].plot(
    n_smooth,
    quadratic(n_smooth, a),
    color="blue",
    linestyle="--",
    label="Прямой выбор O(n²)"
)

axes[0, 1].plot(
    n_smooth,
    quadratic(n_smooth, b),
    color="red",
    linestyle="--",
    label="Хоара O(n²)"
)

axes[0, 1].set_title("Аппроксимация через curve_fit")
axes[0, 1].set_xlabel("Количество элементов")
axes[0, 1].set_ylabel("Время, сек")
axes[0, 1].grid(True)
axes[0, 1].legend()


# Хоара с тремя очередями
axes[1, 0].plot(
    n, fast * 1000,
    color="green",
    marker="o",
    label="Хоара с тремя очередями"
)

axes[1, 0].set_title("Экспериментальные данные")
axes[1, 0].set_xlabel("Количество элементов")
axes[1, 0].set_ylabel("Время, мс")
axes[1, 0].grid(True)
axes[1, 0].legend()


# Аппроксимация Хоара с тремя очередями
axes[1, 1].scatter(
    n, fast * 1000,
    color="green",
    label="Экспериментальные точки"
)

axes[1, 1].plot(
    n_smooth,
    nlogn(n_smooth, c) * 1000,
    color="green",
    linestyle="--",
    label="Хоара O(n log n)"
)

axes[1, 1].set_title("Аппроксимация через curve_fit")
axes[1, 1].set_xlabel("Количество элементов")
axes[1, 1].set_ylabel("Время, мс")
axes[1, 1].grid(True)
axes[1, 1].legend()

plt.tight_layout()
plt.savefig(out / "comparison.png", dpi=300)
plt.close()


# Отдельный график прямого выбора
plt.figure(figsize=(10, 6))

plt.plot(
    n, selection,
    color="blue",
    marker="o",
    label="Экспериментальные данные"
)

plt.plot(
    n_smooth,
    quadratic(n_smooth, a),
    color="red",
    linestyle="--",
    label="Аппроксимация O(n²)"
)

plt.title("Сортировка прямым выбором")
plt.xlabel("Количество элементов")
plt.ylabel("Время, сек")
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(out / "selection.png", dpi=300)
plt.close()


# Отдельный график Хоара с двумя очередями
plt.figure(figsize=(10, 6))

plt.plot(
    n, hoare,
    color="red",
    marker="o",
    label="Экспериментальные данные"
)

plt.plot(
    n_smooth,
    quadratic(n_smooth, b),
    color="blue",
    linestyle="--",
    label="Аппроксимация O(n²)"
)

plt.title("Сортировка Хоара с двумя очередями")
plt.xlabel("Количество элементов")
plt.ylabel("Время, сек")
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(out / "hoare.png", dpi=300)
plt.close()


# Отдельный график Хоара с тремя очередями
plt.figure(figsize=(10, 6))

plt.plot(
    n, fast * 1000,
    color="green",
    marker="o",
    label="Экспериментальные данные"
)

plt.plot(
    n_smooth,
    nlogn(n_smooth, c) * 1000,
    color="red",
    linestyle="--",
    label="Аппроксимация O(n log n)"
)

plt.title("Сортировка Хоара с тремя очередями")
plt.xlabel("Количество элементов")
plt.ylabel("Время, мс")
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(out / "hoare_fast.png", dpi=300)
plt.close()


# Теоретическое сравнение алгоритмов
# Условные коэффициенты для демонстрации пересечения
n_theory = np.linspace(2, 128, 1000)

selection_theory = n_theory**2 / 64
hoare_theory = n_theory * np.log2(n_theory) / 6

plt.figure(figsize=(12, 7))

plt.plot(
    n_theory,
    selection_theory,
    color="blue",
    linewidth=2,
    label="Прямой выбор O(n²)"
)

plt.plot(
    n_theory,
    hoare_theory,
    color="green",
    linewidth=2,
    label="Хоара O(n log n)"
)

plt.scatter(
    64, 64,
    color="red",
    s=70,
    zorder=5,
    label="Точка пересечения"
)

plt.axvline(
    x=64,
    color="gray",
    linestyle="--"
)

plt.fill_between(
    n_theory,
    selection_theory,
    hoare_theory,
    where=n_theory < 64,
    color="blue",
    alpha=0.15
)

plt.fill_between(
    n_theory,
    selection_theory,
    hoare_theory,
    where=n_theory >= 64,
    color="green",
    alpha=0.15
)

plt.title("Теоретическое сравнение алгоритмов")
plt.xlabel("Количество элементов")
plt.ylabel("Время, условные единицы")
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(out / "theory.png", dpi=300)
plt.close()

print("Все графики успешно построены!")