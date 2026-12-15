#pragma once
#include "tipos.h"

void iniciarRobo(Robo &robo, const Config &cfg);
void posicionarNoInicio(Robo &robo);


bool moverRobo(Robo &robo, const Fase &fase, int dl, int dc);

void deslizarNoGelo(Robo &robo, const Fase &fase, int dl, int dc, int casas);

void aplicarDano(Robo &robo, int dano);
