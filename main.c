#include <raylib.h>
#include <raymath.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <string.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define WINDOW_NAME "rayscroller"

void render();
void resetGame();
void getPlayerInput();
void updatePlayer(float dt);
void updateEnemies(float dt);
void updateBullets(float dt);
void collidePlayerWithEnemies();
void collideBulletsWithEnemies();
void spawnBullet();
void spawnEnemies();


bool game_over = false;
bool reset_game = false;
bool pause = false;
size_t score = 0;

#define LIFE_CAP 10

size_t life = LIFE_CAP;

typedef struct Player {
    float pos_x;
    float pos_y;
    float velocity_x;
    float velocity_y;
    bool shooting;
} Player;

const int player_width = 50;
const int player_height = 50;
const float player_speed = 200.0f;

#define PLAYER_INIT (Player){(WINDOW_WIDTH - player_width) / 2, (WINDOW_HEIGHT - player_height) / 2, 0, 0, 0}

Player player = PLAYER_INIT;

typedef struct Bullet {
    float pos_x;
    float pos_y;
    float velocity;
    bool alive;
} Bullet;

#define BULLET_CAP 100
#define FIRE_RATE 0.3f
#define BULLET_SPEED 500.0f

const int bullet_width = 10;
const int bullet_height  = 10;

Bullet bullets[BULLET_CAP] = {0};

#define ENEMIES_CAP 10
#define ENEMY_SPAWN_POSITIONS_NUM 10
#define ENEMY_SPAWN_POS_X WINDOW_WIDTH - 50
#define ENEMY_SPAWN_POS_Y_OFFSET 50
#define ENEMY_SPAWN_RATE 1.0f
#define ENEMY_SPAWN_CAP 2

const Vector2 enemy_spawn_positions[ENEMY_SPAWN_POSITIONS_NUM] = {
        {ENEMY_SPAWN_POS_X, ENEMY_SPAWN_POS_Y_OFFSET},
        {ENEMY_SPAWN_POS_X, ENEMY_SPAWN_POS_Y_OFFSET * 2},
        {ENEMY_SPAWN_POS_X, ENEMY_SPAWN_POS_Y_OFFSET * 3},
        {ENEMY_SPAWN_POS_X, ENEMY_SPAWN_POS_Y_OFFSET * 4},
        {ENEMY_SPAWN_POS_X, ENEMY_SPAWN_POS_Y_OFFSET * 5},
        {ENEMY_SPAWN_POS_X, ENEMY_SPAWN_POS_Y_OFFSET * 6},
        {ENEMY_SPAWN_POS_X, ENEMY_SPAWN_POS_Y_OFFSET * 7},
        {ENEMY_SPAWN_POS_X, ENEMY_SPAWN_POS_Y_OFFSET * 8},
        {ENEMY_SPAWN_POS_X, ENEMY_SPAWN_POS_Y_OFFSET * 9},
        {ENEMY_SPAWN_POS_X, ENEMY_SPAWN_POS_Y_OFFSET * 10}
    };

typedef struct Enemy {
    float pos_x;
    float pos_y;
    float velocity_x;
    float velocity_y;
    bool alive;
} Enemy;

Enemy enemies[ENEMIES_CAP] = {0};
const float enemy_speed = 100.0f;
const int enemy_width = 30;
const int enemy_height = 30;

int main(void)
{
    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_NAME);
    SetRandomSeed(time(NULL));
    while(!WindowShouldClose())
    {
        getPlayerInput();
        if (!game_over && !pause)
        {
            spawnEnemies();
            updateEnemies(GetFrameTime());
            updatePlayer(GetFrameTime());
            collidePlayerWithEnemies();
            updateBullets(GetFrameTime());
            collideBulletsWithEnemies();
        }
        else if (reset_game && !pause) resetGame();
        render();
    }

    return 0;
}

void render()
{
    BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawRectangle(player.pos_x, player.pos_y, player_width, player_height, DARKGREEN);



        for (size_t i = 0; i < ENEMIES_CAP; i++)
        {
            Enemy* enemy = &enemies[i];
            if (enemy->alive)
            {
                DrawRectangle(enemy->pos_x, enemy->pos_y, enemy_width, enemy_height, RED);
            }
        }
        for (size_t i = 0; i < ENEMIES_CAP; i++)
        {
            Bullet* bullet = &bullets[i];
            if (bullet->alive)
            {
                DrawRectangle(bullet->pos_x, bullet->pos_y, bullet_width, bullet_height, BLACK);
            }
        }

        if (!game_over)
        {
            const char* score_txt = TextFormat("Score: %lu", score);
            DrawText(score_txt, 10, 10, 20, BLUE);
            const char* life_txt = TextFormat("Life: %lu", life);
            DrawText(life_txt, 10, 40, 20, MAROON);
        }
        else {
            const char* game_over_txt = "GAME OVER";
            int text_size = MeasureText(game_over_txt, 50);
            DrawText(game_over_txt, (WINDOW_WIDTH - text_size) / 2, WINDOW_HEIGHT / 2 - 25, 50, PURPLE);

            const char* score_txt = TextFormat("Score: %lu", score);
            text_size = MeasureText(score_txt, 30);
            DrawText(score_txt, (WINDOW_WIDTH - text_size) / 2, WINDOW_HEIGHT / 2 + 40, 30, PURPLE);

            const char* restart_hint_txt = "Press R to Restart";
            text_size = MeasureText(restart_hint_txt, 20);
            DrawText(restart_hint_txt, (WINDOW_WIDTH - text_size) / 2, WINDOW_HEIGHT - 50, 20, PURPLE);
        }

    EndDrawing();
}

void resetGame()
{
    memset(bullets, 0, sizeof(bullets));
    memset(enemies, 0, sizeof(enemies));
    player = PLAYER_INIT;
    score = 0;
    life = LIFE_CAP;
    game_over = false;
    reset_game = false;
}

void getPlayerInput()
{
    if (IsKeyDown(KEY_A)) player.velocity_x = -1;
    else if (IsKeyDown(KEY_D)) player.velocity_x = 1;
    else player.velocity_x = 0;

    if (IsKeyDown(KEY_W)) player.velocity_y = -1;
    else if (IsKeyDown(KEY_S)) player.velocity_y = 1;
    else player.velocity_y = 0;

    if (IsKeyDown(KEY_SPACE)) player.shooting = true;
    else player.shooting = false;

    if (IsKeyPressed(KEY_R) && game_over) reset_game = true;

    if (IsKeyPressed(KEY_P) && !game_over) pause = !pause;
}

void updatePlayer(float dt)
{
    float player_npos_x = player.pos_x + player.velocity_x * player_speed * dt;
    if (player_npos_x < WINDOW_WIDTH - player_width && player_npos_x > 0)
        player.pos_x = player_npos_x;

    float player_npos_y = player.pos_y + player.velocity_y * player_speed * dt;
    if (player_npos_y < WINDOW_HEIGHT - player_height && player_npos_y > 0)
        player.pos_y = player_npos_y;

    if (player.shooting)
        spawnBullet();

}

void collidePlayerWithEnemies()
{
    Rectangle player_rect = (Rectangle){player.pos_x, player.pos_y, player_width, player_height};
    for (size_t i = 0; i < ENEMIES_CAP; i++)
    {
        Enemy* enemy = &enemies[i];
        if (enemy->alive)
        {
            Rectangle enemy_rect = (Rectangle){enemy->pos_x, enemy->pos_y, enemy_width, enemy_height};
            if(CheckCollisionRecs(player_rect, enemy_rect))
                game_over = true;
        }
    }
}

void spawnBullet()
{
    static double last_shot = 0.0f;
    if (GetTime() - last_shot > FIRE_RATE)
    {
        Bullet* new_bullet = NULL;
        for (size_t i = 0; i < BULLET_CAP; i++)
        {
            new_bullet = &bullets[i];
            if (!new_bullet->alive)
                break;
        }

        new_bullet->pos_x = player.pos_x + player_width;
        new_bullet->pos_y = player.pos_y + player_height / 2 - bullet_height / 2;
        new_bullet->alive = true;
        last_shot = GetTime();
    }
}

void updateBullets(float dt)
{
    for (size_t i = 0; i < BULLET_CAP; i++)
    {
        Bullet* bullet = &bullets[i];
        if (bullet->alive)
        {
            bullet->pos_x += BULLET_SPEED * dt;

            if (bullet->pos_x > WINDOW_WIDTH)
                *bullet = (Bullet){0};
        }
    }
}

void collideBulletsWithEnemies()
{
    for (size_t bullet_idx = 0; bullet_idx < BULLET_CAP; bullet_idx++)
    {
        Bullet* bullet = &bullets[bullet_idx];
        if (!bullet->alive) continue;

        Rectangle bullet_rect = (Rectangle){bullet->pos_x, bullet->pos_y, bullet_width, bullet_height};
        for (size_t enemy_idx = 0; enemy_idx < ENEMIES_CAP; enemy_idx++)
        {
            Enemy* enemy = &enemies[enemy_idx];
            if (!enemy->alive) continue;

            Rectangle enemy_rect = (Rectangle){enemy->pos_x, enemy->pos_y, enemy_width, enemy_height};
            if (CheckCollisionRecs(bullet_rect, enemy_rect))
            {
                *enemy = (Enemy){0};
                *bullet = (Bullet){0};
                score += 1;
            }
        }
    }
}

void spawnEnemies()
{
    static double last_spawn_timer = 0.0f;

    if (GetTime() - last_spawn_timer < ENEMY_SPAWN_RATE)
        return;

    size_t num_enemies_spawned = 0;
    uint16_t spawn_slot_bitmap = 0;

    for (size_t i = 0; i < ENEMIES_CAP; i++)
    {
        if (num_enemies_spawned >= ENEMY_SPAWN_CAP)
            break;

        Enemy* enemy = &enemies[i];
        if (!enemy->alive)
        {
            uint16_t spawn_slot_mask = 0;
            uint16_t spawn_slot_idx = 0;

            do {
                spawn_slot_idx = GetRandomValue(0, ENEMY_SPAWN_POSITIONS_NUM - 1);
                spawn_slot_mask = pow(2, spawn_slot_idx);
            } while (((spawn_slot_bitmap & spawn_slot_mask) ^ spawn_slot_mask) == 0);

            spawn_slot_bitmap |= spawn_slot_mask;

            Vector2 spawn_pos = enemy_spawn_positions[spawn_slot_idx];
            enemy->pos_x = spawn_pos.x;
            enemy->pos_y = spawn_pos.y;
            enemy->alive = true;

            num_enemies_spawned++;

            TraceLog(LOG_INFO, "Spawned Enemy, pos: %f, %f", enemy->pos_x, enemy->pos_y);
        }
    }

    if (num_enemies_spawned)
        last_spawn_timer = GetTime();
}

void updateEnemies(float dt)
{
    for (size_t i = 0; i < ENEMIES_CAP; i++)
    {
        Enemy* enemy = &enemies[i];
        if (enemy->alive)
        {
            enemy->pos_x -= enemy_speed * dt;
            if (enemy->pos_x < 0)
            {
                *enemy = (Enemy){0};
                life--;
            }
        }
    }
}
