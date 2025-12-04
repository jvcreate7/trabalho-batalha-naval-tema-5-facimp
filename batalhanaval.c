#include <stdio.h>
#include <stdlib.h> // Necessário para a função abs()

/*
 Desafio Batalha Naval 
 Nível: Mestre (Avançado)
 
 Este programa simula um tabuleiro de Batalha Naval 10x10 com:
 - Navios posicionados (Horizontal, Vertical, Diagonal)
 - Habilidades Especiais (Cone, Cruz, Octaedro) afetando áreas
*/

// Definição de constantes para facilitar a manutenção
#define TAM_TABULEIRO 10
#define TAM_MATRIZ_HABILIDADE 5
#define AGUA 0
#define NAVIO 3
#define AFETADO 5

int main() {
    // Declaração da matriz do tabuleiro 10x10
    int tabuleiro[TAM_TABULEIRO][TAM_TABULEIRO];
    
    // Matrizes para as habilidades (5x5 para ter espaço suficiente)
    int matrizCone[TAM_MATRIZ_HABILIDADE][TAM_MATRIZ_HABILIDADE];
    int matrizCruz[TAM_MATRIZ_HABILIDADE][TAM_MATRIZ_HABILIDADE];
    int matrizOctaedro[TAM_MATRIZ_HABILIDADE][TAM_MATRIZ_HABILIDADE];

    // Inicialização do Tabuleiro com ÁGUA (0)
    for (int i = 0; i < TAM_TABULEIRO; i++) {
        for (int j = 0; j < TAM_TABULEIRO; j++) {
            tabuleiro[i][j] = AGUA;
        }
    }

    // 
    // ETAPA 1: POSICIONAMENTO DOS NAVIOS (Níveis Novato/Intermediário)
    // 
    
    // Navio 1: Vertical (Posição: [2,2] a [4,2])
    for(int i = 0; i < 3; i++) {
        tabuleiro[2 + i][2] = NAVIO;
    }

    // Navio 2: Horizontal (Posição: [7,5] a [7,7])
    for(int i = 0; i < 3; i++) {
        tabuleiro[7][5 + i] = NAVIO;
    }

    // Navio 3: Diagonal Principal (Posição: [1,8] descendo para direita)
    for(int i = 0; i < 3; i++) {
        // Verifica limites antes de colocar
        if(1 + i < TAM_TABULEIRO && 8 + i < TAM_TABULEIRO)
            tabuleiro[1 + i][8 + i] = NAVIO;
    }

    // Navio 4: Diagonal Secundária (Posição: [8,1] subindo para direita)
    for(int i = 0; i < 3; i++) {
         if(8 - i >= 0 && 1 + i < TAM_TABULEIRO)
            tabuleiro[8 - i][1 + i] = NAVIO;
    }


    // 
    // ETAPA 2: DEFINIÇÃO DAS HABILIDADES (Nível Mestre)
    // 
    
    // 1. Geração da Matriz CONE (Triângulo)
    // Lógica: Em uma matriz 5x5, preenchemos formando uma pirâmide.
    for (int i = 0; i < TAM_MATRIZ_HABILIDADE; i++) {
        for (int j = 0; j < TAM_MATRIZ_HABILIDADE; j++) {
            // Lógica do triângulo: linha 0 tem 1, linha 1 tem 3, linha 2 tem 5...
            // Usamos o centro da coluna (2) como referência
            int centro = TAM_MATRIZ_HABILIDADE / 2; // 2
            if (i < 3 && j >= (centro - i) && j <= (centro + i)) {
                matrizCone[i][j] = 1;
            } else {
                matrizCone[i][j] = 0;
            }
        }
    }

    // 2. Geração da Matriz CRUZ
    // Lógica: Preenche a linha central e a coluna central
    for (int i = 0; i < TAM_MATRIZ_HABILIDADE; i++) {
        for (int j = 0; j < TAM_MATRIZ_HABILIDADE; j++) {
            int centro = TAM_MATRIZ_HABILIDADE / 2;
            if (i == centro || j == centro) {
                matrizCruz[i][j] = 1;
            } else {
                matrizCruz[i][j] = 0;
            }
        }
    }

    // 3. Geração da Matriz OCTAEDRO (Losango)
    // Lógica: Distância de Manhattan. |x - centro| + |y - centro| <= raio
    for (int i = 0; i < TAM_MATRIZ_HABILIDADE; i++) {
        for (int j = 0; j < TAM_MATRIZ_HABILIDADE; j++) {
            int centro = TAM_MATRIZ_HABILIDADE / 2;
            // Verifica a distância do centro. Se for menor ou igual a 2, preenche.
            if (abs(i - centro) + abs(j - centro) <= 2) {
                matrizOctaedro[i][j] = 1;
            } else {
                matrizOctaedro[i][j] = 0;
            }
        }
    }


    // 
    // ETAPA 3: APLICAÇÃO DAS HABILIDADES NO TABULEIRO
    // 
    
    // Função auxiliar (implementada via lógica direta) para aplicar a matriz
    // Vamos definir pontos de origem (centro do efeito) no tabuleiro principal
    
    // Aplica CONE no topo esquerdo (Origem aproximada: [1,2])
    int origemConeX = 0; // Linha base no tabuleiro
    int origemConeY = 1; // Coluna base no tabuleiro
    
    for(int i = 0; i < TAM_MATRIZ_HABILIDADE; i++) {
        for(int j = 0; j < TAM_MATRIZ_HABILIDADE; j++) {
            if(matrizCone[i][j] == 1) {
                int tabX = origemConeX + i;
                int tabY = origemConeY + j;
                // Verifica se está dentro do tabuleiro
                if(tabX >= 0 && tabX < TAM_TABULEIRO && tabY >= 0 && tabY < TAM_TABULEIRO) {
                    tabuleiro[tabX][tabY] = AFETADO;
                }
            }
        }
    }

    // Aplica CRUZ no centro (Origem aproximada: [4,3])
    int origemCruzX = 3; 
    int origemCruzY = 1;
    
    for(int i = 0; i < TAM_MATRIZ_HABILIDADE; i++) {
        for(int j = 0; j < TAM_MATRIZ_HABILIDADE; j++) {
            if(matrizCruz[i][j] == 1) {
                int tabX = origemCruzX + i;
                int tabY = origemCruzY + j;
                if(tabX >= 0 && tabX < TAM_TABULEIRO && tabY >= 0 && tabY < TAM_TABULEIRO) {
                    tabuleiro[tabX][tabY] = AFETADO;
                }
            }
        }
    }

    // Aplica OCTAEDRO na direita inferior (Origem aproximada: [6,6])
    int origemOctaX = 5; 
    int origemOctaY = 5;
    
    for(int i = 0; i < TAM_MATRIZ_HABILIDADE; i++) {
        for(int j = 0; j < TAM_MATRIZ_HABILIDADE; j++) {
            if(matrizOctaedro[i][j] == 1) {
                int tabX = origemOctaX + i;
                int tabY = origemOctaY + j;
                if(tabX >= 0 && tabX < TAM_TABULEIRO && tabY >= 0 && tabY < TAM_TABULEIRO) {
                    tabuleiro[tabX][tabY] = AFETADO;
                }
            }
        }
    }

    // 
    // ETAPA 4: EXIBIÇÃO DO TABULEIRO FINAL
    // 

    printf("=== Batalha Naval - Tabuleiro Final ===\n");
    printf("Legenda: 0 = Agua | 3 = Navio | 5 = Atingido por Habilidade\n\n");

    // Imprime cabeçalho das colunas
    printf("   ");
    for(int j = 0; j < TAM_TABULEIRO; j++) printf("%d ", j);
    printf("\n");

    for (int i = 0; i < TAM_TABULEIRO; i++) {
        printf("%d |", i); // Número da linha
        for (int j = 0; j < TAM_TABULEIRO; j++) {
            
            // Exibição simples dos valores
            printf("%d ", tabuleiro[i][j]);
        }
        printf("|\n");
    }

    return 0;
}
