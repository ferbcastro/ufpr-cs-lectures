import numpy as np

LOGS_DIR = "./resultados"
THREADS = ["seq", "1", "2", "4", "8", "16"]
TESTS = ["1K", "2K", "4K", "8K"]

data = [[]]

fig, axs = plt.subplots(nrows=4, ncols=5)
axs = axs.flatten()

print('Gerando media e desvio para todos os logs...')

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
            print(f'Média para {e} entradas e {t} processos {mean}')
            print(f'Desvio padrao para {e} entradas e {t} processos {std}')
