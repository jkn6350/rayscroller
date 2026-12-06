#include <raylib.h>
#include <raymath.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define WINDOW_NAME "rayscroller"

typedef struct Player {
    float pos_x;
    float pos_y;
    float velocity_x;
    float velocity_y;
} Player;

const int player_width = 50;
const int player_height = 50;
const float player_speed = 200.0f;
bool game_over = false;

Player player = (Player){(WINDOW_WIDTH - player_width) / 2, (WINDOW_HEIGHT - player_height) / 2, 0, 0};

#define ENEMIES_CAP 10
#define ENEMY_SPAWN_POSITIONS_NUM 10
#define ENEMY_SPAWN_POS_X WINDOW_WIDTH - 50
#define ENEMY_SPAWN_POS_Y_OFFSET 50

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
                DrawRectangle(enemy->pos_x, enemy->pos_y, enemy_width, enemy_height, BLACK);
            }
        }
    EndDrawing();
}

void updatePlayer(float dt)
{
    if (IsKeyDown(KEY_A)) player.velocity_x = -1;
    else if (IsKeyDown(KEY_D)) player.velocity_x = 1;
    else player.velocity_x = 0;

    if (IsKeyDown(KEY_W)) player.velocity_y = -1;
    else if (IsKeyDown(KEY_S)) player.velocity_y = 1;
    else player.velocity_y = 0;

    float player_npos_x = player.pos_x + player.velocity_x * player_speed * dt;
    if (player_npos_x < WINDOW_WIDTH - player_width && player_npos_x > 0)
        player.pos_x = player_npos_x;
    
    float player_npos_y = player.pos_y + player.velocity_y * player_speed * dt;
    if (player_npos_y < WINDOW_HEIGHT - player_height && player_npos_y > 0)
        player.pos_y = player_npos_y;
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

void spawnEnemies()
{
    uint16_t spawn_slot_bitmap = 0;
    
    for (size_t i = 0; i < ENEMIES_CAP; i++)
    {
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
            
            TraceLog(LOG_INFO, "Spawned Enemy, pos: %f, %f", enemy->pos_x, enemy->pos_y);
        }
    } 
}

void updateEnemies(float dt)
{
    for (size_t i = 0; i < ENEMIES_CAP; i++)
    {
        Enemy* enemy = &enemies[i];
        if (enemy->alive)
        {
            enemy->pos_x -= enemy_speed * dt;
        }
    } 
}

int main(void)
{
    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_NAME);
    SetRandomSeed(time(NULL));
    while(!WindowShouldClose())
    { 
        if (!game_over)
        {
            spawnEnemies();
            updateEnemies(GetFrameTime());
            updatePlayer(GetFrameTime());
            collidePlayerWithEnemies();
            render();
        }
    }
    
    return 0;
}
