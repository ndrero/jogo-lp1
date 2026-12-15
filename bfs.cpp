#include "bfs.h"

const int TOTAL_CELULAS = LINHAS * COLUNAS;
const int MUDANCA_LINHA[4] = {-1, 1, 0, 0};
const int MUDANCA_COLUNA[4] = {0, 0, -1, 1};

bool celulaBloqueada(const int mapa[LINHAS][COLUNAS], int linha, int coluna){
    if(linha < 0 || linha >= LINHAS || coluna < 0 || coluna >= COLUNAS) return true;
    int tipo = mapa[linha][coluna];
    return tipo == PAREDE || tipo == SENTINELA || tipo == PORTA;
}

// Busca em largura a partir de 'origem'. Preenche distancia (-1 = inalcancavel)
// e deOndeVim (celula anterior no caminho). Para se encontrar 'destino'.
static void buscaEmLargura(const int mapa[LINHAS][COLUNAS], Posicao origem, Posicao destino,
                           int distancia[LINHAS][COLUNAS], Posicao deOndeVim[LINHAS][COLUNAS]){
    for(int i = 0; i < LINHAS; i++){
        for(int j = 0; j < COLUNAS; j++){
            distancia[i][j] = -1;
            deOndeVim[i][j] = {-1, -1};
        }
    }

    Posicao fila[TOTAL_CELULAS];
    int inicio = 0;
    int fim = 0;

    distancia[origem.linha][origem.coluna] = 0;
    fila[fim++] = origem;

    while(inicio < fim){
        Posicao atual = fila[inicio++];
        if(atual.linha == destino.linha && atual.coluna == destino.coluna) break;

        for(int direcao = 0; direcao < 4; direcao++){
            int novaLinha = atual.linha + MUDANCA_LINHA[direcao];
            int novaColuna = atual.coluna + MUDANCA_COLUNA[direcao];

            if(celulaBloqueada(mapa, novaLinha, novaColuna)) continue;
            if(distancia[novaLinha][novaColuna] != -1) continue;

            distancia[novaLinha][novaColuna] = distancia[atual.linha][atual.coluna] + 1;
            deOndeVim[novaLinha][novaColuna] = atual;
            fila[fim++] = {novaLinha, novaColuna};
        }
    }
}

Posicao analisa_melhor_posicao(const int mapa[LINHAS][COLUNAS], Posicao origem, Posicao destino){
    if(origem.linha == destino.linha && origem.coluna == destino.coluna) return origem;

    int distancia[LINHAS][COLUNAS];
    Posicao deOndeVim[LINHAS][COLUNAS];
    buscaEmLargura(mapa, origem, destino, distancia, deOndeVim);

    if(distancia[destino.linha][destino.coluna] == -1) return origem;

    // Volta pelo caminho ate o passo imediatamente apos a origem
    Posicao passo = destino;
    while(deOndeVim[passo.linha][passo.coluna].linha != origem.linha ||
          deOndeVim[passo.linha][passo.coluna].coluna != origem.coluna){
        passo = deOndeVim[passo.linha][passo.coluna];
    }
    return passo;
}

bool existeCaminhoAte(const int mapa[LINHAS][COLUNAS], Posicao origem, int tipoDestino){
    int distancia[LINHAS][COLUNAS];
    Posicao deOndeVim[LINHAS][COLUNAS];
    buscaEmLargura(mapa, origem, {-1, -1}, distancia, deOndeVim);

    for(int i = 0; i < LINHAS; i++)
        for(int j = 0; j < COLUNAS; j++)
            if(mapa[i][j] == tipoDestino && distancia[i][j] != -1) return true;
    return false;
}
