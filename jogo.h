#pragma once
#include <string>
#include "tipos.h"

enum Tela {
    TELA_REGRAS,
    TELA_NOME,
    TELA_INTRO_FASE,
    TELA_JOGANDO,
    TELA_VIDA_PERDIDA,
    TELA_FIM,
    TELA_ESTATISTICAS,
    TELA_ERRO
};

struct Jogo {
    Config cfg;
    std::string textoRegras;
    std::string textoFase[TOTAL_FASES + 1];  // indice 1..TOTAL_FASES
    Tela tela;
    std::string erro;

    // Identificacao do jogador
    char nomeDigitado[TAM_NOME];
    int tamanhoNome;
    std::string avisoNome;
    std::string boasVindas;
    Estatistica jogador;

    // Partida atual
    Fase fase;
    int numeroFase;
    Robo robo;
    int pontosInicioFase;
    int fasesConcluidas;
    bool partidaEmAndamento;
    bool venceu;

    // Estatisticas exibidas ao final
    Estatistica registros[MAX_JOGADORES];  // ordem do arquivo
    Estatistica ranking[MAX_JOGADORES];    // ordenado pela maior pontuacao
    int numRegistros;
    bool mostrarLista;
};

void iniciarJogo(Jogo &jogo);
void atualizarJogo(Jogo &jogo);

// Fechar a janela no meio de uma partida: registra como derrota.
void registrarPartidaInterrompida(Jogo &jogo);
