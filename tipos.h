#pragma once

enum { GRAMA, PAREDE, CAMPO, ESTACAO, SAIDA, PORTAL, TEIA, PATRULHEIRO, FOGO, PERSEGUIDOR, GELO, DIAMANTE, CARVAO, NUM_TIPOS };

const int LINHAS = 30; 
const int COLUNAS = 30;
const int TAMANHO = 25; 
const int ALTURA_HUD = 60;
const int MAX_CAMPOS = 40;
const int MAX_PATRULHEIROS = 5;
const int MAX_PERSEGUIDORES = 3;
const int TOTAL_FASES = 3;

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

struct Posicao {
    int linha;
    int coluna;
};

struct Perseguidor {
    int linha;
    int coluna;
};

extern int mapa[LINHAS][COLUNAS];
