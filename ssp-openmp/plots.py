import matplotlib.pyplot as plt
import numpy as np

LOGS_DIR = "./logs"
PLOTS_DIR = "./plots"
PLOT_NAME = "full_plot.png"
THREADS = ["seq", "2", "4", "8", "16"]
TESTS = ["2K", "4K", "8K", "16K"]

data = [[]]

fig, axs = plt.subplots(nrows=4, ncols=5)
axs = axs.flatten()

for i, e in enumerate(TESTS):
    data.append([[]])
    for j, t in enumerate(THREADS):
        data[i].append([])
        with open(f'{LOGS_DIR}/log_{t}_{e}_input.txt') as file:
            for line in file:
                data[i][j].append(float(line.strip()))
            array = np.array(data[i][j])
            mean = array.mean()
            std = array.std()

            axs[i * 5 + j].set_title(f'Tempo (s): Threads = {t}; Input = {e}')
            axs[i * 5 + j].plot(array, marker='o', label=None)
            axs[i * 5 + j].axhline(mean, color='r', linestyle='--', label='mean')
            axs[i * 5 + j].fill_between(range(len(array)), mean - std, mean + std, color='r', alpha=0.2, label='std dev')
            axs[i * 5 + j].legend()

fig.set_size_inches((24, 16))
fig.tight_layout()
plt.savefig(f'{PLOTS_DIR}/{PLOT_NAME}')