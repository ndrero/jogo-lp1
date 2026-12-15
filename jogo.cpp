#include "jogo.h"
#include "arquivos.h"
#include "obstaculos.h"
#include "robo.h"
#include "raylib.h"
#include <cstring>
#include <iostream>

using namespace std;

static void mostrarErro(Jogo &jogo, const string &mensagem){
    jogo.erro = mensagem;
    jogo.tela = TELA_ERRO;
    cerr << "ERRO: " << mensagem << "\n";
}

static void limparNomeDigitado(Jogo &jogo){
    jogo.nomeDigitado[0] = '\0';
    jogo.tamanhoNome = 0;
    jogo.avisoNome.clear();
}

static void irParaTelaNome(Jogo &jogo){
    limparNomeDigitado(jogo);
    while(GetCharPressed() > 0){}  // descarta a tecla que trocou de tela
    jogo.tela = TELA_NOME;
}

void iniciarJogo(Jogo &jogo){
    jogo.tela = TELA_REGRAS;
    jogo.partidaEmAndamento = false;
    jogo.numRegistros = 0;
    jogo.mostrarLista = false;
    limparNomeDigitado(jogo);

    // 1. Regras e configuracao
    string erro;
    if(!lerRegras(ARQUIVO_REGRAS, jogo.cfg, jogo.textoRegras, erro)){
        mostrarErro(jogo, erro);
        return;
    }

    // Valida todas as fases antes de comecar, para avisar erros cedo
    static Fase teste;
    for(int n = 1; n <= TOTAL_FASES; n++){
        if(!carregarFase(caminhoFase(n), teste, erro)){
            mostrarErro(jogo, erro);
            return;
        }
        jogo.textoFase[n] = lerTexto(caminhoRegrasFase(n));
    }

    if(!garantirArquivoEstatisticas(ARQUIVO_ESTATISTICAS)){
        mostrarErro(jogo, string("Nao foi possivel criar ") + ARQUIVO_ESTATISTICAS);
    }
}

// ---------------- Fluxo da partida ----------------

static void prepararFase(Jogo &jogo, int numero){
    string erro;
    if(!carregarFase(caminhoFase(numero), jogo.fase, erro)){
        mostrarErro(jogo, erro);
        return;
    }
    jogo.numeroFase = numero;
    posicionarNoInicio(jogo.robo);
    jogo.pontosInicioFase = jogo.robo.pontos;
    jogo.tela = TELA_INTRO_FASE;
}

static void iniciarPartida(Jogo &jogo){
    iniciarRobo(jogo.robo, jogo.cfg);
    jogo.fasesConcluidas = 0;
    jogo.venceu = false;
    jogo.partidaEmAndamento = true;
    prepararFase(jogo, 1);
}

static void carregarRegistros(Jogo &jogo){
    jogo.numRegistros = listarJogadores(ARQUIVO_ESTATISTICAS, jogo.registros, MAX_JOGADORES);
    for(int i = 0; i < jogo.numRegistros; i++) jogo.ranking[i] = jogo.registros[i];
    ordenarRanking(jogo.ranking, jogo.numRegistros);

    imprimirRegistros(jogo.registros, jogo.numRegistros, "Jogadores cadastrados");
    imprimirRegistros(jogo.ranking, jogo.numRegistros, "Ranking (maior pontuacao)");
}

static void registrarResultado(Jogo &jogo, bool vitoria){
    jogo.partidaEmAndamento = false;
    if(!atualizarEstatisticas(ARQUIVO_ESTATISTICAS, jogo.jogador.nome, vitoria, jogo.robo.pontos,
                              jogo.fasesConcluidas, jogo.jogador)){
        cerr << "ERRO: nao foi possivel atualizar " << ARQUIVO_ESTATISTICAS << "\n";
    }
}

static void finalizarPartida(Jogo &jogo, bool vitoria){
    jogo.venceu = vitoria;
    registrarResultado(jogo, vitoria);
    carregarRegistros(jogo);
    jogo.tela = TELA_FIM;
}

void registrarPartidaInterrompida(Jogo &jogo){
    if(!jogo.partidaEmAndamento) return;
    registrarResultado(jogo, false);
    cout << "Partida interrompida: registrada como derrota de " << jogo.jogador.nome
         << " (" << jogo.robo.pontos << " pontos, " << jogo.fasesConcluidas << " fases).\n";
}

static void concluirFase(Jogo &jogo){
    jogo.fasesConcluidas++;
    jogo.robo.pontos += jogo.cfg.bonusFase;
    if(jogo.numeroFase == TOTAL_FASES) finalizarPartida(jogo, true);
    else prepararFase(jogo, jogo.numeroFase + 1);
}

// Coracoes sao reservas de energia: com energia zerada, gasta um coracao e
// reinicia a fase com energia cheia. Sem coracoes, a partida termina.
static void perderVida(Jogo &jogo){
    if(jogo.robo.vidas <= 0){
        finalizarPartida(jogo, false);
        return;
    }
    jogo.robo.vidas--;
    jogo.tela = TELA_VIDA_PERDIDA;
}

// Reinicia a fase atual: mapa recarregado, energia cheia e pontos da fase descartados.
static void reiniciarFase(Jogo &jogo){
    jogo.robo.energia = jogo.cfg.energiaMax;
    jogo.robo.pontos = jogo.pontosInicioFase;
    prepararFase(jogo, jogo.numeroFase);
    if(jogo.tela == TELA_INTRO_FASE) jogo.tela = TELA_JOGANDO;
}

// Um comando do jogador = um turno: robo, obstaculos, inimigos e colisoes.
static void processarTurno(Jogo &jogo, int dl, int dc){
    Robo &robo = jogo.robo;
    Fase &fase = jogo.fase;
    bool moveu = false;

    if(robo.turnosPreso > 0){
        robo.turnosPreso--;
        if(robo.turnosPreso == 0) romperTeia(fase, robo.linha, robo.coluna, GetTime());
    } else if(moverRobo(robo, fase, dl, dc)){
        moveu = true;
        if(fase.mapa[robo.linha][robo.coluna] == GELO) deslizarNoGelo(robo, fase, dl, dc, jogo.cfg.deslizeGelo);
    }

    if(moveu && aplicarObstaculos(robo, fase, jogo.cfg)){
        concluirFase(jogo);
        return;
    }

    atualizarInimigos(fase, robo, jogo.cfg);
    atualizarSentinelas(fase, robo, jogo.cfg);
    verificarColisoes(robo, fase, jogo.cfg);
    aplicarCampos(robo, fase, jogo.cfg);

    if(robo.energia <= 0) perderVida(jogo);
}

// ---------------- Entrada por tela ----------------

static void confirmarNome(Jogo &jogo){
    string erro;
    if(!nomeValido(jogo.nomeDigitado, erro)){
        jogo.avisoNome = erro;
        return;
    }

    if(buscarJogador(ARQUIVO_ESTATISTICAS, jogo.nomeDigitado, jogo.jogador) != -1){
        jogo.boasVindas = string("Bem-vindo de volta, ") + jogo.jogador.nome + "!";
    } else if(cadastrarJogador(ARQUIVO_ESTATISTICAS, jogo.nomeDigitado, jogo.jogador)){
        jogo.boasVindas = string("Jogador cadastrado: ") + jogo.jogador.nome;
    } else {
        jogo.avisoNome = string("Erro ao gravar ") + ARQUIVO_ESTATISTICAS;
        return;
    }
    iniciarPartida(jogo);
}

static void lerTeclasNome(Jogo &jogo){
    int c = GetCharPressed();
    while(c > 0){
        if(c >= 32 && c <= 126 && jogo.tamanhoNome < TAM_NOME - 1){
            jogo.nomeDigitado[jogo.tamanhoNome++] = (char)c;
            jogo.nomeDigitado[jogo.tamanhoNome] = '\0';
            jogo.avisoNome.clear();
        }
        c = GetCharPressed();
    }
    if(IsKeyPressed(KEY_BACKSPACE) && jogo.tamanhoNome > 0){
        jogo.nomeDigitado[--jogo.tamanhoNome] = '\0';
    }
    if(IsKeyPressed(KEY_ENTER)) confirmarNome(jogo);
}

static bool confirmou(){
    return IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE);
}

static void lerMovimento(Jogo &jogo){
    int dl = 0, dc = 0;
    if(IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) dl = -1;
    else if(IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) dl = 1;
    else if(IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) dc = -1;
    else if(IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) dc = 1;

    if(dl != 0 || dc != 0) processarTurno(jogo, dl, dc);
}

void atualizarJogo(Jogo &jogo){
    switch(jogo.tela){
        case TELA_REGRAS:
            if(confirmou()) irParaTelaNome(jogo);
            break;
        case TELA_NOME:
            lerTeclasNome(jogo);
            break;
        case TELA_INTRO_FASE:
            if(confirmou()) jogo.tela = TELA_JOGANDO;
            break;
        case TELA_JOGANDO:
            atualizarTeias(jogo.fase, jogo.robo, jogo.cfg, GetTime());
            lerMovimento(jogo);
            break;
        case TELA_VIDA_PERDIDA:
            if(confirmou()) reiniciarFase(jogo);
            break;
        case TELA_FIM:
            if(confirmou()) jogo.tela = TELA_ESTATISTICAS;
            break;
        case TELA_ESTATISTICAS:
            if(IsKeyPressed(KEY_L)) jogo.mostrarLista = !jogo.mostrarLista;
            if(IsKeyPressed(KEY_ENTER)) iniciarPartida(jogo);
            if(IsKeyPressed(KEY_N)) irParaTelaNome(jogo);
            break;
        case TELA_ERRO:
            break;
    }
}
