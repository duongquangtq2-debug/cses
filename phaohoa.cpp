#include "raylib.h"
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>

using namespace std;

const int SCREEN_W = 1000;
const int SCREEN_H = 650;
const float PI_F = 3.14159265f;

// Hạt tia lửa sau khi pháo nổ
struct Particle
{
    float x, y;
    float vx, vy;
    float life;
    float maxLife;
    Color color;
    float size;
};

// Quả pháo bay lên
struct Rocket
{
    float x, y;
    float vx, vy;
    float targetY;
    Color color;
};

// Màu sắc pháo hoa rực rỡ
Color randomFireworkColor()
{
    Color palette[] = {
        {255, 80, 80, 255},   // Đỏ
        {255, 220, 60, 255},  // Vàng
        {80, 255, 120, 255},  // Xanh lá
        {80, 200, 255, 255},  // Xanh dương sáng
        {255, 100, 240, 255}, // Tím hồng
        {255, 160, 60, 255},  // Cam
        {240, 240, 255, 255}  // Trắng bạc
    };
    return palette[rand() % 7];
}

// Tạo hiệu ứng nổ
void explode(const Rocket &r, vector<Particle> &particles)
{
    int count = 80 + rand() % 60;
    for (int i = 0; i < count; i++)
    {
        float angle = (2.0f * PI_F * i) / count + ((rand() % 100) / 500.0f);
        float speed = 1.5f + ((rand() % 100) / 100.0f) * 5.5f;

        Particle p;
        p.x = r.x;
        p.y = r.y;
        p.vx = cosf(angle) * speed;
        p.vy = sinf(angle) * speed;
        p.maxLife = 50.0f + rand() % 40;
        p.life = p.maxLife;
        p.color = r.color;
        p.size = 2.0f + (rand() % 25) / 10.0f;
        particles.push_back(p);
    }
}

int main()
{
    srand(time(0));

    InitWindow(SCREEN_W, SCREEN_H, "Phao Hoa 2027 - C++");
    SetTargetFPS(60);

    vector<Rocket> rockets;
    vector<Particle> particles;
    int timer = 0;

    while (!WindowShouldClose())
    {
        // 1. Tự động bắn pháo hoa ngẫu nhiên
        timer++;
        if (timer % 35 == 0)
        {
            Rocket r;
            r.x = 120 + rand() % (SCREEN_W - 240);
            r.y = SCREEN_H;
            r.vx = ((rand() % 100) - 50) / 50.0f;
            r.vy = -(8.5f + (rand() % 40) / 10.0f);
            r.targetY = 100 + rand() % 220;
            r.color = randomFireworkColor();
            rockets.push_back(r);
        }

        // Click chuột trái để tự bắn pháo hoa ngay tại vị trí con trỏ!
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            Vector2 mouse = GetMousePosition();
            Rocket r;
            r.x = mouse.x;
            r.y = mouse.y;
            r.color = randomFireworkColor();
            explode(r, particles);
        }

        // 2. Cập nhật pháo bay lên
        for (auto it = rockets.begin(); it != rockets.end();)
        {
            it->x += it->vx;
            it->y += it->vy;
            it->vy += 0.05f; // Trọng lực nhẹ

            if (it->y <= it->targetY || it->vy >= 0)
            {
                explode(*it, particles);
                it = rockets.erase(it);
            }
            else
            {
                ++it;
            }
        }

        // 3. Cập nhật tia lửa
        for (auto it = particles.begin(); it != particles.end();)
        {
            it->x += it->vx;
            it->y += it->vy;
            it->vy += 0.09f; // Trọng lực kéo tia lửa rơi xuống
            it->vx *= 0.97f; // Lực cản không khí
            it->vy *= 0.97f;
            it->life -= 1.0f;

            if (it->life <= 0)
            {
                it = particles.erase(it);
            }
            else
            {
                ++it;
            }
        }

        // 4. Vẽ lên cửa sổ game
        BeginDrawing();

        // Phủ lớp nền đen mờ để tạo vệt sáng kéo dài (trail effect)
        DrawRectangle(0, 0, SCREEN_W, SCREEN_H, {5, 5, 20, 45});

        // Vẽ pháo đang bay lên
        for (const auto &r : rockets)
        {
            DrawCircle((int)r.x, (int)r.y, 3.5f, WHITE);
            DrawCircle((int)(r.x - r.vx), (int)(r.y - r.vy), 2.5f, r.color);
        }

        // Vẽ các tia lửa với độ mờ dần theo thời gian
        for (const auto &p : particles)
        {
            float alpha = p.life / p.maxLife;
            Color c = p.color;
            c.a = (unsigned char)(alpha * 255);
            DrawCircle((int)p.x, (int)p.y, p.size * alpha + 0.5f, c);
        }

        // Chữ chúc mừng ở dưới
        const char *text = "CHUC MUNG NAM MOI 2027!";
        int textW = MeasureText(text, 32);
        DrawText(text, (SCREEN_W - textW) / 2, SCREEN_H - 55, 32, GOLD);
        DrawText("Click chuot trai de ban phao hoa!", 20, 20, 18, GRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}