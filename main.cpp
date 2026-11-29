# include <string>
# include <iostream>
# include "raylib.h"
using namespace std;

enum { GRAMA, PAREDE, AGUA, NUM_TIPOS };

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
    {1,0,0,0,1,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1},
};

void desenharMapa(Texture2D texturas[]){
    texturas[PAREDE] = LoadTexture("blocks/cracked_stone_bricks.png");
    texturas[GRAMA]  = LoadTexture("blocks/dirt.png");
    for(int i = 0; i < LINHAS; i++){
        for(int j = 0; j < COLUNAS; j++){
            int tipo = mapa[i][j];

            Texture2D tex = texturas[tipo];
            Rectangle origem = {0, 0, (float)tex.width, (float)tex.height};
            Rectangle destino = {(float)i * TAMANHO, (float)j * TAMANHO, TAMANHO, TAMANHO};
            DrawTexturePro(tex, origem, destino, (Vector2){0, 0}, 0.0f, WHITE);

        } 
    }
}

int main(){
    InitWindow(LINHAS * TAMANHO, COLUNAS * TAMANHO, "Desafio");
    SetTargetFPS(60);
    Texture2D texturas[NUM_TIPOS] = {0};
    while(!WindowShouldClose()){
        BeginDrawing();
        ClearBackground(RAYWHITE);
        desenharMapa(texturas);
        EndDrawing();
    }
    for (int i = 0; i < NUM_TIPOS; i++)
        if (texturas[i].id != 0) UnloadTexture(texturas[i]);
    CloseWindow();
    return 0;

}