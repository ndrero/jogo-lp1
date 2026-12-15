#include "desenho.h"
#include "arquivos.h"
#include <string>

using namespace std;

void carregarTexturas(Texturas &tex){
    for(int i = 0; i < NUM_TIPOS; i++) tex.celulas[i] = {};
    tex.celulas[GRAMA]       = LoadTexture("blocks/dirt.png");
    tex.celulas[PAREDE]      = LoadTexture("blocks/cracked_stone_bricks.png");
    tex.celulas[CAMPO]       = LoadTexture("blocks/skeleton.png");
    tex.celulas[ESTACAO]     = LoadTexture("blocks/carrot.png");
    tex.celulas[SAIDA]       = LoadTexture("blocks/nether_portal.png");
    tex.celulas[PORTAL]      = LoadTexture("blocks/ender_pearl.png");
    tex.celulas[FOGO]        = LoadTexture("blocks/fire.png");
    tex.celulas[PATRULHEIRO] = LoadTexture("blocks/zombie.png");
    tex.celulas[TEIA]        = LoadTexture("blocks/web.png");
    tex.celulas[PERSEGUIDOR] = LoadTexture("blocks/creeper.png");
    tex.celulas[GELO]        = LoadTexture("blocks/ice.png");
    tex.celulas[DIAMANTE]    = LoadTexture("blocks/diamond.png");
    tex.celulas[CARVAO]      = LoadTexture("blocks/coal.png");
    tex.celulas[PORTA]       = LoadTexture("blocks/door.png");
    tex.celulas[ALAVANCA]    = LoadTexture("blocks/lever.png");
    tex.celulas[SENTINELA]   = LoadTexture("blocks/enderman.png");
    tex.robo    = LoadTexture("blocks/steve.png");
    tex.coracao = LoadTexture("blocks/heart.png");
}

void descarregarTexturas(Texturas &tex){
    for(int i = 0; i < NUM_TIPOS; i++) if(tex.celulas[i].id != 0) UnloadTexture(tex.celulas[i]);
    UnloadTexture(tex.robo);
    UnloadTexture(tex.coracao);
}

// ---------------- Auxiliares ----------------

static void desenharNaCelula(Texture2D textura, int linha, int coluna, Color tinta){
    Rectangle origem = {0, 0, (float)textura.width, (float)textura.height};
    Rectangle destino = {(float)coluna * TAMANHO, (float)linha * TAMANHO, (float)TAMANHO, (float)TAMANHO};
    DrawTexturePro(textura, origem, destino, {0, 0}, 0.0f, tinta);
}

static void textoCentralizado(const string &texto, int y, int tamanho, Color cor){
    int largura = MeasureText(texto.c_str(), tamanho);
    DrawText(texto.c_str(), (LARGURA_TELA - largura) / 2, y, tamanho, cor);
}

// Quebra o texto em linhas de no maximo 'largura' caracteres (para mensagens de erro).
static string quebrarTexto(const string &texto, size_t largura){
    string resultado, linha, palavra;
    for(size_t i = 0; i <= texto.size(); i++){
        char c = i < texto.size() ? texto[i] : ' ';
        if(c != ' ' && c != '\n'){ palavra += c; continue; }
        if(!linha.empty() && linha.size() + 1 + palavra.size() > largura){
            resultado += linha + "\n";
            linha.clear();
        }
        if(!palavra.empty()) linha += (linha.empty() ? "" : " ") + palavra;
        palavra.clear();
        if(c == '\n'){ resultado += linha + "\n"; linha.clear(); }
    }
    return resultado + linha;
}

static void desenharFundoMenu(const Texturas &tex){
    for(int i = 0; i < ALTURA_TELA / TAMANHO + 1; i++)
        for(int j = 0; j < COLUNAS; j++)
            desenharNaCelula(tex.celulas[GRAMA], i, j, WHITE);
    DrawRectangle(0, 0, LARGURA_TELA, ALTURA_TELA, Fade(BLACK, 0.65f));
}

static void desenharPainel(){
    DrawRectangle(0, 0, LARGURA_TELA, LINHAS * TAMANHO, Fade(BLACK, 0.65f));
}

// ---------------- Cenario e personagens ----------------

static void desenharMapa(const Fase &fase, const Texturas &tex){
    for(int i = 0; i < LINHAS; i++){
        for(int j = 0; j < COLUNAS; j++){
            int tipo = fase.mapa[i][j];
            desenharNaCelula(tex.celulas[GRAMA], i, j, WHITE);
            if(tipo == PORTA_ABERTA){
                // porta aberta: so a folha encostada na lateral, translucida
                Texture2D porta = tex.celulas[PORTA];
                Rectangle origem = {0, 0, porta.width / 4.0f, (float)porta.height};
                Rectangle destino = {(float)j * TAMANHO, (float)i * TAMANHO, TAMANHO / 4.0f, (float)TAMANHO};
                DrawTexturePro(porta, origem, destino, {0, 0}, 0.0f, Fade(WHITE, 0.8f));
            } else if(tipo == ALAVANCA_PUXADA){
                // alavanca puxada: textura espelhada e esverdeada
                Texture2D alavanca = tex.celulas[ALAVANCA];
                Rectangle origem = {0, 0, -(float)alavanca.width, (float)alavanca.height};
                Rectangle destino = {(float)j * TAMANHO, (float)i * TAMANHO, (float)TAMANHO, (float)TAMANHO};
                DrawTexturePro(alavanca, origem, destino, {0, 0}, 0.0f, (Color){150, 255, 150, 255});
            } else if(tipo != GRAMA && tex.celulas[tipo].id != 0){
                desenharNaCelula(tex.celulas[tipo], i, j, WHITE);
            }
        }
    }
}

static void desenharCampos(const Fase &fase, const Config &cfg){
    for(int k = 0; k < fase.numCampos; k++){
        const Campo &c = fase.campos[k];
        for(int i = c.linha - cfg.raioCampo; i <= c.linha + cfg.raioCampo; i++){
            for(int j = c.coluna - cfg.raioCampo; j <= c.coluna + cfg.raioCampo; j++){
                if(i < 0 || j < 0 || i >= LINHAS || j >= COLUNAS || fase.mapa[i][j] == PAREDE) continue;
                DrawRectangle(j * TAMANHO, i * TAMANHO, TAMANHO, TAMANHO, Fade(RED, 0.35f));
            }
        }
    }
}

// Teias rompidas aparecem translucidas, com uma barra mostrando a regeneracao.
static void desenharTeiasRompidas(const Fase &fase, const Config &cfg, const Texturas &tex){
    double agora = GetTime();
    for(int k = 0; k < fase.numTeiasRompidas; k++){
        const TeiaRompida &t = fase.teiasRompidas[k];
        float progresso = (float)((agora - t.momento) / cfg.tempoTeia);
        if(progresso > 1) progresso = 1;
        desenharNaCelula(tex.celulas[TEIA], t.linha, t.coluna, Fade(WHITE, 0.15f + 0.35f * progresso));
        DrawRectangle(t.coluna * TAMANHO + 2, t.linha * TAMANHO + TAMANHO - 4,
                      (int)((TAMANHO - 4) * progresso), 3, LIGHTGRAY);
    }
}

static void desenharSentinelas(const Fase &fase, const Texturas &tex){
    for(int k = 0; k < fase.numSentinelas; k++){
        const Sentinela &s = fase.sentinelas[k];
        desenharNaCelula(tex.celulas[SENTINELA], s.linha, s.coluna, WHITE);
        // indicador de recarga no canto: laranja = recarregando, vermelho = pronta
        DrawCircle(s.coluna * TAMANHO + TAMANHO - 6, s.linha * TAMANHO + 6, 4, s.recarga > 0 ? ORANGE : RED);

        if(s.flecha.ativa){
            const Flecha &f = s.flecha;
            float fx = f.coluna * TAMANHO + TAMANHO / 2.0f;
            float fy = f.linha * TAMANHO + TAMANHO / 2.0f;
            Vector2 ponta = {fx + f.dc * 9.0f, fy + f.dl * 9.0f};
            Vector2 cauda = {fx - f.dc * 9.0f, fy - f.dl * 9.0f};
            DrawLineEx(cauda, ponta, 3, BROWN);
            DrawCircleV(ponta, 3, LIGHTGRAY);
        }
    }
}

static void desenharInimigos(const Fase &fase, const Texturas &tex){
    for(int k = 0; k < fase.numPatrulheiros; k++){
        const Patrulheiro &p = fase.patrulheiros[k];
        desenharNaCelula(tex.celulas[PATRULHEIRO], p.linha, p.coluna, WHITE);
    }
    for(int k = 0; k < fase.numPerseguidores; k++){
        const Perseguidor &p = fase.perseguidores[k];
        desenharNaCelula(tex.celulas[PERSEGUIDOR], p.linha, p.coluna, WHITE);
    }
}

static void desenharHUD(const Jogo &jogo, const Texturas &tex){
    const Robo &robo = jogo.robo;
    int y = LINHAS * TAMANHO;
    DrawRectangle(0, y, LARGURA_TELA, ALTURA_HUD, RAYWHITE);

    Rectangle origem = {0, 0, (float)tex.coracao.width, (float)tex.coracao.height};
    for(int i = 0; i < robo.vidas; i++){
        Rectangle destino = {(float)(10 + i * 28), (float)(y + 4), 24, 24};
        DrawTexturePro(tex.coracao, origem, destino, {0, 0}, 0.0f, WHITE);
    }

    DrawText(TextFormat("Jogador: %s", jogo.jogador.nome), 160, y + 8, 18, DARKGRAY);
    const char *fase = TextFormat("Fase %d/%d", jogo.numeroFase, TOTAL_FASES);
    DrawText(fase, LARGURA_TELA - MeasureText(fase, 20) - 10, y + 6, 20, BLACK);

    int energia = robo.energia < 0 ? 0 : robo.energia;
    int largura = 300 * energia / jogo.cfg.energiaMax;
    DrawText(TextFormat("Energia: %d", energia), 10, y + 34, 18, BLACK);
    DrawRectangle(145, y + 33, 300, 20, LIGHTGRAY);
    DrawRectangle(145, y + 33, largura, 20, energia > jogo.cfg.energiaMax / 4 ? GREEN : RED);
    DrawRectangleLines(145, y + 33, 300, 20, BLACK);
    DrawText(TextFormat("Pontos: %d", robo.pontos), 465, y + 34, 18, BLACK);
    if(robo.turnosPreso > 0) DrawText(TextFormat("PRESO (%d)", robo.turnosPreso), 620, y + 34, 18, MAROON);
}

static void desenharCenario(const Jogo &jogo, const Texturas &tex){
    desenharMapa(jogo.fase, tex);
    desenharCampos(jogo.fase, jogo.cfg);
    desenharTeiasRompidas(jogo.fase, jogo.cfg, tex);
    desenharSentinelas(jogo.fase, tex);
    desenharInimigos(jogo.fase, tex);
    desenharNaCelula(tex.robo, jogo.robo.linha, jogo.robo.coluna, WHITE);
    desenharHUD(jogo, tex);
}

// ---------------- Telas ----------------

static void telaRegras(const Jogo &jogo, const Texturas &tex){
    desenharFundoMenu(tex);
    DrawText("RoboLab: Desafio de Sobrevivencia", 20, 20, 28, YELLOW);
    DrawText(jogo.textoRegras.c_str(), 20, 65, 18, WHITE);
    DrawText("Pressione ENTER para continuar", 20, ALTURA_TELA - 40, 22, YELLOW);
}

static void telaNome(const Jogo &jogo, const Texturas &tex){
    desenharFundoMenu(tex);
    textoCentralizado("Identificacao do jogador", 220, 32, YELLOW);
    textoCentralizado("Digite seu nome (ja cadastrado ou novo):", 290, 20, WHITE);

    DrawRectangle(125, 330, 500, 44, RAYWHITE);
    DrawRectangleLines(125, 330, 500, 44, YELLOW);
    bool cursor = ((int)(GetTime() * 2)) % 2 == 0;
    DrawText(TextFormat("%s%s", jogo.nomeDigitado, cursor ? "_" : ""), 135, 340, 24, BLACK);

    if(!jogo.avisoNome.empty()) textoCentralizado(jogo.avisoNome, 390, 20, RED);
    textoCentralizado("ENTER confirma  -  ESC sai", 440, 20, LIGHTGRAY);
    textoCentralizado("Nomes sao comparados sem diferenciar maiusculas/minusculas", 480, 16, GRAY);
}

static void telaIntroFase(const Jogo &jogo){
    desenharPainel();
    if(jogo.numeroFase == 1 && !jogo.boasVindas.empty()) textoCentralizado(jogo.boasVindas, 60, 22, GREEN);
    textoCentralizado(TextFormat("FASE %d", jogo.numeroFase), 110, 44, YELLOW);
    DrawText(jogo.textoFase[jogo.numeroFase].c_str(), 40, 190, 20, WHITE);
    textoCentralizado("Pressione ENTER para jogar", LINHAS * TAMANHO - 60, 24, YELLOW);
}

static void telaVidaPerdida(const Jogo &jogo){
    desenharPainel();
    textoCentralizado("SUA ENERGIA ACABOU!", 300, 40, ORANGE);
    textoCentralizado(TextFormat("Um coracao foi usado. Coracoes restantes: %d", jogo.robo.vidas), 360, 24, WHITE);
    textoCentralizado("A fase sera reiniciada com energia cheia.", 400, 20, LIGHTGRAY);
    textoCentralizado("Pressione ENTER para continuar", 460, 22, YELLOW);
}

static void telaFim(const Jogo &jogo){
    desenharPainel();
    if(jogo.venceu) textoCentralizado("VOCE VENCEU!", 280, 48, YELLOW);
    else textoCentralizado("VOCE PERDEU!", 280, 48, RED);
    textoCentralizado(TextFormat("Pontuacao: %d   Fases concluidas: %d", jogo.robo.pontos, jogo.fasesConcluidas),
                      350, 22, WHITE);
    textoCentralizado("Resultado salvo em estatisticas.dat", 390, 18, LIGHTGRAY);
    textoCentralizado("Pressione ENTER para ver as estatisticas", 440, 22, YELLOW);
}

static void linhaTabela(int y, const char *pos, const char *nome, const char *partidas, const char *vitorias,
                        const char *derrotas, const char *recorde, const char *fases, Color cor){
    DrawText(pos, 30, y, 18, cor);
    DrawText(nome, 70, y, 18, cor);
    DrawText(partidas, 330, y, 18, cor);
    DrawText(vitorias, 420, y, 18, cor);
    DrawText(derrotas, 500, y, 18, cor);
    DrawText(recorde, 585, y, 18, cor);
    DrawText(fases, 680, y, 18, cor);
}

static void telaEstatisticas(const Jogo &jogo, const Texturas &tex){
    desenharFundoMenu(tex);
    const Estatistica &eu = jogo.jogador;
    DrawText(TextFormat("Jogador: %s", eu.nome), 30, 20, 24, YELLOW);
    DrawText(TextFormat("Partidas: %d   Vitorias: %d   Derrotas: %d   Recorde: %d   Fases: %d",
                        eu.partidasJogadas, eu.vitorias, eu.derrotas, eu.maiorPontuacao, eu.fasesConcluidas),
             30, 55, 18, WHITE);

    const Estatistica *lista = jogo.mostrarLista ? jogo.registros : jogo.ranking;
    DrawText(jogo.mostrarLista ? "TODOS OS REGISTROS (ordem de cadastro)" : "RANKING - MAIOR PONTUACAO",
             30, 100, 22, GOLD);

    int y = 140;
    linhaTabela(y, "#", "Nome", "Partidas", "Vitorias", "Derrotas", "Recorde", "Fases", LIGHTGRAY);
    y += 28;
    const int maxLinhas = 24;
    for(int i = 0; i < jogo.numRegistros && i < maxLinhas; i++, y += 24){
        const Estatistica &e = lista[i];
        Color cor = nomesIguais(e.nome, eu.nome) ? GREEN : WHITE;
        linhaTabela(y, TextFormat("%d", i + 1), e.nome, TextFormat("%d", e.partidasJogadas),
                    TextFormat("%d", e.vitorias), TextFormat("%d", e.derrotas),
                    TextFormat("%d", e.maiorPontuacao), TextFormat("%d", e.fasesConcluidas), cor);
    }
    if(jogo.numRegistros > maxLinhas)
        DrawText(TextFormat("... e mais %d (lista completa no terminal)", jogo.numRegistros - maxLinhas), 30, y, 18, GRAY);

    DrawText("ENTER: jogar de novo    L: alternar ranking/lista    N: trocar jogador    ESC: sair",
             30, ALTURA_TELA - 35, 17, YELLOW);
}

static void telaErro(const Jogo &jogo, const Texturas &tex){
    desenharFundoMenu(tex);
    textoCentralizado("ERRO DE CARREGAMENTO", 200, 36, RED);
    DrawText(quebrarTexto(jogo.erro, 60).c_str(), 40, 280, 20, WHITE);
    textoCentralizado("Corrija o arquivo e execute novamente. ESC para sair.", 600, 20, YELLOW);
}

void desenharJogo(const Jogo &jogo, const Texturas &tex){
    switch(jogo.tela){
        case TELA_REGRAS:       telaRegras(jogo, tex); break;
        case TELA_NOME:         telaNome(jogo, tex); break;
        case TELA_ERRO:         telaErro(jogo, tex); break;
        case TELA_ESTATISTICAS: telaEstatisticas(jogo, tex); break;
        case TELA_JOGANDO:      desenharCenario(jogo, tex); break;
        case TELA_INTRO_FASE:   desenharCenario(jogo, tex); telaIntroFase(jogo); break;
        case TELA_VIDA_PERDIDA: desenharCenario(jogo, tex); telaVidaPerdida(jogo); break;
        case TELA_FIM:          desenharCenario(jogo, tex); telaFim(jogo); break;
    }
}
