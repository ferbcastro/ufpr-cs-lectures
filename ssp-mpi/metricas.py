import numpy as np

LOGS_DIR = "./resultados"
THREADS = ["1", "2", "4", "8", "16"]
TESTS = ["1K", "2K", "4K", "8K"]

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

            if t == "1":
                mean_seq = mean
                mean_seq_std = std
            else:
                tmp_spd = mean_seq / mean
                tmp_eff = tmp_spd / int(t)

                spd_std = tmp_spd * np.sqrt((mean_seq_std / mean_seq) ** 2 + (std / mean) ** 2)
                eff_std = tmp_eff * np.sqrt((mean_seq_std / mean_seq) ** 2 + (std / mean) ** 2)

                print(f'Speedup para {e} entradas e {t} processos foi {tmp_spd:.2f} +/- {spd_std:.4f}')
                print(f'Eficiencia para {e} entradas e {t} processos foi {tmp_eff:.2f} +/- {eff_std:.4f}')
