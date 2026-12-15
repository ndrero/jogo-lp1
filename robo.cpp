#include "robo.h"
#include "bfs.h"

void iniciarRobo(Robo &robo, const Config &cfg){
    robo.energia = cfg.energiaMax;
    robo.vidas = cfg.vidasIniciais;
    robo.pontos = 0;
    posicionarNoInicio(robo);
}

void posicionarNoInicio(Robo &robo){
    robo.linha = LINHA_INICIAL;
    robo.coluna = COLUNA_INICIAL;
    robo.turnosPreso = 0;
}

static bool inimigoNaCelula(const Fase &fase, int linha, int coluna){
    for(int k = 0; k < fase.numPatrulheiros; k++)
        if(fase.patrulheiros[k].linha == linha && fase.patrulheiros[k].coluna == coluna) return true;
    for(int k = 0; k < fase.numPerseguidores; k++)
        if(fase.perseguidores[k].linha == linha && fase.perseguidores[k].coluna == coluna) return true;
    return false;
}

bool moverRobo(Robo &robo, const Fase &fase, int dl, int dc){
    int novaLinha = robo.linha + dl;
    int novaColuna = robo.coluna + dc;
    if(celulaBloqueada(fase.mapa, novaLinha, novaColuna)) return false;
    if(inimigoNaCelula(fase, novaLinha, novaColuna)) return false;

    robo.linha = novaLinha;
    robo.coluna = novaColuna;
    return true;
}

void deslizarNoGelo(Robo &robo, const Fase &fase, int dl, int dc, int casas){
    for(int i = 0; i < casas; i++){
        if(!moverRobo(robo, fase, dl, dc)) return;
    }
}

void aplicarDano(Robo &robo, int dano){
    robo.energia -= dano;
    if(robo.energia < 0) robo.energia = 0;
}
