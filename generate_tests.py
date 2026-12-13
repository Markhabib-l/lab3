import random
sizes = [1000, 2000, 5000, 10000, 20000, 30000, 50000]
random.seed(42)
for n in sizes:
    numbers = [random.randint(-100000, 100000) for i in range(n)]
    with open(f"test{n}.txt", "w") as file:
        file.write(" ".join(map(str, numbers)) + "\n")