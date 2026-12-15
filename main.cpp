# include <string>
# include <iostream>
# include "raylib.h"
#include <fstream>
#include <vector>
#include "tipos.h"
#include "bfs.h"
using namespace std;

int mapa[LINHAS][COLUNAS];

string exibirRegras(const string &a){
    string linhas;
    ifstream arquivo(a);

    if(!arquivo.is_open()){
        cout << ("Nao foi possivel abrir " + a);
        return linhas;
    }

    string linha; 
    while (getline(arquivo, linha)){
        linhas += linha + "\n\n";

    }
    return linhas;
}

bool carregarFase(string nome, Campo campos[], Patrulheiro patrulheiros[], Perseguidor perseguidores[], 
    int &numeroCampos, int &numeroPatrulheiros, int& numeroPerseguidores){
    ifstream arquivo(nome);
    if(!arquivo.is_open()){
        cout << "Nao foi possivel abrir " << nome << "\n";
        return false;
    }
    numeroCampos = 0;
    numeroPatrulheiros = 0;
    numeroPerseguidores = 0;
    for(int i=0; i < LINHAS; i++){
        for(int j=0; j < COLUNAS; j++){
            arquivo >> mapa[i][j];
            
            if(mapa[i][j] == CAMPO && numeroCampos < MAX_CAMPOS){
                campos[numeroCampos] = {i, j};
                numeroCampos++;
            }

            if(mapa[i][j] == PATRULHEIRO && numeroPatrulheiros < MAX_CAMPOS){
                patrulheiros[numeroPatrulheiros] = {i, j};
                mapa[i][j] = GRAMA;
                numeroPatrulheiros++;
            }

            if(mapa[i][j] == PERSEGUIDOR && numeroPerseguidores < MAX_PERSEGUIDORES){
                perseguidores[numeroPerseguidores] = {i, j};
                mapa[i][j] = GRAMA;
                numeroPerseguidores++;
            }
        }
    }

    return true;
}

void desenharMapa(Texture2D texturas[]){
    for(int i = 0; i < LINHAS; i++){
        for(int j = 0; j < COLUNAS; j++){
            int tipo = mapa[i][j];

            Texture2D tex = texturas[tipo];
            Rectangle origem = {0, 0, (float)tex.width, (float)tex.height};
            Rectangle destino = {(float)j * TAMANHO, (float)i * TAMANHO, TAMANHO, TAMANHO};
            DrawTexturePro(tex, origem, destino, (Vector2){0, 0}, 0.0f, WHITE);

        } 
    }
}

void desenharVidas(Texture2D coracao, int vidas){
    int tamanho = 24;
    int y = LINHAS * TAMANHO + 5;

    Rectangle origem = {0, 0, (float)coracao.width, (float)coracao.height};
    for (int i = 0; i < vidas; i++) {
        Rectangle destino = {(float)(10 + i * (tamanho + 4)), (float)y, (float)tamanho, (float)tamanho};
        DrawTexturePro(coracao, origem, destino, (Vector2){0, 0}, 0.0f, WHITE);
    }
}

void desenharHUD(int energia, int pontos){
    int y = LINHAS * TAMANHO + 30; 
    DrawRectangle(145, y, 300, 20, LIGHTGRAY);
    DrawRectangle(145, y, 300 * energia / 100, 20, GREEN);
    DrawRectangleLines(145, y, 300, 20, BLACK);
    DrawText(TextFormat("Energia: %d%%", energia), 10, y, 20, BLACK);
    DrawText(TextFormat("Pontos: %d", pontos), 470, y, 20, BLACK);
}


void desenharRobo(Texture2D textura, Robo &robo){
    Rectangle origem = {0, 0, (float)textura.width, (float)textura.height};
    Rectangle destino = {(float)robo.coluna * TAMANHO, (float)robo.linha * TAMANHO, TAMANHO, TAMANHO};
    DrawTexturePro(textura, origem, destino, (Vector2){0, 0}, 0.0f, WHITE);
}

void desenharPatrulheiro(Texture2D textura, Patrulheiro &patrulheiro){
    Rectangle origem = {0, 0, (float)textura.width, (float)textura.height};
    Rectangle destino = {(float)patrulheiro.coluna * TAMANHO, (float)patrulheiro.linha * TAMANHO, TAMANHO, TAMANHO};
    DrawTexturePro(textura, origem, destino, (Vector2){0, 0}, 0.0f, WHITE);
}

void desenharPerseguidor(Texture2D textura, Perseguidor &perseguidor){
    Rectangle origem = {0, 0, (float)textura.width, (float)textura.height};
    Rectangle destino = {(float)perseguidor.coluna * TAMANHO, (float)perseguidor.linha * TAMANHO, TAMANHO, TAMANHO};
    DrawTexturePro(textura, origem, destino, (Vector2){0, 0}, 0.0f, WHITE);
}

void drawTextNegrito(const char *texto, int x, int y, int tamanho, Color cor){
    DrawText(texto, x, y, tamanho, cor);
    DrawText(texto, x + 1, y, tamanho, cor);
    DrawText(texto, x, y + 1, tamanho, cor);
}

void desenharCampo(Texture2D textura, Campo &campo){
    int raio = 1;
    for (int i = campo.linha - raio; i <= campo.linha + raio; i++) {
        for (int j = campo.coluna - raio; j <= campo.coluna + raio; j++) {
            if (i < 0 || j < 0 || i >= LINHAS || j >= COLUNAS) continue;
            if (mapa[i][j] == PAREDE) continue;
            DrawRectangle(j * TAMANHO, i * TAMANHO, TAMANHO, TAMANHO, Fade(RED, 0.35f));
        }
    }   

    Rectangle origem = {0, 0, (float)textura.width, (float)textura.height};
    Rectangle destino = {(float)campo.coluna * TAMANHO, (float)campo.linha * TAMANHO, TAMANHO, TAMANHO};
    DrawTexturePro(textura, origem, destino, (Vector2){0, 0}, 0.0f, WHITE);
};

void aplicarEfeito(Robo &steve, int &fase, bool &venceu, Campo campos[], Patrulheiro patrulheiros[],
    Perseguidor perseguidores[],  int &numeroCampos, int &numeroPatrulheiros, int &numeroPerseguidores){
    int casa = mapa[steve.linha][steve.coluna];
    
    if(casa == DIAMANTE){
        steve.pontos = steve.pontos + 10;
        mapa[steve.linha][steve.coluna] = GRAMA;   
    }
    if(casa == CARVAO){
        steve.pontos = steve.pontos + 1;
        mapa[steve.linha][steve.coluna] = GRAMA;   
    }
    if(casa == ESTACAO) {
        steve.energia = 100;
        mapa[steve.linha][steve.coluna] = GRAMA;
    }

    if(casa == PORTAL){
        steve.linha = 1;
        steve.coluna = 1;
    }

    if(casa == FOGO){
        steve.energia -= 10;
    }

    if(casa == TEIA){
        steve.estaPreso = true;
    }

    if(casa == SAIDA) {
        if(fase == TOTAL_FASES){
            venceu = true;
        } else {
            fase++;
            carregarFase(TextFormat("fases/fase%d.txt", fase), campos, patrulheiros, perseguidores,
            numeroCampos, numeroPatrulheiros, numeroPerseguidores);
            steve.linha = 1;
            steve.coluna = 1;
        }
    }
}

void verificarDano(Robo &robo, Campo campo[], bool &perdeu, int numeroCampos){
    int raio = 1;
    for(int k = 0; k < numeroCampos; k++){
        for (int i = campo[k].linha - raio; i <= campo[k].linha + raio; i++) {
            for (int j = campo[k].coluna - raio; j <= campo[k].coluna + raio; j++) {
                if (i < 0 || j < 0 || i >= LINHAS || j >= COLUNAS) continue;
                if (mapa[i][j] == PAREDE) continue;
                if (robo.linha == i && robo.coluna == j) {
                    robo.energia -= 10;
                }
            }
        }
    }
    if(robo.energia <= 0) {
        if(robo.vidas <= 0) {
            perdeu = true; 
            return;
        }
        robo.vidas--;
        robo.energia = 100;
        robo.coluna = 1;
        robo.linha = 1;
    }
}

void moverRobo(Robo &robo, int dl, int dc){
    int novaLinha = robo.linha + dl;
    int novaColuna = robo.coluna+ dc;

    if(novaLinha < 0 || novaColuna < 0 || novaLinha >= LINHAS || 
        novaColuna >= COLUNAS || mapa[novaLinha][novaColuna] == PAREDE) return;

    robo.coluna = novaColuna;
    robo.linha = novaLinha;
}

void moverPatrulheiro(Patrulheiro &patrulheiro){
    int movimentos[4][2] = {{0,1}, {0,-1}, {1,0}, {-1,0}};
    int possiveis[4];
    int numPossiveis = 0;
    int volta = -1;
    for(int i = 0; i < 4; i++){
        int dl = movimentos[i][0];
        int dc = movimentos[i][1];

        int novaLinha = patrulheiro.linha + dl;
        int novaColuna = patrulheiro.coluna + dc;

        if(novaLinha < 0 || novaColuna < 0 || novaLinha >= LINHAS || 
        novaColuna >= COLUNAS || mapa[novaLinha][novaColuna] == PAREDE) continue;

        if(movimentos[i][0] == patrulheiro.ultimaMovimentacaoLinha * -1 &&
             movimentos[i][1] == patrulheiro.ultimaMovimentacaoColuna * -1){
                volta = i;
                continue;
             };

        possiveis[numPossiveis] = i;
        numPossiveis++;
    }
    if (numPossiveis == 0){
        if(volta != -1){
            patrulheiro.linha += movimentos[volta][0];
            patrulheiro.coluna += movimentos[volta][1];

            patrulheiro.ultimaMovimentacaoLinha = movimentos[volta][0];
            patrulheiro.ultimaMovimentacaoColuna = movimentos[volta][1];

        }
        return;
    };

    int sorteado = possiveis[GetRandomValue(0, numPossiveis - 1)];

    patrulheiro.linha += movimentos[sorteado][0];
    patrulheiro.coluna += movimentos[sorteado][1];

    patrulheiro.ultimaMovimentacaoLinha = movimentos[sorteado][0];
    patrulheiro.ultimaMovimentacaoColuna = movimentos[sorteado][1];

    
}

void moverPerseguidor(Perseguidor &perseguidor, Robo steve){
    Posicao posicaoAtual = {perseguidor.linha, perseguidor.coluna};
    Posicao posicaoAlvo = {steve.linha, steve.coluna};
    Posicao novaPosicao = analisa_melhor_posicao(posicaoAtual, posicaoAlvo);
    perseguidor.linha = novaPosicao.linha;
    perseguidor.coluna = novaPosicao.coluna;
}

void mensagemVitoria(){
    DrawRectangle(0, 0, COLUNAS * TAMANHO, LINHAS * TAMANHO, Fade(BLACK, 0.6f));
    string msg = "VOCE VENCEU!";
    int fonte = 40;
    int tamanhoTexto = MeasureText(msg.c_str(), fonte);
    int x = (COLUNAS * TAMANHO - tamanhoTexto) / 2;
    int y = (LINHAS * TAMANHO - fonte) / 2;

    DrawText(msg.c_str(), x, y, fonte, YELLOW);
}

void mensagemDerrota(){
    DrawRectangle(0, 0, COLUNAS * TAMANHO, LINHAS * TAMANHO, Fade(BLACK, 0.6f));
    string msg = "VOCE PERDEU!";
    int fonte = 40;
    int tamanhoTexto = MeasureText(msg.c_str(), fonte);
    int x = (COLUNAS * TAMANHO - tamanhoTexto) / 2;
    int y = (LINHAS * TAMANHO - fonte) / 2;

    DrawText(msg.c_str(), x, y, fonte, RED);
}
void mensagemPego(){
    
}
void mensagemRegras(Texture2D texturas[], string regras){
    for(int i = 0; i < LINHAS + ALTURA_HUD; i++){
        for(int j = 0; j < COLUNAS; j++){
            Texture2D tex = texturas[GRAMA];
            Rectangle origem = {0, 0, (float)tex.width, (float)tex.height};
            Rectangle destino = {(float)j * TAMANHO, (float)i * TAMANHO, TAMANHO, TAMANHO};
            DrawTexturePro(tex, origem, destino, (Vector2){0, 0}, 0.0f, WHITE);
        }
    }
    DrawRectangle(0, 0, COLUNAS * TAMANHO, LINHAS * TAMANHO + ALTURA_HUD, Fade(BLACK, 0.55f));

    DrawText("RoboLab: Desafio de Sobrevivencia", 20, 20, 24, YELLOW);
    DrawText(regras.c_str(), 20, 60, 18, WHITE);
    DrawText("Pressione qualquer tecla para comecar", 20, LINHAS * TAMANHO + 15, 24, YELLOW);
}

int main(){
    int fase = 1;
    string regras = exibirRegras("regras.txt");

    Robo steve = {1, 1, 100, 3, 0};

    Campo campos[MAX_CAMPOS];
    int numeroCampos = 0;

    Patrulheiro patrulheiros[MAX_PATRULHEIROS];
    int numeroPatrulheiros = 0;

    Perseguidor perseguidores[MAX_PERSEGUIDORES];
    int numeroPerseguidores = 0;

    InitWindow(COLUNAS * TAMANHO, LINHAS * TAMANHO + ALTURA_HUD, "Desafio");
    SetTargetFPS(60);

    if(!carregarFase("fases/fase1.txt", campos, patrulheiros, perseguidores,
        numeroCampos, numeroPatrulheiros, numeroPerseguidores)) return 1;

    Texture2D texturas[NUM_TIPOS] = {};
    texturas[PAREDE] = LoadTexture("blocks/cracked_stone_bricks.png");
    texturas[GRAMA]  = LoadTexture("blocks/dirt.png");
    texturas[SAIDA]  = LoadTexture("blocks/nether_portal.png");
    texturas[CAMPO]  = LoadTexture("blocks/skeleton.png");
    texturas[ESTACAO] = LoadTexture("blocks/carrot.png");
    texturas[PORTAL] = LoadTexture("blocks/ender_pearl.png");
    texturas[TEIA] = LoadTexture("blocks/web.png");
    texturas[PATRULHEIRO] = LoadTexture("blocks/zombie.png");
    texturas[FOGO] = LoadTexture("blocks/fire.png");
    texturas[PERSEGUIDOR] = LoadTexture("blocks/creeper.png");
    texturas[GELO] = LoadTexture("blocks/ice.png");
    texturas[DIAMANTE] = LoadTexture("blocks/diamond.png");
    texturas[CARVAO] = LoadTexture("blocks/coal.png");    
    Texture2D texturaRobo = LoadTexture("blocks/steve.png");
    Texture2D texturaCoracao = LoadTexture("blocks/heart.png");

    bool foiPego = false;
    bool venceu = false;
    bool perdeu = false;
    bool mostrandoRegras = true;
    while(!WindowShouldClose()){
        if(mostrandoRegras){
            if(GetKeyPressed() != 0) mostrandoRegras = false;
        } else if(foiPego){
            if(GetKeyPressed() != 0){
                fase = 1;
                carregarFase("fases/fase1.txt", campos, patrulheiros, perseguidores, 
                    numeroCampos, numeroPatrulheiros, numeroPerseguidores);
                steve.energia = 100;
                steve.linha = 1;
                steve.coluna = 1;
                foiPego = false;
            }
        }else if(perdeu){
            if(GetKeyPressed() !=0){
                fase = 1;
                carregarFase("fases/fase1.txt", campos, patrulheiros, perseguidores, numeroCampos, numeroPatrulheiros, numeroPerseguidores);
                steve.energia = 100;
                steve.vidas = 3;
                steve.pontos = 0;
                steve.linha = 1;
                steve.coluna = 1;
                steve.estaPreso = false;
                perdeu = false;
            }
        }
        else if(!venceu && !perdeu){
            int dl = 0, dc = 0;
            if(IsKeyPressed(KEY_DOWN)) dl = 1; 
            if(IsKeyPressed(KEY_UP)) dl = -1;
            if(IsKeyPressed(KEY_LEFT)) dc = -1;
            if(IsKeyPressed(KEY_RIGHT)) dc = 1;
            
            if(dc != 0 || dl != 0){
                if(steve.estaPreso){
                    steve.estaPreso = false;
                    verificarDano(steve, campos, perdeu, numeroCampos);
                } else {
                    moverRobo(steve, dl, dc);
                    if(mapa[steve.linha][steve.coluna] == GELO){
                        moverRobo(steve, dl, dc);
                        moverRobo(steve, dl, dc);
                        moverRobo(steve, dl, dc);
                    }
                    for(int k = 0; k < numeroPatrulheiros; k++) moverPatrulheiro(patrulheiros[k]);
                        for(int k = 0; k < numeroPatrulheiros; k++){
                        if((steve.linha == patrulheiros[k].linha     && steve.coluna == patrulheiros[k].coluna) ||
                           (steve.linha == patrulheiros[k].linha - 1 && steve.coluna == patrulheiros[k].coluna) ||
                           (steve.linha == patrulheiros[k].linha + 1 && steve.coluna == patrulheiros[k].coluna) ||
                           (steve.linha == patrulheiros[k].linha     && steve.coluna == patrulheiros[k].coluna - 1) ||
                           (steve.linha == patrulheiros[k].linha     && steve.coluna == patrulheiros[k].coluna + 1)){
                            if(steve.vidas <= 0){
                                perdeu = true;
                            } else {
                                steve.vidas = steve.vidas - 1;;
                                foiPego = true;
                            }
                        }
                    }

                    for(int k = 0; k < numeroPerseguidores; k++) moverPerseguidor(perseguidores[k], steve);
                        for(int k = 0; k < numeroPerseguidores; k++){
                        if((steve.linha == perseguidores[k].linha     && steve.coluna == perseguidores[k].coluna) ||
                           (steve.linha == perseguidores[k].linha - 1 && steve.coluna == perseguidores[k].coluna) ||
                           (steve.linha == perseguidores[k].linha + 1 && steve.coluna == perseguidores[k].coluna) ||
                           (steve.linha == perseguidores[k].linha     && steve.coluna == perseguidores[k].coluna - 1) ||
                           (steve.linha == perseguidores[k].linha     && steve.coluna == perseguidores[k].coluna + 1)){
                            if(steve.vidas <= 0){
                                perdeu = true;
                            } else {
                                steve.vidas = steve.vidas - 3;;
                            }
                        }
                    }

                    verificarDano(steve, campos, perdeu, numeroCampos);
                    aplicarEfeito(steve, fase, venceu, campos, patrulheiros, perseguidores, numeroCampos, 
                        numeroPatrulheiros, numeroPerseguidores);
                }
            }
            
        }   
        BeginDrawing();
        ClearBackground(RAYWHITE);
        if(mostrandoRegras){
            mensagemRegras(texturas, regras);
        } else {
            desenharMapa(texturas);
            desenharHUD(steve.energia, steve.pontos);
            desenharVidas(texturaCoracao, steve.vidas);
            for(int k = 0; k < numeroCampos; k++) desenharCampo(texturas[CAMPO], campos[k]);
            for(int k = 0; k < numeroPatrulheiros; k++) desenharPatrulheiro(texturas[PATRULHEIRO], patrulheiros[k]);
            for(int k = 0; k < numeroPerseguidores; k++) desenharPerseguidor(texturas[PERSEGUIDOR], perseguidores[k]);
            desenharRobo(texturaRobo, steve);
            if(venceu) mensagemVitoria();
            if(perdeu) mensagemDerrota();
        }
        EndDrawing();
    }
    for (int i = 0; i < NUM_TIPOS; i++)
        UnloadTexture(texturas[i]);
    UnloadTexture(texturaRobo);
    UnloadTexture(texturaCoracao);
    CloseWindow();
    return 0;

}