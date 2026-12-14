#include <iostream>
#include "tipos.h"
#include "bfs.h"

using namespace std;

const int TOTAL_CELULAS = LINHAS * COLUNAS;

Posicao analisa_melhor_posicao(Posicao origem, Posicao destino){
    int distancia[LINHAS][COLUNAS];
    Posicao deOndeVim[LINHAS][COLUNAS];

    for(int i = 0; i < LINHAS; i++){
        for(int j = 0; j < LINHAS; j++){
            distancia[i][j] = -1;
            deOndeVim[i][j] = {-1, -1};
        }
    }

    Posicao fila[TOTAL_CELULAS];
    int inicio = 0;
    int fim = 0;

    int mudancaLinha[4] = {-1, 1, 0, 0};
    int mudancaColuna[4] = {0, 0, -1, 1};

    distancia[origem.linha][origem.coluna] = 0;
    fila[fim] = origem;
    fim++;

    while(inicio < fim){
        Posicao atual = fila[inicio];
        inicio++; 

        if(atual.linha == destino.linha && atual.coluna == destino.coluna) break;

        for(int direcao = 0; direcao < 4; direcao++){
            int novaLinha = atual.linha + mudancaLinha[direcao];
            int novaColuna = atual.coluna + mudancaColuna[direcao];

            if(novaLinha < 0 || novaLinha >= LINHAS) continue;
            if(novaColuna < 0 || novaColuna >= COLUNAS) continue;

            if(mapa[novaLinha][novaColuna] == PAREDE) continue;

            if (distancia[novaLinha][novaColuna] != -1) continue;

            distancia[novaLinha][novaColuna] = distancia[atual.linha][atual.coluna] + 1;
            deOndeVim[novaLinha][novaColuna] = atual;
            fila[fim] = {novaLinha, novaColuna};
            fim++;
        }
    }

    if (distancia[destino.linha][destino.coluna] == -1) return origem;
    
    if (origem.linha == destino.linha && origem.coluna == destino.coluna) return origem;

    Posicao passo = destino;
    while (deOndeVim[passo.linha][passo.coluna].linha != origem.linha ||
       deOndeVim[passo.linha][passo.coluna].coluna != origem.coluna) {
    passo = deOndeVim[passo.linha][passo.coluna];
}

    return passo;
}

