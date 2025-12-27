#pragma once
#include "raylib.h"

// Tipos de comportamiento de los enemigos
enum EnemyType
{
    ENEMY_MRU,      // movimiento horizontal constante
    ENEMY_FALL,     // cae por gravedad
	ENEMY_BOUNCE    // cae por gravedad y rebota en el suelo
};

class Enemy
{
public:
    // Crea un enemigo con su tipo, posición inicial y texturas asociadas
    Enemy(EnemyType type, Vector2 startPos,
        Texture2D* texMurcielago,
        Texture2D* texCae,
        Texture2D* texSlime);

    void Update(float dt);
    void Draw() const;

    // Control de estado del enemigo
    bool IsAlive() const;
    void Kill();

    bool IsOffScreen() const;

    Vector2 GetPosition() const;
    float GetRadius() const;

    EnemyType GetType() const;

private:
    EnemyType Type;

    // Estado físico
    Vector2 Position;
    Vector2 Velocity;

    // Colisión y vida
    float Radius;
    bool Alive;

    const float Gravity = 500.0f;   // aceleración vertical por gravedad

    // Texturas asociadas según el tipo de enemigo
    Texture2D* TexMurcielago;
    Texture2D* TexCae;
    Texture2D* TexSlime;

    float Scale;    // escala visual del sprite
};