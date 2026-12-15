#include "raylib.h"
#include "desenho.h"
#include "jogo.h"

static Jogo jogo;

int main(){
    InitWindow(LARGURA_TELA, ALTURA_TELA, "RoboLab: Desafio de Sobrevivencia");
    SetTargetFPS(60);

    Texturas texturas;
    carregarTexturas(texturas);
    iniciarJogo(jogo);

    while(!WindowShouldClose()){
        atualizarJogo(jogo);

        BeginDrawing();
        ClearBackground(RAYWHITE);
        desenharJogo(jogo, texturas);
        EndDrawing();
    }

    registrarPartidaInterrompida(jogo);
    descarregarTexturas(texturas);
    CloseWindow();
    return 0;
}
