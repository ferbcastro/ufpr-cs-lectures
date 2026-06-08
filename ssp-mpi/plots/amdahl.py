import numpy as np

LOGS_DIR = "./tmps"
TOTAL_LOGS = 10

total = []
parallel = []

for i in range(TOTAL_LOGS):
    with open(f'{LOGS_DIR}/log_total_2K_input.txt_{i+1}') as f:
        for line in f:
            total.append(float(line.strip()))

for i in range(TOTAL_LOGS):
    with open(f'{LOGS_DIR}/log_paralelo_2K_input.txt_{i+1}') as f:
        for line in f:
            parallel.append(float(line.strip()))

nptotal = np.array(total)
npparallel = np.array(parallel)

mean_total = nptotal.mean()
total_std_dev = nptotal.std()
mean_parallel = npparallel.mean()
par_std_dev = npparallel.std()

percent = 100 * mean_parallel / mean_total
err_prop = percent * np.sqrt((total_std_dev / mean_total) ** 2 * (par_std_dev / mean_parallel) ** 2)

print(round(mean_total, 2))
print(round(mean_parallel, 2))
print(round(percent, 2), "%")
print("err:", round(err_prop, 5))
