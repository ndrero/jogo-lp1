#pragma once

enum { GRAMA, PAREDE, CAMPO, ESTACAO, SAIDA, PORTAL, TEIA, PATRULHEIRO, FOGO, NUM_TIPOS };

const int LINHAS = 30; 
const int COLUNAS = 30;
const int TAMANHO = 20; 
const int ALTURA_HUD = 60;
const int MAX_CAMPOS = 20;
const int MAX_PATRULHEIROS = 5;
const int TOTAL_FASES = 2;

struct Robo { 
    int linha; 
    int coluna; 
    int energia; 
    int vidas; 
    int pontos; 
    bool estaPreso = false;
};

struct Campo {
    int linha;
    int coluna;
};

struct Patrulheiro {
    int linha;
    int coluna;
    int ultimaMovimentacaoLinha = 0;
    int ultimaMovimentacaoColuna = 0;
};


extern int mapa[LINHAS][COLUNAS];
