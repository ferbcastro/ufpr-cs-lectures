# Codificação de Hamming (31, 26)

## Encoder
O gerador da arquivo codificado faz a leitura de blocos de 26 bits do arquivo usando um par de contadores, um para byte e outro para bit dentro do arquivo. Uma variavel de 32 bits (uint) foi usada para guardar o bloco codificado. Então, para cada bit ativo no bloco de 26 bits, a posição correspondente no bloco codificado é ativada. Ao mesmo tempo, o xor das posições ativas no bloco hamming é calculado.

Após a manipulação dos 26 bits, o resultado do xor é guardado nas posições de paridade, e.g. bit menos significativo do xor fica na posição primeira posição da variável de 32 bits. Feito isso, o bloco codificado é escrito em formato hexadecimal de 8 caracteres no arquivo .hamming junto com um espaço ou carácter de nova linha para separar blocos escritos adiante.

O ciclo descrito se repete até que todos os bytes do arquivo sejam processados. Caso o tamanho do arquivo (em bits) não seja um múltiplo de 26, os bits do último bloco hamming não serão todos usados e ficarão em zero. De forma a evitar que .dec contenha esses bits extras, o tamanho inicial do arquivo é escrito em hexadecimal no início do arquivo codificado para uso do Decoder.

## Decoder

Primeiramente extrai o tamanho do arquivo pre codifição da primeira linha do arquivo.

Extrai blocos de 32 bits representados como hexadecimais, os converte para um uint32
e para cada bloco aplica uma verificação de erro usando a paridade dos bits (via checkError),
corrigindo o erro de um bit, caso o resultado nao seja zero.

Em seguida, os bits de paridade são removidos com removeParityBits, recuperando os 26 bits originais
de dados. Esses bits são então agregados num buffer de escrita de 32 bits que, a cada 4 bytes completos,
é gravado no arquivo de saída .dec.

O processo continua até que todos os blocos codificados tenham sido processados, respeitando o tamanho
original dos dados especificado no cabeçalho do arquivo.
