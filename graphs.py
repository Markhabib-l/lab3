from pathlib import Path
import matplotlib.pyplot as plt

out = Path(__file__).resolve().parent
n = [1000, 2000, 5000, 10000, 20000, 30000, 50000]
selection = [0.009, 0.042, 0.280, 1.779, 8.522, 19.703, 54.103]
hoare = [0.009, 0.041, 0.272, 2.105, 10.910, 25.124, 69.721]
fast = [0.001, 0.000, 0.001, 0.002, 0.005, 0.009, 0.018]
x = [v / 1000 for v in n]
ms = [v * 1000 for v in fast]

plt.rcParams.update({
    'font.size': 11,
    'text.color': '#193451',
    'axes.spines.top': False,
    'axes.spines.right': False,
    'axes.edgecolor': '#a1afbf',
    'axes.axisbelow': True
})

def draw(ax, series, title, unit):
    for values, name, color, marker in series:
        ax.plot(x, values, marker=marker, color=color,
                label=name, lw=2.4)
        ax.annotate(f'{values[-1]:g}', (x[-1], values[-1]),
                    xytext=(8, -4),
                    textcoords='offset points',
                    color=color, weight='bold')

    ax.set_title(title, loc='left', weight='bold', pad=12)
    ax.set_ylabel('Время, ' + unit)
    ax.set_xlim(0, 56)
    ax.set_ylim(-0.025 * ax.get_ylim()[1],
                ax.get_ylim()[1] * 1.06)
    ax.set_xticks([0, 5, 10, 20, 30, 40, 50])
    ax.grid(axis='y', color='#dbe4ed')

    if len(series) > 1:
        ax.legend(loc='upper left', frameon=False)

    if unit == 'мс':
        ax.annotate('2 000 элементов · 0 мс по таймеру',
                    (2, 0), xytext=(6, 8),
                    arrowprops=dict(arrowstyle='->',
                                    color='#73869b'),
                    fontsize=10)

a = (selection, 'Прямой выбор', '#255aba', 'o')
b = (hoare, 'Хоар с двумя очередями', '#c24b20', 's')
c = (ms, 'Хоар с тремя очередями', '#008473', 'D')

fig, axes = plt.subplots(2, 1, figsize=(10, 8),
                         layout='constrained')

draw(axes[0], [a, b],
     'Прямой выбор и Хоар с двумя очередями', 'с')

draw(axes[1], [c],
     'Хоар с тремя очередями при разбиении', 'мс')

axes[1].set_xlabel('Число элементов, тыс.')
fig.savefig(out / 'comparison.png', dpi=180)

for series, filename, unit in [
    (a, 'selection', 'с'),
    (b, 'hoare', 'с'),
    (c, 'hoare_fast', 'мс')
]:
    fig, ax = plt.subplots(figsize=(10, 5), layout='constrained')
    draw(ax, [series], series[1], unit)
    ax.set_xlabel('Число элементов, тыс.')
    fig.savefig(out / (filename + '.png'), dpi=180)