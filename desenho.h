#pragma once
#include "raylib.h"
#include "jogo.h"

struct Texturas {
    Texture2D celulas[NUM_TIPOS];
    Texture2D robo;
    Texture2D coracao;
};

void carregarTexturas(Texturas &tex);
void descarregarTexturas(Texturas &tex);

void desenharJogo(const Jogo &jogo, const Texturas &tex);
