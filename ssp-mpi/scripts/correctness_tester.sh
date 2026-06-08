#!bin/bash

entradas=("2K_input.txt")
threads=(2)

echo "Criando diretorio de logs"
mkdir -p ssps

echo "Inicio dos testes"

for t in "${threads[@]}"; do
   for e in "${entradas[@]}"; do
      for ((i=1; i<=10; i++)); do
            log_file="ssps/log_${t}_${e}_${i}"
            : > "$log_file"
          ./ssp_paralelo "$t" < "./inputs/$e" >> "$log_file"
          if [ $? -eq 1 ]; then
              echo "Erro: execucao com ${t} threads e entrada ${e}"
          fi
      done
   done
done

for e in "${entradas[@]}"; do
    for ((i=1; i<=10; i++)); do
        log_file="ssps/log_seq_${e}_${i}"
        : > "$log_file"
        ./ssp_sequencial < "./inputs/$e" >> "$log_file"
        if [ $? -eq 1 ]; then
            echo "Erro: execucao sequencial e entrada ${e}"
        fi
    done
done

python3 differ.py > diff.txt

echo "Testes concluidos"
