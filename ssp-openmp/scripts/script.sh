#!bin/bash

entradas=("2K_input.txt" "4K_input.txt" "8K_input.txt" "16K_input.txt")
threads=(2 4 8 16)

echo "Criando diretorio de logs"
mkdir -p logs

echo "Inicio dos testes com ssp_paralelo"

for t in "${threads[@]}"; do
   for e in "${entradas[@]}"; do
      log_file="logs/log_${t}_${e}"
      : > "$log_file"

      for ((i=1; i<=20; i++)); do
          ./ssp_paralelo "$t" < "./inputs/$e" >> "$log_file"
          if [ $? -eq 1 ]; then
              echo "Erro: execucao com ${t} threads e entrada ${e}"
          fi
      done
      echo "Arquivo $log_file pronto!"
   done
done

echo "Fim testes com ssp_paralelo"
#echo "Inicio dos testes com ssp_sequencial"
#
#for e in "${entradas[@]}"; do
#    log_file="logs/log_seq_${e}"
#    : > "$log_file"
#
#    for ((i=1; i <= 20; i++)); do
#        ./ssp_sequencial < "./inputs/$e" >> "$log_file"
#        if [ $? -eq 1 ]; then
#            echo "Erro: execucao sequencial com entrada ${e}"
#        fi
#    done
#    echo "Arquivo $log_file pronto!"
#done

echo "Testes concluidos"
