# Compressão de imagens por AMBTC

Trabalho final de Laboratório de Programação. O projeto implementa uma variante
melhorada do AMBTC para imagens PGM. Para cada bloco, o encoder escolhe um
limiar que minimiza o erro quadrático, calcula dois tons e grava o mapa de bits.
O par de tons é representado por um índice de 15 bits. Após a decodificação,
um filtro gaussiano e um filtro de nitidez são selecionados por imagem.

## Compilação

Na raiz do projeto, execute:

```sh
make
```

Isso compila os executáveis `encoder`, `decoder`, `avaliador` e `main`. O
`main` processa em lote as imagens de uma pasta; os outros três programas podem
ser executados separadamente.

## Execução

Codificar uma imagem. A largura do bloco é opcional e, se omitida, vale 4:

```sh
./encoder entrada.pgm saida.bin [larguraBloco]
```

Decodificar apenas a partir do bitstream:

```sh
./decoder saida.bin reconstruida.pgm
```

Avaliar uma imagem e acrescentar os resultados a `resultados.csv`:

```sh
./avaliador entrada.pgm reconstruida.pgm saida.bin
```

Para processar em lote os PGM de `pgm_images` com blocos 4 × 4:

```sh
./main 4
```

Também é possível informar outra pasta de entrada:

```sh
./main 8 outra_pasta
```

O lote grava bitstreams em `output/compressed`, reconstruções PGM em
`output/reconstructed` e reinicia `resultados.csv` a cada execução. Essas
pastas já fazem parte do repositório.

As imagens aceitas são quadradas, com lados 128, 256, 512 ou 1024 pixels. A
largura do bloco deve ser uma potência de 2, de 4 até o lado da imagem. O
`maxval` do PGM deve estar entre 1 e 255.

## Seleção adaptativa dos filtros

O encoder testa quatro opções por imagem: gaussiano com intensidade 5/16 ou
7/16, cada uma com a nitidez ligada ou desligada. Escolhe a opção com menor MSE
em relação à imagem original e grava essa configuração nos bits de cabeçalho já
reservados para a largura do bloco. Assim, o decoder recupera a mesma
configuração sem aumentar o tamanho do bitstream.

No lote atual de 39 imagens, com blocos 4 × 4, o PSNR médio calculado a partir
das linhas de `resultados.csv` é 35,3510 dB (35,35 dB com duas casas). O bpp
médio é 1,9385 e o bpp máximo é 1,9395, também calculados a partir do CSV.
Todas as 39 imagens foram processadas sem falhas. Recalcule esses valores se o
código ou os resultados forem alterados antes da entrega.

## Declaração de uso de IA

A equipe utilizou ferramentas de IA generativa como apoio ao desenvolvimento.
As sugestões de código foram tratadas como propostas: foram adaptadas ao
projeto, compiladas com `make` e verificadas por execução do lote. O lote atual
processou 39 imagens sem falhas. Também foi conferido que encoder e decoder
independentes produzem, para uma imagem de exemplo, o mesmo bitstream e a mesma
reconstrução que o processamento em lote. A equipe continua responsável por
entender, revisar e explicar todo o código entregue.

### Ferramentas e contribuições

- **ChatGPT/Codex (modelo GPT-6):** usado para esclarecer o AMBTC e a
  especificação, gerar e refatorar trechos do encoder, decoder, evaluator,
  filtros e programas de linha de comando, investigar métricas e erros e
  comparar alternativas de pós-processamento. Houve contribuição em
  `lib/btc/encoder.c`, `lib/btc/decoder.c`, `lib/btc/evaluator.c`,
  `lib/pgm/filters.c`, `main.c`, `encoder_main.c`, `decoder_main.c`,
  `avaliador_main.c` e no `Makefile`.
- **Perplexity:** usado para pesquisar o
  AMBTC básico e possíveis melhorias.
- **Claude:** usado como apoio para
  compreender a manipulação de arquivos binários.
- **Seed 2.1:** usado como agente para fazer refatorações e apoiar a
  implementação de melhorias no algoritmo.

A codificação combinatória de 15 bits para representar o par de tons foi
trabalhada pela equipe com apoio do Codex na integração e nos ajustes. O código
PGM original foi fornecido pelo professor e convertido para uso como módulo;
as funções existentes de leitura e escrita PGM foram mantidas sem alteração de
corpos ou assinaturas nesta versão. O módulo `lib/dir` foi implementado com
base no código `lerDir`, disponibilizado pelo professor no Dropbox do projeto.

### Exemplos de prompts utilizados

- “Implemente as funções de avaliação: MSE, PSNR e bpp.”
- “Crie uma função no decoder que, com base em um bitstream, reconstrua uma
  imagem PGM”
- “Refatore a main.c para retirar os pós-processamentos de imagem de lá e
  colocar em um arquivo filters.c dentro de lib/pgm.”
- “Esclareça como funciona a versão adaptativa do gaussiano e do filtro de nitidez”
