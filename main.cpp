# include <string>
# include <iostream>
# include "raylib.h"
using namespace std;

enum { GRAMA, PAREDE, CAMPO, ESTACAO, SAIDA, NUM_TIPOS };

struct Robo { 
    int linha; 
    int coluna; 
    int energia; 
    int vidas; 
    int pontos; 
};

const int LINHAS = 8; 
const int COLUNAS = 10;
const int TAMANHO = 50; 

int mapa[LINHAS][COLUNAS] = {
    {1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,1},
    {1,0,1,1,1,0,0,1,0,1},
    {1,0,0,0,1,0,0,0,0,1},
    {1,1,0,0,1,0,1,1,0,1},
    {1,0,0,0,0,0,0,1,0,1},
    {1,0,0,0,1,0,0,0,4,1},
    {1,1,1,1,1,1,1,1,1,1},
};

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

void desenharRobo(Texture2D textura, Robo &robo){
    Rectangle origem = {0, 0, (float)textura.width, (float)textura.height};
    Rectangle destino = {(float)robo.coluna * TAMANHO, (float)robo.linha * TAMANHO, TAMANHO, TAMANHO};
    DrawTexturePro(textura, origem, destino, (Vector2){0, 0}, 0.0f, WHITE);
}

void moverRobo(Robo &robo, int dl, int dc){
    int novaLinha = robo.linha + dl;
    int novaColuna = robo.coluna+ dc;

    if(novaLinha < 0 || novaColuna < 0 || novaLinha > LINHAS || 
        novaColuna > COLUNAS || mapa[novaLinha][novaColuna] == PAREDE) return;

    robo.coluna = novaColuna;
    robo.linha = novaLinha;
}

int main(){
    Robo steve = {1, 1, 100, 3, 0};
    InitWindow(COLUNAS * TAMANHO, LINHAS * TAMANHO, "Desafio");
    SetTargetFPS(60);

    Texture2D texturas[NUM_TIPOS] = {0};
    texturas[PAREDE] = LoadTexture("blocks/cracked_stone_bricks.png");
    texturas[GRAMA]  = LoadTexture("blocks/dirt.png");
    texturas[SAIDA]  = LoadTexture("blocks/nether_portal.png");

    Texture2D texturaRobo = LoadTexture("blocks/steve.png");

    bool venceu = false;
    while(!WindowShouldClose()){
        if(!venceu){
            if(IsKeyPressed(KEY_DOWN)) moverRobo(steve, 1, 0);
            if(IsKeyPressed(KEY_UP)) moverRobo(steve, -1, 0);
            if(IsKeyPressed(KEY_LEFT)) moverRobo(steve, 0, -1);
            if(IsKeyPressed(KEY_RIGHT)) moverRobo(steve, 0, 1);

            if(mapa[steve.linha][steve.coluna] == SAIDA) venceu = true;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);
        desenharMapa(texturas);
        desenharRobo(texturaRobo, steve);
        if(venceu){
            DrawRectangle(0, 0, COLUNAS * TAMANHO, LINHAS * TAMANHO, Fade(BLACK, 0.6f));
            string msg = "VOCE VENCEU!";
            int fonte = 40;
            int tamanhoTexto = MeasureText(msg.c_str(), fonte);
            int x = (COLUNAS * TAMANHO - tamanhoTexto) / 2;
            int y = (LINHAS * TAMANHO - fonte) / 2;

            DrawText(msg.c_str(), x, y, fonte, YELLOW);
        }
        EndDrawing();
    }
    for (int i = 0; i < NUM_TIPOS; i++)
        UnloadTexture(texturas[i]);
    UnloadTexture(texturaRobo);
    CloseWindow();
    return 0;

}