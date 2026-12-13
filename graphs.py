import matplotlib.pyplot as plt
n = [1000, 2000, 5000, 10000, 20000, 30000, 50000]
selection = [0.001, 0.007, 0.039, 0.158, 0.805, 2.005, 5.632]
hoare = [0.000, 0.001, 0.001, 0.001, 0.002, 0.003, 0.006]
plt.figure(figsize=(10, 6))
plt.plot(n, selection, marker='o', label='Прямой выбор')
plt.plot(n, hoare, marker='o', label='Метод Хоара')
plt.title('Сравнение времени сортировок')
plt.xlabel('Количество элементов')
plt.ylabel('Время, сек')
plt.legend()
plt.grid()
plt.savefig('comparison.png', dpi=300)
plt.figure(figsize=(10, 6))
plt.plot(n, hoare, marker='o', label='Метод Хоара')
plt.title('Время сортировки методом Хоара')
plt.xlabel('Количество элементов')
plt.ylabel('Время, сек')
plt.legend()
plt.grid()
plt.savefig('hoare.png', dpi=300)
plt.show()