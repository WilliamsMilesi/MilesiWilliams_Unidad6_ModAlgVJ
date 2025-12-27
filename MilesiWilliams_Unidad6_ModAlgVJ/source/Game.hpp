#pragma once
#include "raylib.h"
#include <vector>

#include "Projectile.hpp"
#include "Enemy.hpp"

class Game
{
public:
    Game();
    ~Game();

    void Frame(); // Ejecuta un ciclo completo del juego

private:
    void Init();           // INIT Inicializa valores y estado del juego
    void Event(float dt);  // EVENT Entrada del jugador
    void Update(float dt); // UPDATE Lógica y movimientos
    void Draw();           // DRAW Dibujado en pantalla

private:
    // Tamaño de la ventana
    const int ScreenWidth = 1024;
    const int ScreenHeight = 768;

	// Cañón
    Vector2 GunPos;
    float AngleDeg;
    float Power;

    Projectile projectile;

    // Enemigos activos en pantalla
    std::vector<Enemy> enemies;

    // Control de aparición de enemigos
    float SpawnTimer;
    float SpawnInterval;

    // Estado del juego
    int Score;
    int Lives;
    bool GameOver;

    // Recursos gráficos
    Texture2D TexFondo;
    Texture2D TexSuelo;
    Texture2D TexCanon;
    Texture2D TexRueda;
    Texture2D TexMurcielago;
    Texture2D TexCae;
    Texture2D TexSlime;
    Texture2D TexVida;
    Texture2D TexTrofeo;
    Texture2D TexPelota;
    Font PixelFont;
};