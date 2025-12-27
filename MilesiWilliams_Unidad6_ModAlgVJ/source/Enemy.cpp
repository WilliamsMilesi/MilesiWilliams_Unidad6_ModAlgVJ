#include "Enemy.hpp"

Enemy::Enemy(EnemyType type, Vector2 startPos,
    Texture2D* texMurcielago,
    Texture2D* texCae,
    Texture2D* texSlime)
{
    Type = type;

    // Posición inicial y valores base
    Position = startPos;
    Velocity = { 0, 0 };
    Radius = 18.0f;
    Alive = true;

    // Texturas (las carga el Game, acá solo guardamos las referencias)
    TexMurcielago = texMurcielago;
    TexCae = texCae;
    TexSlime = texSlime;

    // Ajustes por tipo
    Scale = 1.0f;

    if (Type == ENEMY_MRU)
    {
        Velocity.x = -120.0f;
        Scale = 0.13f;  // para que el murciélago quede del tamaño de la colisión
    }

    if (Type == ENEMY_BOUNCE)
    {
        Velocity.x = -90.0f;    // se mueve hacia la izquierda para que eventualmente “escape”
        Scale = 0.68f;
    }

    if (Type == ENEMY_FALL)
    {
        Scale = 0.80f;
    }
}

void Enemy::Update(float dt)
{
    if (!Alive) return;

    // Gravedad: el rojo cae un poco más lento, los otros usan gravedad normal (menos MRU)
    if (Type == ENEMY_FALL)
    {
        Velocity.y += Gravity * 0.6f * dt;
    }
    else if (Type != ENEMY_MRU)
    {
        Velocity.y += Gravity * dt;
    }

    // Integración (MRU / MRUV)
    Position.x += Velocity.x * dt;
    Position.y += Velocity.y * dt;

    // Rebote contra el suelo
    if (Type == ENEMY_BOUNCE)
    {
        float floorY = GetScreenHeight() - 128.0f;
        if (Position.y + Radius >= floorY)
        {
            Position.y = floorY - Radius;
            Velocity.y = -Velocity.y * 0.9f;    // rebote con pérdida de energía
        }
    }
}

void Enemy::Draw() const
{
    if (!Alive) return;

   
    if (Type == ENEMY_MRU && TexMurcielago)
    {
        float w = TexMurcielago->width * Scale;
        float h = TexMurcielago->height * Scale;
        Vector2 origin = { w / 2.0f, h / 2.0f };

        DrawTexturePro(
            *TexMurcielago,
            Rectangle{ 0, 0, (float)TexMurcielago->width, (float)TexMurcielago->height },
            Rectangle{ Position.x, Position.y, w, h },
            origin,
            0.0f,
            WHITE
        );
    }
    else if (Type == ENEMY_FALL && TexCae)
    {
        float w = TexCae->width * Scale;
        float h = TexCae->height * Scale;
        Vector2 origin = { w / 2.0f, h / 2.0f };

        DrawTexturePro(
            *TexCae,
            Rectangle{ 0, 0, (float)TexCae->width, (float)TexCae->height },
            Rectangle{ Position.x, Position.y, w, h },
            origin,
            0.0f,
            WHITE
        );
    }
    else if (Type == ENEMY_BOUNCE && TexSlime)
    {
        float w = TexSlime->width * Scale;
        float h = TexSlime->height * Scale;
        Vector2 origin = { w / 2.0f, h / 2.0f };

        DrawTexturePro(
            *TexSlime,
            Rectangle{ 0, 0, (float)TexSlime->width, (float)TexSlime->height },
            Rectangle{ Position.x, Position.y, w, h },
            origin,
            0.0f,
            WHITE
        );
    }
}

bool Enemy::IsAlive() const { return Alive; }
void Enemy::Kill() { Alive = false; }

bool Enemy::IsOffScreen() const
{
    // Se considera escapado si sale por la izquierda o por abajo
    return Position.x + Radius < 0 ||
        Position.y - Radius > GetScreenHeight();
}

Vector2 Enemy::GetPosition() const { return Position; }
float Enemy::GetRadius() const { return Radius; }

EnemyType Enemy::GetType() const
{
    return Type;
}