import os
import subprocess
from itertools import combinations

# diretório com arquivos
dir_path = "./ssps"

# lista apenas arquivos
files = [f for f in os.listdir(dir_path) if os.path.isfile(os.path.join(dir_path, f))]

# gera todos os pares possíveis
for f1, f2 in combinations(files, 2):
    path1 = os.path.join(dir_path, f1)
    path2 = os.path.join(dir_path, f2)
    #print(f"Comparando {f1} x {f2}")
    subprocess.run(["diff", path1, path2])