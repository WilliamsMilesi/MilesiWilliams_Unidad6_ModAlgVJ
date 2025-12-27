#include "Projectile.hpp"

Projectile::Projectile()
{
    Position = { 0, 0 };
    Velocity = { 0, 0 };
    Radius = 10.0f;
    Active = false;
}

// Asigna la textura que se va a usar para dibujar el proyectil
void Projectile::SetTexture(const Texture2D& texture)
{
    TexProjectile = texture;
}

// Activa el proyectil y define su posición y velocidad inicial
void Projectile::SetVelocity(Vector2 startPos, Vector2 initialVelocity)
{
    Position = startPos;
    Velocity = initialVelocity;
    Active = true;
}

void Projectile::Update(float dt)
{
    if (!Active) return;

    // Aplicación de gravedad
    Velocity.y += Gravity * dt;

    // Movimiento
    Position.x += Velocity.x * dt;
    Position.y += Velocity.y * dt;

    // Si sale de la pantalla, se desactiva
    if (Position.y > GetScreenHeight() + Radius ||      // sale por abajo
        Position.y < -Radius ||                         // sale por arriba
        Position.x > GetScreenWidth() + Radius ||       // sale por derecha
        Position.x < -Radius)                           // sale por izquierda
    {
        Active = false;
    }
}

void Projectile::Draw() const
{
    if (!Active) return;

    // Escala para que el sprite coincida con el radio de colisión
    float scale = (Radius * 2.0f) / TexProjectile.width;

    float w = TexProjectile.width * scale;
    float h = TexProjectile.height * scale;

    Vector2 origin = { w / 2.0f, h / 2.0f };

    DrawTexturePro(
        TexProjectile,
        Rectangle{ 0, 0, (float)TexProjectile.width, (float)TexProjectile.height },
        Rectangle{ Position.x, Position.y, w, h },
        origin,
        0.0f,
        WHITE
    );
}

bool Projectile::IsActive() const { return Active; }
void Projectile::Deactivate() { Active = false; }

Vector2 Projectile::GetPosition() const { return Position; }
float Projectile::GetRadius() const { return Radius; }