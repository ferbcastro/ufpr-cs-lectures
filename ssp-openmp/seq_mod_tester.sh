#!bin/bash

entradas=("2K_input.txt")
dir="tmps"

echo "Criando diretorio das temporizacoes"
mkdir -p "$dir"

echo "Inicio dos testes"

for e in "${entradas[@]}"; do
    for ((i=1; i<=10; i++)); do
        log_file="$dir/log_total_${e}_${i}"
        : > "$log_file"
        ./ssp_sequencial < "./inputs/$e" >> "$log_file"
        if [ $? -eq 1 ]; then
            echo "Erro: execucao sequencial e entrada ${e}"
        fi
    done
done

for e in "${entradas[@]}"; do
    for ((i=1; i<=10; i++)); do
        log_file="$dir/log_paralelo_${e}_${i}"
        : > "$log_file"
        ./ssp_mod_sequencial < "./inputs/$e" >> "$log_file"
        if [ $? -eq 1 ]; then
            echo "Erro: execucao sequencial e entrada ${e}"
        fi
    done
done

echo "Testes concluidos"
