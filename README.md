# Compressão de imagens por truncamento de blocos (BTC)

Trabalho Final de Laboratório de Programação (04.505.23, 2026.2), IFCE Campus Maracanaú, Prof. Daniel Ferreira.

## Equipe

| Nome | Matrícula |
|---|---|
| Francisco Israel Alves Barbosa | 20261045050116 |
| Yudi Bezerra Barbosa | 20261045050400 |
| Natyellen França de Sousa | 20261045050264 |
| Maria Clara Damasceno Sales Melo | 20261045050477 |

## Compilação

Requer GCC (testado com a versão 13.3.0) e `make`. Só usa a biblioteca padrão do C.

```sh
make
```

Cada `.c` é compilado em um `.o` (regra de padrão com `-c`) e depois ligado nos executáveis `main`, `encoder`, `decoder` e `avaliador`. `make all` (o alvo padrão) compila os quatro; `make clean` apaga os `.o` e os executáveis; `make run` compila o `main` e roda o lote em `pgm_images` com 2,0 bpp.

## Execução em lote

```sh
./main                    # categoria A (2,0 bpp) em pgm_images
./main 1.0                # categoria B
./main 2.0 outra_pasta
```

Os bitstreams ficam em `output/compressed` e as reconstruções em `output/reconstructed`. Cada execução reinicia o `resultados.csv`.

## Execução individual

```sh
./encoder entrada.pgm saida.bin [bpp]
./decoder saida.bin reconstruida.pgm
./avaliador entrada.pgm reconstruida.pgm saida.bin
```

- `bpp` é a taxa máxima desejada, de 0,3 a 8. O padrão é 2,0.
- As imagens devem ser PGM quadradas, com lado 128, 256, 512 ou 1024.
- O avaliador acrescenta uma linha ao `resultados.csv`.

## Como funciona

1. A imagem é dividida em blocos 16x16, que podem ser subdivididos em 8x8 e 4x4.
2. Cada bloco usa 1, 2, 4 ou 8 tons. O encoder escolhe o modo e a divisão que minimizam `erro + lambda * bits`.
3. Os tons são igualmente espaçados e ajustados por mínimos quadrados.
4. A média de cada bloco é prevista pelos pixels vizinhos já codificados, e só a diferença é gravada.
5. O mapa de níveis e os parâmetros passam por um codificador aritmético binário adaptativo, que usa os pixels vizinhos como contexto.
6. O encoder faz uma busca binária em `lambda` para respeitar a taxa pedida.

O bitstream começa com um cabeçalho de 16 bytes (assinatura `AMB8`, largura, altura e tamanho do bloco raiz). O decoder não precisa de nenhuma outra informação.

## Organização

| Arquivo | Conteúdo |
|---|---|
| `encoder_main.c`, `decoder_main.c`, `avaliador_main.c` | programas de linha de comando |
| `main.c` | processamento em lote |
| `lib/dir` | leitura da pasta e tempo |
| `lib/pgm` | leitura e escrita de PGM |
| `lib/btc/bitstream` | codificador aritmético |
| `lib/btc/block` | codificação de um bloco |
| `lib/btc/encoder`, `lib/btc/decoder` | compressão e reconstrução |
| `lib/btc/evaluator` | MSE, PSNR, bpp e CSV |

## Evolução dos resultados (37 imagens)

O commit `0c48880` ("versao-melhorada") tem mensagem vaga, mas é o ponto em que o projeto é reestruturado: cria `lib/btc/block` (divisão 16x16/8x8/4x4 e modos de 1 a 8 tons), cria `lib/btc/bitstream` (codificador aritmético binário adaptativo com contexto dos vizinhos) e reescreve encoder e decoder em torno de `erro + lambda * bits`, removendo os filtros da versão anterior. O build foi depois ajustado em `bb29489` e `f96bdab`.

| Versão | Commit | bpp máximo | PSNR médio (dB) | Descrição técnica |
|---|---|---|---|---|
| AMBTC básico 4x4 (medido com 39 imagens) | `5168e39` | 2,0020 | 33,16 (sem `ruler.512`, que dá PSNR infinito) | Blocos 4x4 com tons alto e baixo pela média e bitmap de níveis gravado no bitstream. |
| Limiar por erro quadrático, tons em 15 bits e filtros (medido com 39 imagens) | `81cc3c9` | 1,9395 | 35,35 | Limiar do bloco pelo menor erro quadrático (`4d16a3b`), par de tons indexado em 15 bits (`40eef2d`) e filtros gaussiano/nitidez adaptativos por imagem (`81cc3c9`). |
| Blocos 16/8/4 com 1, 2 ou 4 tons (medido com 39 imagens) | `0c48880` | 2,0000 | 37,76 | Divisão recursiva 16x16 → 8x8 → 4x4 e modos de 1, 2 ou 4 tons por bloco. |
| Até 8 tons e codificação aritmética (categoria A, medido com 39 imagens) | `0c48880` | 1,8994 | 41,72 | Até 8 tons por bloco, previsão da média do bloco pelos vizinhos e codificador aritmético binário adaptativo. |
| Alvo de 2,0 bpp (categoria A, versão atual) | `0c48880` | 1,9998 | 41,45 | Busca binária em `lambda` para respeitar a taxa alvo da categoria A. |

## Declaração de uso de IA

### Ferramentas e finalidade

- **Claude Sonnet 5.5 (Anthropic):** sugestão de melhorias, geração de código da versão atual, revisão em relação ao enunciado e redação deste README.
- **ChatGPT/Codex (GPT-6):** esclarecimento do AMBTC, geração e refatoração de código em versões anteriores.
- **Perplexity:** pesquisa sobre o AMBTC e possíveis melhorias.
- **Seed 2.1:** refatorações e apoio a melhorias em versões anteriores.

### Arquivos com contribuição de IA

`lib/btc/bitstream.*`, `lib/btc/block.*`, `lib/btc/encoder.*`, `lib/btc/decoder.*`, `lib/btc/evaluator.*`, `encoder_main.c`, `decoder_main.c`, `avaliador_main.c`, `main.c`, `Makefile` e este README.

### Verificação

Nesta versão foram conferidos de fato:

- Compilação sem erros com `make clean && make` (um `.o` por `.c`).
- `./main` reproduz o `resultados.csv`: 37 imagens, nenhuma falha, com bytes, bpp, MSE e PSNR idênticos por imagem à execução de referência.
- Os 37 bitstreams em `output/compressed` são idênticos byte a byte aos de referência (conferidos com `cmp`).
- bpp máximo = 1,9998 (≤ 2,0) e PSNR médio = 41,45 dB, calculados a partir do `resultados.csv`.
- Tempo do lote: cerca de 213 s para as 37 imagens (≈5,8 s por imagem).
- `encoder`, `decoder` e `avaliador` executados isoladamente em uma imagem geram o mesmo bitstream e a mesma linha de `resultados.csv` que o `./main`.

### Exemplos de prompts utilizados

- “Implemente as funções de avaliação: MSE, PSNR e bpp.”
- “Crie uma função no decoder que, com base em um bitstream, reconstrua uma
  imagem PGM”
- “Refatore a main.c para retirar os pós-processamentos de imagem de lá e
  colocar em um arquivo filters.c dentro de lib/pgm.”
- “Esclareça como funciona a versão adaptativa do gaussiano e do filtro de nitidez”
