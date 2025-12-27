#ifndef NDEBUG
#include <vld.h>
#endif

#include "Game.hpp"

int main()
{
    Game game; // Inicializa el juego (ventana, recursos y valores iniciales)

    while (!WindowShouldClose())
    {
        game.Frame(); // Ciclo principal: input, lógica y dibujo por frame
    }

    return 0;
}