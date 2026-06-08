#!/bin/bash

entradas=("1K_input.txt" "2K_input.txt" "4K_input.txt" "8K_input.txt")
procs=(1 2 4 8 16)

NODES="bocchi,gojo,megumi"
OUTDIR="resultados"

echo "Criando diretorio de logs"
mkdir -p "$OUTDIR"

echo "Inicio dos testes com ssp_mpi"

for t in "${procs[@]}"; do
   for e in "${entradas[@]}"; do
      log_file="$OUTDIR/log_${t}_${e}"
      : > "$log_file"

      for ((i=1; i<=20; i++)); do
          srun \
          --nodelist="$NODES" \
          -n "$t" \
          --mpi=pmix \
          "./ssp_mpi" < "./inputs/$e" >> "$log_file"
          if [ $? -ne 0 ]; then
              echo "Erro: execucao com ${t} procs e entrada ${e}"
          fi
      done
      echo "Arquivo $log_file pronto!"
   done
done

echo "Fim testes com ssp_mpi"
echo "Inicio dos testes com ssp_sequencial"

for e in "${entradas[@]}"; do
   log_file="$OUTDIR/log_seq_${e}"
   : > "$log_file"

   for ((i=1; i <= 20; i++)); do
       ./ssp_sequencial < "./inputs/$e" >> "$log_file"
       if [ $? -ne 0 ]; then
           echo "Erro: execucao sequencial com entrada ${e}"
       fi
   done
   echo "Arquivo $log_file pronto!"
done

echo "Testes concluidos"
