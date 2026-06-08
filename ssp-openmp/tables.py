import matplotlib.pyplot as plt
import numpy as np

LOGS_DIR = "./logs"
PLOTS_DIR = "./plots"
PLOT_NAME = "tables.png"
THREADS = ["seq", "2", "4", "8", "16"]
TESTS = ["2K", "4K", "8K", "16K"]

data = [[]]
eff = []
spd = []

for i, e in enumerate(TESTS):
    data.append([[]])
    spd.append([])
    eff.append([])
    for j, t in enumerate(THREADS):
        data[i].append([])
        with open(f'{LOGS_DIR}/log_{t}_{e}_input.txt') as file:
            for line in file:
                data[i][j].append(float(line.strip()))
            array = np.array(data[i][j])
            mean = array.mean()
            std = array.std()

            if t == "seq":
                mean_seq = mean
                mean_seq_std = std
            else:
                tmp_spd = mean_seq / mean
                tmp_eff = tmp_spd / int(t)

                spd_std = tmp_spd * np.sqrt((mean_seq_std / mean_seq) ** 2 + (std / mean) ** 2)
                spd[-1].append(f'{tmp_spd:.2f} +/- {spd_std:.4f}')
                eff_std = tmp_eff * np.sqrt((mean_seq_std / mean_seq) ** 2 + (std / mean) ** 2)
                eff[-1].append(f'{tmp_eff:.2f} +/- {eff_std:.4f}')

fig, axs = plt.subplots(figsize=(5, 3), nrows=2, ncols=1)
axs = axs.flatten()

axs[0].set_title('Eficiência')
axs[0].axis('tight')
axs[0].axis('off')
table1 = axs[0].table(cellText=eff,
                 rowLabels=[f'N={t}' for t in TESTS],
                 colLabels=[f'{t} CPUs' for t in THREADS[1:]],
                 cellLoc='center',
                 loc='center')

axs[1].set_title('Speedup')
axs[1].axis('tight')
axs[1].axis('off')
table2 = axs[1].table(cellText=spd,
                 rowLabels=[f'N={t}' for t in TESTS],
                 colLabels=[f'{t} CPUs' for t in THREADS[1:]],
                 cellLoc='center',
                 loc='center')


#table.auto_set_font_size(False)
#table.set_fontsize(10)
#table.scale(1, 1.5)

fig.tight_layout()
plt.savefig(f'{PLOTS_DIR}/{PLOT_NAME}')