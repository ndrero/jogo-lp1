#pragma once
#include "tipos.h"

// Efeitos da celula onde o robo acabou de entrar (coletaveis, estacao,
// fogo, portal, teia). Retorna true se o robo chegou a saida.
bool aplicarObstaculos(Robo &robo, Fase &fase, const Config &cfg);

// Campo eletrico: retira energia se o robo estiver no raio de algum campo.
void aplicarCampos(Robo &robo, const Fase &fase, const Config &cfg);

// Teia (original intermediario): rompe ao soltar o robo e se regenera com o tempo.
void romperTeia(Fase &fase, int linha, int coluna, double agora);
void atualizarTeias(Fase &fase, const Robo &robo, const Config &cfg, double agora);

// Inimigos
void moverPatrulheiro(Patrulheiro &patrulheiro, const Robo &robo, const Fase &fase);
void moverPerseguidor(Perseguidor &perseguidor, const Robo &robo, const Fase &fase);
void atualizarInimigos(Fase &fase, const Robo &robo, const Config &cfg);

// Sentinela (original avancado): detecta, dispara e move flechas.
void atualizarSentinelas(Fase &fase, Robo &robo, const Config &cfg);

// Contato (mesma celula ou vizinha) com patrulheiros/perseguidores.
bool emContato(int linhaA, int colunaA, int linhaB, int colunaB);
void verificarColisoes(Robo &robo, const Fase &fase, const Config &cfg);
