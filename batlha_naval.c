#include <stdio.h>

// Verifica se posição está dentro do tabuleiro 10x10
int pode_posicionar(int linha, int coluna)
{
    return (linha >= 0 && linha < 10 && coluna >= 0 && coluna < 10);
}

int main()
{
    // Tabuleiro principal 10x10
    int tabuleiro[10][10] = {0};

    // Declaração dos navios com tamanhos diferentes
    int navioH[3] = {1, 1, 1};           // Navio horizontal (3 posições)
    int navioY[5] = {2, 2, 2, 2, 2};     // Navio vertical (5 posições)
    int navioYX[4] = {3, 3, 3, 3};       // Navio diagonal
    int navioXY[6] = {4, 4, 4, 4, 4, 4}; // Outro navio diagonal

    // Posiciona navio horizontal na linha 1
    for (int i = 0; i < 3; i++)
    {
        int coluna = 1 + i, linha = 1;
        if (!pode_posicionar(linha, coluna))
        {
            printf("NavioH fora do tabuleiro\n");
            break;
        }
        else if (tabuleiro[linha][coluna] != 0)
        {
            printf("ja tem barco ai na posicao %d, %d fi\n", linha, coluna);
            break;
        }
        else
        {
            tabuleiro[linha][coluna] = navioH[i];
        }
    }

    // Posiciona navio vertical na coluna 2
    for (int i = 0; i < 5; i++)
    {
        int coluna = 2, linha = 3 + i;
        if (!pode_posicionar(linha, coluna))
        {
            printf("NavioY fora do tabuleiro\n");
            break;
        }
        else if (tabuleiro[linha][coluna] != 0)
        {
            printf("ja tem barco ai na posicao %d, %d fi\n", linha, coluna);
            break;
        }
        else
        {
            tabuleiro[linha][coluna] = navioY[i];
        }
    }

    // Posiciona navio na diagonal principal
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            int coluna = 3 + i, linha = 5 + i;
            if (i == j)
            {
                if (!pode_posicionar(linha, coluna))
                {
                    printf("navio YX fora do tabuleiro\n");
                    break;
                }
                else if (tabuleiro[linha][coluna] != 0)
                {
                    printf("ja tem barco ai na posicao %d, %d fi\n", linha, coluna);
                    break;
                }
                else
                {
                    tabuleiro[3 + i][5 + i] = navioYX[i];
                }
            }
        }
    }

    // Outro navio diagonal
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            int coluna = 5, linha = 5;
            if (i == j)
            {
                if (!pode_posicionar(linha, coluna))
                {
                    printf("navio XY fora do tabuleiro\n");
                    break;
                }
                else if (tabuleiro[linha][coluna] != 0)
                {
                    printf("ja tem barco ai na posicao %d, %d fi\n", linha, coluna);
                    break;
                }
                else
                {
                    tabuleiro[3 + i][7 + j] = navioXY[i];
                }
            }
        }
    }

    // Cria formato de triângulo no tabuleiro
    int tabu_tri[10][10] = {0};
    int tamanho = 5;
    int linha_inicio = 2;
    int coluna_centro = 5;

    for (int i = 0; i < tamanho; i++)
    {
        int largura = 2 * i + 1;
        int coluna_inicio = coluna_centro - i;

        for (int j = 0; j < largura; j++)
        {
            int linha = linha_inicio + i;
            int coluna = coluna_inicio + j;

            if (pode_posicionar(linha, coluna))
            {
                tabu_tri[linha][coluna] = 5;
            }
        }
    }

    // Imprime tabuleiro do triângulo
    printf("\nTabuleiro do Triangulo:\n");
    printf("   ");
    for (int i = 0; i < 10; i++)
    {
        printf("%2d ", i);
    }
    printf("\n");

    for (int i = 0; i < 10; i++)
    {
        printf("%2d ", i);
        for (int j = 0; j < 10; j++)
        {
            printf("%2d ", tabu_tri[i][j]);
        }
        printf("\n");
    }

    // Cria formato de cruz
    int tabu_cru[10][10] = {0};
    int tamanho_bra = 5;
    int linha_inicio_c = 4;
    int coluna_centro_c = 4;

    // Braço vertical da cruz
    for (int i = -tamanho_bra; i <= tamanho_bra; i++)
    {
        int linha = linha_inicio_c + i;
        int coluna = coluna_centro_c;

        if (pode_posicionar(linha, coluna))
        {
            tabu_cru[linha][coluna] = 6;
        }
    }

    // Braço horizontal da cruz
    for (int i = -tamanho_bra; i <= tamanho_bra; i++)
    {
        int linha = linha_inicio_c;
        int coluna = coluna_centro_c + i;

        if (pode_posicionar(linha, coluna))
        {
            tabu_cru[linha][coluna] = 6;
        }
    }

    // Imprime tabuleiro da cruz
    printf("Tabuleiro da cruz:\n");
    printf("   ");
    for (int i = 0; i < 10; i++)
    {
        printf("%2d ", i);
    }
    printf("\n");

    for (int i = 0; i < 10; i++)
    {
        printf("%2d ", i);
        for (int j = 0; j < 10; j++)
        {
            printf("%2d ", tabu_cru[i][j]);
        }
        printf("\n");
    }

    // Cria formato de losango (octaedro)
    int tabu_octa[10][10] = {0};
    int tamanho_o = 4;
    int centro_linha_o = 4;
    int centro_coluna_o = 4;

    for (int i = 0; i <= tamanho_o; i++)
    {
        // Parte de CIMA do losango
        int largura_cima = 2 * i + 1;
        int coluna_inicio_cima = centro_coluna_o - i;

        for (int j = 0; j < largura_cima; j++)
        {
            int linha_cima = centro_linha_o - tamanho_o + i;
            int coluna_cima = coluna_inicio_cima + j;

            if (pode_posicionar(linha_cima, coluna_cima))
            {
                tabu_octa[linha_cima][coluna_cima] = 7;
            }
        }

        // Parte de BAIXO do losango
        int largura_baixo = 2 * i + 1;
        int coluna_inicio_baixo = centro_coluna_o - i;

        for (int j = 0; j < largura_baixo; j++)
        {
            int linha_baixo = centro_linha_o + tamanho_o - i;
            int coluna_baixo = coluna_inicio_baixo + j;

            if (pode_posicionar(linha_baixo, coluna_baixo))
            {
                tabu_octa[linha_baixo][coluna_baixo] = 7;
            }
        }
    }

    // Imprime tabuleiro do losango
    printf("Tabuleiro do octadredo:\n");
    printf("   ");
    for (int i = 0; i < 10; i++)
    {
        printf("%2d ", i);
    }
    printf("\n");

    for (int i = 0; i < 10; i++)
    {
        printf("%2d ", i);
        for (int j = 0; j < 10; j++)
        {
            printf("%2d ", tabu_octa[i][j]);
        }
        printf("\n");
    }

    // Imprime tabuleiro principal com navios
    printf("Tabuleiro dos navios:\n");
    printf("   ");
    for (int i = 0; i < 10; i++)
    {
        printf("%3d", i);
    }
    printf("\n");

    for (int i = 0; i < 10; i++)
    {
        printf("%3d", i);
        for (int j = 0; j < 10; j++)
        {
            printf("%3d", tabuleiro[i][j]);
        }
        printf("\n");
    }

    return 0;
}