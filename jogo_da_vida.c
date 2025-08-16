/****
* Trabalho Computacional - Programação Estruturada/Programação II - 2025/1
* <Seu nome completo aqui>
****/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura principal para representar o jogo da vida
typedef struct {
    char nome_arquivo_entrada[256];    // Nome do arquivo de entrada
    char nome_arquivo_saida[256];      // Nome do arquivo de saída
    int num_linhas;                    // Número de linhas do tabuleiro
    int num_colunas;                   // Número de colunas do tabuleiro
    int num_geracoes;                  // Número de gerações a serem processadas
    char **matriz;                     // Matriz bidimensional do tabuleiro
} JogoDaVida;

// Protótipos das funções
int menu();
int abrir_arquivo_entrada(JogoDaVida *jogo);
int preencher_tabuleiro(JogoDaVida *jogo);
int rodar_geracoes(JogoDaVida *jogo);
void criar_nome_arquivo_saida(const char *entrada, char *saida);
void alocar_matriz(JogoDaVida *jogo);
void liberar_matriz(JogoDaVida *jogo);
int contar_vizinhos_vivos(JogoDaVida *jogo, int linha, int coluna);
void calcular_proxima_geracao(JogoDaVida *jogo, char **nova_matriz);
void salvar_geracao(FILE *arquivo, JogoDaVida *jogo, int num_geracao);
void inicializar_jogo(JogoDaVida *jogo);

// Função para inicializar a estrutura do jogo
void inicializar_jogo(JogoDaVida *jogo) {
    strcpy(jogo->nome_arquivo_entrada, "");
    strcpy(jogo->nome_arquivo_saida, "");
    jogo->num_linhas = 0;
    jogo->num_colunas = 0;
    jogo->num_geracoes = 0;
    jogo->matriz = NULL;
}

// Função para exibir o menu e retornar a opção escolhida
int menu() {
    int opcao;
    printf("\nMenu de opcoes:\n");
    printf("1 - Abrir arquivo de entrada\n");
    printf("2 - Preencher tabuleiro de entrada\n");
    printf("3 - Rodar geracoes\n");
    printf("Escolha sua opcao(-1 para sair): ");
    scanf("%d", &opcao);
    return opcao;
}

// Função para criar o nome do arquivo de saída baseado no arquivo de entrada
void criar_nome_arquivo_saida(const char *entrada, char *saida) {
    char temp[256];
    strcpy(temp, entrada);
    
    // Encontrar a última ocorrência de '.'
    char *ponto = strrchr(temp, '.');
    if (ponto != NULL) {
        *ponto = '\0'; // Remove a extensão
    }
    
    // Criar o nome de saída com sufixo "_out.txt"
    sprintf(saida, "%s_out.txt", temp);
}

// Função para alocar dinamicamente a matriz do tabuleiro
void alocar_matriz(JogoDaVida *jogo) {
    jogo->matriz = (char**)malloc(jogo->num_linhas * sizeof(char*));
    for (int i = 0; i < jogo->num_linhas; i++) {
        jogo->matriz[i] = (char*)malloc(jogo->num_colunas * sizeof(char));
    }
}

// Função para liberar a memória alocada para a matriz
void liberar_matriz(JogoDaVida *jogo) {
    if (jogo->matriz != NULL) {
        for (int i = 0; i < jogo->num_linhas; i++) {
            free(jogo->matriz[i]);
        }
        free(jogo->matriz);
        jogo->matriz = NULL;
    }
}

// Opção 1: Abrir arquivo de entrada
int abrir_arquivo_entrada(JogoDaVida *jogo) {
    FILE *arquivo;
    
    printf("Digite o nome do arquivo de entrada: ");
    scanf("%s", jogo->nome_arquivo_entrada);
    
    // Tentar abrir o arquivo
    arquivo = fopen(jogo->nome_arquivo_entrada, "r");
    if (arquivo == NULL) {
        printf("Falha ao abrir o arquivo! Voltando ao menu inicial!\n");
        return 0;
    }
    
    fclose(arquivo);
    
    // Criar nome do arquivo de saída
    criar_nome_arquivo_saida(jogo->nome_arquivo_entrada, jogo->nome_arquivo_saida);
    
    printf("Arquivo aberto com sucesso!\n");
    printf("Arquivo de saida sera: %s\n", jogo->nome_arquivo_saida);
    
    return 1;
}

// Opção 2: Preencher o tabuleiro de entrada
int preencher_tabuleiro(JogoDaVida *jogo) {
    FILE *arquivo;
    
    // Verificar se um arquivo foi aberto
    if (strlen(jogo->nome_arquivo_entrada) == 0) {
        printf("Erro: Nenhum arquivo de entrada foi aberto!\n");
        return 0;
    }
    
    arquivo = fopen(jogo->nome_arquivo_entrada, "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo de entrada!\n");
        return 0;
    }
    
    // Ler primeira linha: linhas, colunas, gerações
    fscanf(arquivo, "%d %d %d", &jogo->num_linhas, &jogo->num_colunas, &jogo->num_geracoes);
    
    // Alocar matriz dinamicamente
    alocar_matriz(jogo);
    
    // Ler o estado inicial do tabuleiro
    for (int i = 0; i < jogo->num_linhas; i++) {
        for (int j = 0; j < jogo->num_colunas; j++) {
            char celula;
            fscanf(arquivo, " %c", &celula);
            jogo->matriz[i][j] = celula;
        }
    }
    
    fclose(arquivo);
    
    printf("Tabuleiro preenchido com sucesso!\n");
    printf("Dimensoes: %dx%d, Geracoes: %d\n", 
           jogo->num_linhas, jogo->num_colunas, jogo->num_geracoes);
    
    return 1;
}

// Função para contar vizinhos vivos de uma célula
int contar_vizinhos_vivos(JogoDaVida *jogo, int linha, int coluna) {
    int contador = 0;
    
    // Verificar os 8 vizinhos
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            // Pular a célula central
            if (i == 0 && j == 0) continue;
            
            int nova_linha = linha + i;
            int nova_coluna = coluna + j;
            
            // Verificar se está dentro dos limites
            if (nova_linha >= 0 && nova_linha < jogo->num_linhas &&
                nova_coluna >= 0 && nova_coluna < jogo->num_colunas) {
                
                if (jogo->matriz[nova_linha][nova_coluna] == '0') {
                    contador++;
                }
            }
        }
    }
    
    return contador;
}

// Função para calcular a próxima geração
void calcular_proxima_geracao(JogoDaVida *jogo, char **nova_matriz) {
    for (int i = 0; i < jogo->num_linhas; i++) {
        for (int j = 0; j < jogo->num_colunas; j++) {
            int vizinhos_vivos = contar_vizinhos_vivos(jogo, i, j);
            char celula_atual = jogo->matriz[i][j];
            
            // Aplicar regras do Jogo da Vida
            if (celula_atual == '.') { // Célula morta
                if (vizinhos_vivos == 3) {
                    nova_matriz[i][j] = '0'; // Nasce
                } else {
                    nova_matriz[i][j] = '.'; // Permanece morta
                }
            } else { // Célula viva ('0')
                if (vizinhos_vivos < 2 || vizinhos_vivos > 3) {
                    nova_matriz[i][j] = '.'; // Morre
                } else {
                    nova_matriz[i][j] = '0'; // Permanece viva
                }
            }
        }
    }
}

// Função para salvar uma geração no arquivo
void salvar_geracao(FILE *arquivo, JogoDaVida *jogo, int num_geracao) {
    fprintf(arquivo, "Geracao %d:\n", num_geracao);
    
    for (int i = 0; i < jogo->num_linhas; i++) {
        for (int j = 0; j < jogo->num_colunas; j++) {
            fprintf(arquivo, "%c ", jogo->matriz[i][j]);
        }
        fprintf(arquivo, "\n");
    }
}

// Opção 3: Rodar gerações
int rodar_geracoes(JogoDaVida *jogo) {
    FILE *arquivo_saida;
    
    // Verificar se o tabuleiro foi preenchido
    if (jogo->matriz == NULL) {
        printf("Erro: Tabuleiro nao foi preenchido!\n");
        return 0;
    }
    
    // Abrir arquivo de saída
    arquivo_saida = fopen(jogo->nome_arquivo_saida, "w");
    if (arquivo_saida == NULL) {
        printf("Erro ao criar arquivo de saida!\n");
        return 0;
    }
    
    // Salvar geração 0 (estado inicial)
    salvar_geracao(arquivo_saida, jogo, 0);
    
    // Alocar matriz auxiliar para cálculos
    char **matriz_auxiliar = (char**)malloc(jogo->num_linhas * sizeof(char*));
    for (int i = 0; i < jogo->num_linhas; i++) {
        matriz_auxiliar[i] = (char*)malloc(jogo->num_colunas * sizeof(char));
    }
    
    // Calcular e salvar as próximas gerações
    for (int geracao = 1; geracao <= jogo->num_geracoes; geracao++) {
        // Calcular próxima geração
        calcular_proxima_geracao(jogo, matriz_auxiliar);
        
        // Copiar resultado para a matriz principal
        for (int i = 0; i < jogo->num_linhas; i++) {
            for (int j = 0; j < jogo->num_colunas; j++) {
                jogo->matriz[i][j] = matriz_auxiliar[i][j];
            }
        }
        
        // Salvar geração no arquivo
        salvar_geracao(arquivo_saida, jogo, geracao);
    }
    
    // Adicionar linha em branco no final
    fprintf(arquivo_saida, "\n");
    
    // Liberar matriz auxiliar
    for (int i = 0; i < jogo->num_linhas; i++) {
        free(matriz_auxiliar[i]);
    }
    free(matriz_auxiliar);
    
    fclose(arquivo_saida);
    
    printf("Geracoes processadas com sucesso!\n");
    printf("Resultado salvo em: %s\n", jogo->nome_arquivo_saida);
    
    return 1;
}

// Função principal
int main() {
    JogoDaVida jogo;
    inicializar_jogo(&jogo);
    
    int opcao;
    
    do {
        opcao = menu();
        
        switch (opcao) {
            case 1:
                abrir_arquivo_entrada(&jogo);
                break;
            case 2:
                preencher_tabuleiro(&jogo);
                break;
            case 3:
                rodar_geracoes(&jogo);
                break;
            case -1:
                printf("Saindo do programa...\n");
                break;
            default:
                printf("Opcao invalida!\n");
                break;
        }
    } while (opcao != -1);
    
    // Liberar memória antes de sair
    liberar_matriz(&jogo);
    
    return 0;
}