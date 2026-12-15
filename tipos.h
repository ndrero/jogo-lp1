#pragma once

enum TipoCelula {
    GRAMA = 0,        // caminho livre
    PAREDE = 1,       // parede fixa
    CAMPO = 2,        // campo eletrico (drena energia num raio)
    ESTACAO = 3,      // estacao de energia (cenoura, uso unico)
    SAIDA = 4,        // saida da fase
    PORTAL = 5,       // obstaculo especial: perola do End (ORIGINAL BASICO)
    FOGO = 6,         // area de perigo: retira energia ao entrar
    PATRULHEIRO = 7,  // posicao inicial de um robo patrulheiro
    TEIA = 8,         // teia de aranha (ORIGINAL INTERMEDIARIO)
    PERSEGUIDOR = 9,  // posicao inicial de um robo perseguidor
    GELO = 10,        // piso escorregadio
    DIAMANTE = 11,    // coletavel (pontos)
    CARVAO = 12,      // coletavel (pontos)
    SENTINELA = 13,   // sentinela que dispara flechas (ORIGINAL AVANCADO)
    PORTA = 14,       // porta fechada: so abre com a alavanca
    ALAVANCA = 15,    // alavanca: ao pisar, abre todas as portas da fase
    // Estados internos (nao aparecem nos arquivos de fase)
    PORTA_ABERTA = 16,
    ALAVANCA_PUXADA = 17,
    NUM_TIPOS
};

const int MAIOR_CODIGO_ARQUIVO = ALAVANCA;

const int LINHAS = 30;
const int COLUNAS = 30;
const int TAMANHO = 25;
const int ALTURA_HUD = 60;
const int LARGURA_TELA = COLUNAS * TAMANHO;
const int ALTURA_TELA = LINHAS * TAMANHO + ALTURA_HUD;

const int MAX_CAMPOS = 40;
const int MAX_PATRULHEIROS = 5;
const int MAX_PERSEGUIDORES = 3;
const int MAX_SENTINELAS = 6;
const int MAX_TEIAS = 60;
const int TOTAL_FASES = 3;

const int LINHA_INICIAL = 1;
const int COLUNA_INICIAL = 1;

const int TAM_NOME = 40;
const int MAX_JOGADORES = 200;

struct Posicao {
    int linha;
    int coluna;
};

struct Robo {
    int linha;
    int coluna;
    int energia;
    int vidas;
    int pontos;
    int turnosPreso = 0;  // > 0 enquanto estiver preso numa teia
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

struct Perseguidor {
    int linha;
    int coluna;
};

struct Flecha {
    int linha;
    int coluna;
    int dl;
    int dc;
    bool ativa;
};

struct Sentinela {
    int linha;
    int coluna;
    int recarga;   // turnos ate poder disparar de novo
    int olharL;    // direcao do ultimo disparo (para desenho)
    int olharC;
    Flecha flecha;
};

struct TeiaRompida {
    int linha;
    int coluna;
    double momento;  // GetTime() em que foi rompida
};

// Valores lidos das linhas "@CHAVE=VALOR" de regras.txt
struct Config {
    int energiaMax = 100;
    int vidasIniciais = 3;
    int danoCampo = 10;
    int raioCampo = 1;
    int danoFogo = 10;
    int danoPatrulheiro = 40;
    int danoPerseguidor = 60;
    int pontosDiamante = 10;
    int pontosCarvao = 1;
    int bonusFase = 50;
    int deslizeGelo = 3;
    int turnosTeia = 2;
    int tempoTeia = 8;
    int alcanceSentinela = 7;
    int danoFlecha = 25;
    int recargaSentinela = 3;
    int velocidadeFlecha = 2;
};

struct Fase {
    int mapa[LINHAS][COLUNAS];
    Campo campos[MAX_CAMPOS];
    int numCampos;
    Patrulheiro patrulheiros[MAX_PATRULHEIROS];
    int numPatrulheiros;
    Perseguidor perseguidores[MAX_PERSEGUIDORES];
    int numPerseguidores;
    Sentinela sentinelas[MAX_SENTINELAS];
    int numSentinelas;
    TeiaRompida teiasRompidas[MAX_TEIAS];
    int numTeiasRompidas;
};

// Registro do arquivo binario estatisticas.dat (layout exigido pelo enunciado)
struct Estatistica {
    char nome[TAM_NOME];
    int partidasJogadas;
    int vitorias;
    int derrotas;
    int maiorPontuacao;
    int fasesConcluidas;
};
