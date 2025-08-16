# Jogo da Vida - Conway's Game of Life

Este programa implementa o "Jogo da Vida" de John Horton Conway em linguagem C, seguindo as especificações acadêmicas fornecidas.

## Estrutura do Projeto

- `jogo_da_vida.c` - Código fonte principal
- `teste_9x9.txt` - Arquivo de teste com configuração 9x9
- `exemplo_blinker.txt` - Exemplo com padrão "blinker" (oscilador)
- `teste_automatico.sh` - Script para teste automatizado

## Como Compilar

```bash
gcc -o jogo_da_vida jogo_da_vida.c
```

## Como Executar

```bash
./jogo_da_vida
```

O programa apresentará um menu interativo:

```
Menu de opcoes:
1 - Abrir arquivo de entrada
2 - Preencher tabuleiro de entrada  
3 - Rodar geracoes
Escolha sua opcao(-1 para sair):
```

## Formato do Arquivo de Entrada

A primeira linha deve conter três inteiros separados por espaço:
- Número de linhas
- Número de colunas  
- Número de gerações

As demais linhas representam o tabuleiro inicial:
- `.` = célula morta
- `0` = célula viva

Exemplo:
```
5 5 4
. . . . .
. . 0 . .
. . 0 . .
. . 0 . .
. . . . .
```

## Funcionalidades Implementadas

### Opção 1: Abrir arquivo de entrada
- Solicita nome do arquivo
- Verifica se o arquivo existe
- Gera automaticamente o nome do arquivo de saída (adiciona "_out.txt")

### Opção 2: Preencher tabuleiro de entrada
- Lê dimensões e número de gerações
- Aloca dinamicamente a matriz
- Carrega o estado inicial do tabuleiro

### Opção 3: Rodar gerações
- Implementa as regras do Jogo da Vida:
  - Célula morta com 3 vizinhos vivos nasce
  - Célula viva com < 2 vizinhos morre (solidão)
  - Célula viva com > 3 vizinhos morre (superpopulação)
  - Célula viva com 2-3 vizinhos sobrevive
- Salva todas as gerações no arquivo de saída
- Usa matriz auxiliar para cálculos simultâneos

## Estruturas de Dados

O programa utiliza uma struct principal `JogoDaVida` contendo:
- Nome dos arquivos de entrada e saída
- Dimensões do tabuleiro
- Número de gerações
- Ponteiro para matriz bidimensional alocada dinamicamente

## Conceitos C Utilizados

- ✅ Matrizes com alocação dinâmica
- ✅ Strings
- ✅ Structs
- ✅ Ponteiros
- ✅ Funções modulares
- ✅ Manipulação de arquivos
- ✅ Gerenciamento de memória

## Teste Automatizado

Execute o script de teste:
```bash
./teste_automatico.sh
```

O script compila o programa, executa com dados de teste e verifica o resultado.