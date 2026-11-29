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

int main(){
    Robo steve = {1, 1, 100, 3, 0};
    InitWindow(COLUNAS * TAMANHO, LINHAS * TAMANHO, "Desafio");
    SetTargetFPS(60);

    Texture2D texturas[NUM_TIPOS] = {0};
    texturas[PAREDE] = LoadTexture("blocks/cracked_stone_bricks.png");
    texturas[GRAMA]  = LoadTexture("blocks/dirt.png");
    texturas[SAIDA]  = LoadTexture("blocks/nether_portal.png");

    Texture2D texturaRobo = LoadTexture("blocks/steve.png");
    while(!WindowShouldClose()){
        BeginDrawing();
        ClearBackground(RAYWHITE);
        desenharMapa(texturas);
        desenharRobo(texturaRobo, steve);
        EndDrawing();
    }
    for (int i = 0; i < NUM_TIPOS; i++)
        UnloadTexture(texturas[i]);
    UnloadTexture(texturaRobo);
    CloseWindow();
    return 0;

}