#include "Game.hpp"

// Cuenta cuántos enemigos del tipo rebote siguen vivos
static int CountAliveBounce(const std::vector<Enemy>& enemies)
{
    int count = 0;
    for (int i = 0; i < (int)enemies.size(); i++)
    {
        if (enemies[i].IsAlive() && enemies[i].GetType() == ENEMY_BOUNCE)
            count++;
    }
    return count;
}

// Cuenta cuántos enemigos hay vivos en total
static int CountAliveEnemies(const std::vector<Enemy>& enemies)
{
    int count = 0;
    for (int i = 0; i < (int)enemies.size(); i++)
    {
        if (enemies[i].IsAlive())
            count++;
    }
    return count;
}

Game::Game()
{
    InitWindow(ScreenWidth, ScreenHeight, "Milesi Williams - Furia Cinetica");
    SetTargetFPS(60);

    // Carga de recursos
    TexFondo = LoadTexture("Fondo.png");
    TexSuelo = LoadTexture("Suelo.png");
    TexCanon = LoadTexture("Cañon.png");
    TexRueda = LoadTexture("Rueda.png");
    TexMurcielago = LoadTexture("Murcielago.png");
    TexCae = LoadTexture("EnemigoCae.png");
    TexSlime = LoadTexture("Slime.png");
    TexVida = LoadTexture("Vida.png");
    TexTrofeo = LoadTexture("Trofeo.png");
    TexPelota = LoadTexture("Pelota.png");
    projectile.SetTexture(TexPelota);
    PixelFont = LoadFont("PressStart2P.ttf");

    Init(); // arranca el juego con valores iniciales
}

Game::~Game()
{
    UnloadTexture(TexFondo);
    UnloadTexture(TexSuelo);
    UnloadTexture(TexCanon);
    UnloadTexture(TexSlime);
    UnloadTexture(TexCae);
    UnloadTexture(TexMurcielago);
    UnloadTexture(TexRueda);
    UnloadTexture(TexVida);
    UnloadTexture(TexTrofeo);
    UnloadTexture(TexPelota);
    UnloadFont(PixelFont);

    CloseWindow();
}

// INIT Inicializa valores y estado del juego
void Game::Init()
{

    GunPos = { 80.0f, ScreenHeight - 150.0f };
    AngleDeg = 45.0f;
    Power = 600.0f;

    enemies.clear();
    SpawnTimer = 0.0f;
    SpawnInterval = 2.2f;

    Score = 0;
    Lives = 10;
    GameOver = false;

}

// FRAME (Ciclo completo del juego)
void Game::Frame()
{
    float dt = GetFrameTime();
    Event(dt);
    Update(dt);
    Draw();
}

// EVENT Entrada del jugador
void Game::Event(float dt)
{
    // Si se terminó el juego, solo dejo reiniciar o salir
    if (GameOver)
    {
        if (IsKeyPressed(KEY_R))
            Init();   // reinicia el juego

        if (IsKeyPressed(KEY_ESCAPE))
            CloseWindow(); // salir del juego

        return;
    }

    // Control de ángulo
    if (IsKeyDown(KEY_UP))   AngleDeg += 60.0f * dt;
    if (IsKeyDown(KEY_DOWN)) AngleDeg -= 60.0f * dt;

    if (AngleDeg < 0.0f)  AngleDeg = 0.0f;
    if (AngleDeg > 90.0f) AngleDeg = 90.0f;

    // Control de potencia
    if (IsKeyDown(KEY_RIGHT)) Power += 500.0f * dt;
    if (IsKeyDown(KEY_LEFT))  Power -= 500.0f * dt;

    if (Power < 50.0f)  Power = 50.0f;
    if (Power > 1400.0f) Power = 1400.0f;

    // Disparo
    if (IsKeyPressed(KEY_SPACE) && !projectile.IsActive())
    {
        // Aproximación simple usando proporciones
        float factorY = AngleDeg / 90.0f;
        float factorX = 1.0f - factorY;

        Vector2 v0;
        v0.x = Power * factorX;
        v0.y = -Power * factorY;

        // Posición de salida (boca del cañón)
        float scale = 0.3f;
        float muzzleDistSprite = 100.0f;
        float muzzleDist = muzzleDistSprite * scale;

        Vector2 muzzlePos;
        muzzlePos.x = GunPos.x + muzzleDist * factorX;

        float muzzleYOffset = 64.0f;
        muzzlePos.y = GunPos.y - muzzleDist * factorY - muzzleYOffset;

        // Ajuste visual para que cuando apunta muy arriba siga quedando en la boca
        if (AngleDeg >= 60.0f)
        {
            float t = (AngleDeg - 60.0f) / 30.0f;

            float extraX = -50.0f * t;
            float extraY = -35.0f * t;

            muzzlePos.x += extraX;
            muzzlePos.y += extraY;
        }


        projectile.SetVelocity(muzzlePos, v0);
    }
}

// UPDATE Lógica y movimientos
void Game::Update(float dt)
{
    if (GameOver) return;

    projectile.Update(dt);

    // Spawneo cada cierto tiempo
    SpawnTimer += dt;
    if (SpawnTimer >= SpawnInterval)
    {
        SpawnTimer = 0.0f;

        // Límite total de enemigos vivos (solo evita spawn)
        int aliveTotal = CountAliveEnemies(enemies);

        if (aliveTotal < 6)
        {
            // Limitar los que rebotan a 3 vivos
            int bounceAlive = CountAliveBounce(enemies);

            EnemyType type;

            if (bounceAlive >= 3)
            {
                // Si ya hay 3 verdes, spawnea solo MRU o FALL
                type = (GetRandomValue(0, 1) == 0) ? ENEMY_MRU : ENEMY_FALL;
            }
            else
            {
                type = (EnemyType)GetRandomValue(0, 2);
            }

            Vector2 startPos;

            if (type == ENEMY_MRU)
            {
                startPos.x = (float)ScreenWidth + 40.0f;
                startPos.y = 100.0f + (float)GetRandomValue(0, ScreenHeight - 200);
            }
            else
            {
                startPos.x = 150.0f + (float)GetRandomValue(0, ScreenWidth - 300);
                startPos.y = -40.0f;
            }

            enemies.push_back(Enemy(type, startPos, &TexMurcielago, &TexCae, &TexSlime));
        }
    }

    // Actualizo enemigos
    for (int i = 0; i < (int)enemies.size(); i++)
        enemies[i].Update(dt);

    // Colisiones: proyectil vs enemigos
    if (projectile.IsActive())
    {
        for (int i = 0; i < (int)enemies.size(); i++)
        {
            if (!enemies[i].IsAlive()) continue;

            Vector2 p = projectile.GetPosition();
            Vector2 e = enemies[i].GetPosition();

            float dx = p.x - e.x;
            float dy = p.y - e.y;

            float r = projectile.GetRadius() + enemies[i].GetRadius();

            if (dx * dx + dy * dy <= r * r)
            {
                enemies[i].Kill();
                projectile.Deactivate();
                Score += 10;
                break;
            }
        }
    }

    // Si un enemigo se escapa, baja la vida
    for (int i = 0; i < (int)enemies.size(); i++)
    {
        if (enemies[i].IsAlive() && enemies[i].IsOffScreen())
        {
            enemies[i].Kill();
            Lives--;
            if (Lives <= 0)
            {
                GameOver = true;
            }
        }
    }
}

// DRAW Dibujo en pantalla
void Game::Draw()
{
    BeginDrawing();
    ClearBackground(WHITE);

    // Fondo
    DrawTexture(TexFondo, 0, 0, WHITE);

    // Suelo (tile repetido)
    int sueloY = ScreenHeight - TexSuelo.height;

    for (int x = 0; x < ScreenWidth; x += TexSuelo.width)
    {
        DrawTexture(TexSuelo, x, sueloY, WHITE);
    }

    // Proyectil
    projectile.Draw();

    // Cañón
    Vector2 origin = { 20.0f, TexCanon.height / 2.0f };
    float scale = 0.3f;

    DrawTexturePro(
        TexCanon,
        Rectangle{ 0, 0, (float)TexCanon.width, (float)TexCanon.height },
        Rectangle{
            GunPos.x,
            GunPos.y,
            TexCanon.width * scale,
            TexCanon.height * scale
        },
        origin,
        -AngleDeg, // rotación visual (raylib rota horario)
        WHITE
    );

    // Rueda decorativa (posición fija)
    {
        float ruedaScale = 1.2f;

        float w = TexRueda.width * ruedaScale;
        float h = TexRueda.height * ruedaScale;

        float x = 65;
        float y = 600;

        DrawTexturePro(
            TexRueda,
            Rectangle{ 0, 0, (float)TexRueda.width, (float)TexRueda.height },
            Rectangle{ x, y, w, h },
            Vector2{ w / 2.0f, h / 2.0f },
            0.0f,
            WHITE
        );
    }

    // Enemigos
    for (int i = 0; i < (int)enemies.size(); i++)
        if (enemies[i].IsAlive())
            enemies[i].Draw();

    // HUD
    float fontSize = 20.0f;
    float spacing = 1.0f;

    // Vidas (arriba izquierda)
    float vidaScale = 0.18f;

    float vidaW = TexVida.width * vidaScale;
    float vidaH = TexVida.height * vidaScale;

    Vector2 vidaIconPos = { 10, 8 };

    DrawTextureEx(TexVida, vidaIconPos, 0.0f, vidaScale, WHITE);

    DrawTextEx( PixelFont, TextFormat("x%d", Lives), Vector2{ vidaIconPos.x + vidaW + 6, vidaIconPos.y + (vidaH / 2) - (fontSize / 2) }, fontSize, spacing, BLACK);

    // Score (arriba derecha)
    float trofeoScale = 0.5f;

    float trofeoW = TexTrofeo.width * trofeoScale;
    float trofeoH = TexTrofeo.height * trofeoScale;

    const char* scoreText = TextFormat("%d", Score);
    Vector2 scoreSize = MeasureTextEx(PixelFont, scoreText, fontSize, spacing);

    Vector2 trofeoIconPos = {ScreenWidth - trofeoW - scoreSize.x - 16, 8};

    DrawTextureEx(TexTrofeo, trofeoIconPos, 0.0f, trofeoScale, WHITE);

    DrawTextEx(PixelFont, scoreText, Vector2{trofeoIconPos.x + trofeoW + 6, trofeoIconPos.y + (trofeoH / 2) - (fontSize / 2)}, fontSize, spacing, BLACK);

	// Ángulo (abajo izquierda)
    const char* angleText = TextFormat("Angulo: %.1f", AngleDeg);
    Vector2 angleSize = MeasureTextEx(PixelFont, angleText, fontSize, spacing);

    DrawTextEx(PixelFont, angleText, Vector2{ 10, ScreenHeight - angleSize.y - 10 }, fontSize, spacing, BLACK);

	// Potencia (abajo derecha)
    const char* powerText = TextFormat("Potencia: %.1f", Power);
    Vector2 powerSize = MeasureTextEx(PixelFont, powerText, fontSize, spacing);

    DrawTextEx(PixelFont, powerText, Vector2{ ScreenWidth - powerSize.x - 10, ScreenHeight - powerSize.y - 10 }, fontSize, spacing, BLACK);

    // GAME OVER
    if (GameOver)
    {
        const char* t1 = "GAME OVER";
        const char* t2 = "Presiona R para Reiniciar";
        const char* t3 = "Presiona ESC para Salir";

        float size1 = 48.0f;
        float size2 = 18.0f;
        float spacing = 2.0f;

        Vector2 s1 = MeasureTextEx(PixelFont, t1, size1, spacing);
        Vector2 s2 = MeasureTextEx(PixelFont, t2, size2, 1.0f);
        Vector2 s3 = MeasureTextEx(PixelFont, t3, size2, 1.0f);

        float centerY = ScreenHeight / 2.0f;

        DrawTextEx(PixelFont, t1, Vector2{ (ScreenWidth - s1.x) / 2.0f, centerY - 70 }, size1, spacing, BLACK);

        DrawTextEx(PixelFont, t2, Vector2{ (ScreenWidth - s2.x) / 2.0f, centerY }, size2, 1.0f, BLACK);

        DrawTextEx(PixelFont, t3, Vector2{ (ScreenWidth - s3.x) / 2.0f, centerY + 25 }, size2, 1.0f, BLACK);
    }

    EndDrawing();
}