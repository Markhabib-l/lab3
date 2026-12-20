import matplotlib.pyplot as plt

# Количество элементов
n = [1000, 2000, 5000, 10000, 20000, 30000, 50000]

# Время сортировки прямым выбором
selection = [0.010, 0.038, 0.249, 1.340, 7.604, 17.697, 51.357]

# Время сортировки Хоара
hoare = [0.010, 0.039, 0.265, 1.621, 9.262, 22.651, 65.866]


# Первый график — сравнение сортировок
plt.figure(figsize=(12, 7))

plt.plot(n, selection, marker='o', color='blue',
         linewidth=2, label='Прямой выбор')

plt.plot(n, hoare, marker='s', color='red',
         linewidth=2, linestyle='--', label='Сортировка Хоара')

plt.title('Сравнение времени работы алгоритмов сортировки')
plt.xlabel('Количество элементов')
plt.ylabel('Время выполнения (секунды)')

plt.xscale('log')
plt.yscale('log')

plt.xticks(n, n)
plt.grid(True, linestyle='--', alpha=0.5)
plt.legend()

for i in range(len(n)):
    plt.annotate(str(selection[i]), (n[i], selection[i]),
                 textcoords='offset points',
                 xytext=(0, -18), ha='center', color='blue')

    plt.annotate(str(hoare[i]), (n[i], hoare[i]),
                 textcoords='offset points',
                 xytext=(0, 12), ha='center', color='red')

plt.tight_layout()
plt.savefig('comparison.png', dpi=300)
plt.show()


# Второй график — прямой выбор
plt.figure(figsize=(12, 7))

plt.plot(n, selection, marker='o', color='blue', linewidth=2)

plt.title('Сортировка прямым выбором')
plt.xlabel('Количество элементов')
plt.ylabel('Время выполнения (секунды)')

plt.xticks(n, n, rotation=45)
plt.grid(True, linestyle='--', alpha=0.5)

for i in range(len(n)):
    plt.annotate(str(selection[i]), (n[i], selection[i]),
                 textcoords='offset points',
                 xytext=(0, 12 + 15 * (i == 1)), ha='center')

plt.tight_layout()
plt.savefig('selection.png', dpi=300)
plt.show()


# Третий график — сортировка Хоара
plt.figure(figsize=(12, 7))

plt.plot(n, hoare, marker='s', color='red', linewidth=2)

plt.title('Быстрая сортировка Хоара')
plt.xlabel('Количество элементов')
plt.ylabel('Время выполнения (секунды)')

plt.xticks(n, n, rotation=45)
plt.grid(True, linestyle='--', alpha=0.5)

for i in range(len(n)):
    plt.annotate(str(hoare[i]), (n[i], hoare[i]),
                 textcoords='offset points',
                 xytext=(0, 12 + 15 * (i == 1)), ha='center')

plt.tight_layout()
plt.savefig('hoare.png', dpi=300)
plt.show()