#include "obstaculos.h"
#include "bfs.h"
#include "robo.h"
#include <cstdlib>
#include "raylib.h"  // GetRandomValue

bool aplicarObstaculos(Robo &robo, Fase &fase, const Config &cfg){
    int &casa = fase.mapa[robo.linha][robo.coluna];

    switch(casa){
        case DIAMANTE:
            robo.pontos += cfg.pontosDiamante;
            casa = GRAMA;
            break;
        case CARVAO:
            robo.pontos += cfg.pontosCarvao;
            casa = GRAMA;
            break;
        case ESTACAO:  // recarga ate o maximo, uso unico
            robo.energia = cfg.energiaMax;
            casa = GRAMA;
            break;
        case FOGO:
            aplicarDano(robo, cfg.danoFogo);
            break;
        case PORTAL:   // perola do End: teletransporta de volta ao inicio da fase
            posicionarNoInicio(robo);
            break;
        case TEIA:
            robo.turnosPreso = cfg.turnosTeia;
            break;
        case ALAVANCA:  // abre todas as portas da fase
            casa = ALAVANCA_PUXADA;
            for(int i = 0; i < LINHAS; i++)
                for(int j = 0; j < COLUNAS; j++)
                    if(fase.mapa[i][j] == PORTA) fase.mapa[i][j] = PORTA_ABERTA;
            break;
        case SAIDA:
            return true;
    }
    return false;
}

void aplicarCampos(Robo &robo, const Fase &fase, const Config &cfg){
    // Cada campo cujo raio cobre o robo retira energia (campos sobrepostos somam)
    for(int k = 0; k < fase.numCampos; k++){
        if(abs(robo.linha - fase.campos[k].linha) <= cfg.raioCampo &&
           abs(robo.coluna - fase.campos[k].coluna) <= cfg.raioCampo){
            aplicarDano(robo, cfg.danoCampo);
        }
    }
}

// ---------------- Teia ----------------

void romperTeia(Fase &fase, int linha, int coluna, double agora){
    if(fase.mapa[linha][coluna] != TEIA || fase.numTeiasRompidas == MAX_TEIAS) return;
    fase.mapa[linha][coluna] = GRAMA;
    fase.teiasRompidas[fase.numTeiasRompidas++] = {linha, coluna, agora};
}

void atualizarTeias(Fase &fase, const Robo &robo, const Config &cfg, double agora){
    int k = 0;
    while(k < fase.numTeiasRompidas){
        TeiaRompida &t = fase.teiasRompidas[k];
        bool tempoEsgotado = agora - t.momento >= cfg.tempoTeia;
        bool roboEmCima = robo.linha == t.linha && robo.coluna == t.coluna;
        if(tempoEsgotado && !roboEmCima){
            fase.mapa[t.linha][t.coluna] = TEIA;
            fase.teiasRompidas[k] = fase.teiasRompidas[--fase.numTeiasRompidas];
        } else {
            k++;
        }
    }
}

// ---------------- Inimigos ----------------

// Inimigos nao entram em paredes, na saida, na celula do robo nem na de outro inimigo.
static bool livreParaInimigo(const Fase &fase, const Robo &robo, int linha, int coluna){
    if(celulaBloqueada(fase.mapa, linha, coluna)) return false;
    if(fase.mapa[linha][coluna] == SAIDA) return false;
    if(linha == robo.linha && coluna == robo.coluna) return false;
    for(int k = 0; k < fase.numPatrulheiros; k++)
        if(fase.patrulheiros[k].linha == linha && fase.patrulheiros[k].coluna == coluna) return false;
    for(int k = 0; k < fase.numPerseguidores; k++)
        if(fase.perseguidores[k].linha == linha && fase.perseguidores[k].coluna == coluna) return false;
    return true;
}

void moverPatrulheiro(Patrulheiro &patrulheiro, const Robo &robo, const Fase &fase){
    int movimentos[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int possiveis[4];
    int numPossiveis = 0;
    int volta = -1;

    for(int i = 0; i < 4; i++){
        int dl = movimentos[i][0];
        int dc = movimentos[i][1];
        if(!livreParaInimigo(fase, robo, patrulheiro.linha + dl, patrulheiro.coluna + dc)) continue;

        // Evita voltar pelo caminho de onde veio
        if(dl == -patrulheiro.ultimaMovimentacaoLinha && dc == -patrulheiro.ultimaMovimentacaoColuna){
            volta = i;
            continue;
        }
        possiveis[numPossiveis++] = i;
    }

    int escolhido;
    if(numPossiveis > 0) escolhido = possiveis[GetRandomValue(0, numPossiveis - 1)];
    else if(volta != -1) escolhido = volta;  // beco sem saida: inverte a direcao
    else return;                              // cercado: fica parado

    patrulheiro.linha += movimentos[escolhido][0];
    patrulheiro.coluna += movimentos[escolhido][1];
    patrulheiro.ultimaMovimentacaoLinha = movimentos[escolhido][0];
    patrulheiro.ultimaMovimentacaoColuna = movimentos[escolhido][1];
}

// Sempre persegue o robo: da um passo pelo menor caminho (busca em largura, sem atravessar paredes).
void moverPerseguidor(Perseguidor &perseguidor, const Robo &robo, const Fase &fase){
    Posicao posicaoAtual = {perseguidor.linha, perseguidor.coluna};
    Posicao posicaoAlvo = {robo.linha, robo.coluna};
    Posicao novaPosicao = analisa_melhor_posicao(fase.mapa, posicaoAtual, posicaoAlvo);
    perseguidor.linha = novaPosicao.linha;
    perseguidor.coluna = novaPosicao.coluna;
}

void atualizarInimigos(Fase &fase, const Robo &robo, const Config &cfg){
    for(int k = 0; k < fase.numPatrulheiros; k++) moverPatrulheiro(fase.patrulheiros[k], robo, fase);
    for(int k = 0; k < fase.numPerseguidores; k++) moverPerseguidor(fase.perseguidores[k], robo, fase);
}

// ---------------- Sentinela ----------------

// Verifica se o robo esta na mesma linha/coluna, dentro do alcance e sem
// bloqueio entre os dois. Se sim, devolve a direcao do disparo.
static bool detectarRobo(const Sentinela &s, const Robo &robo, const Fase &fase, const Config &cfg,
                         int &dl, int &dc){
    if(s.linha != robo.linha && s.coluna != robo.coluna) return false;

    int distancia = abs(s.linha - robo.linha) + abs(s.coluna - robo.coluna);
    if(distancia == 0 || distancia > cfg.alcanceSentinela) return false;

    dl = (robo.linha > s.linha) - (robo.linha < s.linha);
    dc = (robo.coluna > s.coluna) - (robo.coluna < s.coluna);
    for(int passo = 1; passo < distancia; passo++){
        if(celulaBloqueada(fase.mapa, s.linha + dl * passo, s.coluna + dc * passo)) return false;
    }
    return true;
}

static bool flechaAtingiu(Flecha &f, Robo &robo, const Config &cfg){
    if(f.linha != robo.linha || f.coluna != robo.coluna) return false;
    aplicarDano(robo, cfg.danoFlecha);
    f.ativa = false;
    return true;
}

static void moverFlecha(Flecha &f, Robo &robo, const Fase &fase, const Config &cfg){
    if(flechaAtingiu(f, robo, cfg)) return;  // robo andou para cima da flecha
    for(int passo = 0; passo < cfg.velocidadeFlecha; passo++){
        int novaLinha = f.linha + f.dl;
        int novaColuna = f.coluna + f.dc;
        if(celulaBloqueada(fase.mapa, novaLinha, novaColuna)){
            f.ativa = false;
            return;
        }
        f.linha = novaLinha;
        f.coluna = novaColuna;
        if(flechaAtingiu(f, robo, cfg)) return;
    }
}

void atualizarSentinelas(Fase &fase, Robo &robo, const Config &cfg){
    for(int k = 0; k < fase.numSentinelas; k++){
        Sentinela &s = fase.sentinelas[k];

        if(s.flecha.ativa) moverFlecha(s.flecha, robo, fase, cfg);
        if(s.recarga > 0) s.recarga--;

        int dl, dc;
        if(s.flecha.ativa || s.recarga > 0 || !detectarRobo(s, robo, fase, cfg, dl, dc)) continue;

        // Dispara: a flecha nasce na celula vizinha, na direcao do robo
        s.olharL = dl;
        s.olharC = dc;
        s.recarga = cfg.recargaSentinela;
        s.flecha = {s.linha + dl, s.coluna + dc, dl, dc, true};
        flechaAtingiu(s.flecha, robo, cfg);
    }
}

// ---------------- Colisoes ----------------

bool emContato(int linhaA, int colunaA, int linhaB, int colunaB){
    return abs(linhaA - linhaB) + abs(colunaA - colunaB) <= 1;
}

void verificarColisoes(Robo &robo, const Fase &fase, const Config &cfg){
    for(int k = 0; k < fase.numPatrulheiros; k++){
        const Patrulheiro &p = fase.patrulheiros[k];
        if(emContato(robo.linha, robo.coluna, p.linha, p.coluna)) aplicarDano(robo, cfg.danoPatrulheiro);
    }
    for(int k = 0; k < fase.numPerseguidores; k++){
        const Perseguidor &p = fase.perseguidores[k];
        if(emContato(robo.linha, robo.coluna, p.linha, p.coluna)) aplicarDano(robo, cfg.danoPerseguidor);
    }
}
