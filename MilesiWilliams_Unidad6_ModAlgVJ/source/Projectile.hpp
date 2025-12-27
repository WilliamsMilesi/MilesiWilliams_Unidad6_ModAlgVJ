#pragma once
#include "raylib.h"

// Clase que representa el proyectil disparado por el cañón
class Projectile
{
public:
    Projectile();

    // Activa el proyectil y define su velocidad inicial
    void SetVelocity(Vector2 startPos, Vector2 initialVelocity);

    // Actualiza la posición aplicando gravedad
    void Update(float dt);

    // Dibuja el proyectil si está activo
    void Draw() const;

    bool IsActive() const;
    void Deactivate();

    Vector2 GetPosition() const;
    float GetRadius() const;

    // Recibe la textura desde el Game
    void SetTexture(const Texture2D& texture);

private:
    Vector2 Position;
    Vector2 Velocity;
    float Radius;
    bool Active;

    // Gravedad aplicada al movimiento vertical
    const float Gravity = 500.0f;

    Texture2D TexProjectile;
};