#pragma once
#include "tipos.h"

// Celulas que bloqueiam deslocamento (robo e inimigos).
bool celulaBloqueada(const int mapa[LINHAS][COLUNAS], int linha, int coluna);

// Proximo passo de 'origem' no menor caminho ate 'destino' (busca em largura).
// Se nao houver caminho, devolve a propria origem.
Posicao analisa_melhor_posicao(const int mapa[LINHAS][COLUNAS], Posicao origem, Posicao destino);

// true se alguma celula do tipo 'tipoDestino' e alcancavel a partir de 'origem'.
bool existeCaminhoAte(const int mapa[LINHAS][COLUNAS], Posicao origem, int tipoDestino);
