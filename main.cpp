#include <raylib.h>
#include <utility>
int main()
{
    int sw = 960, sh = 720;
    int n = sw * sh;
    float *b1 = new float[n]();
    float *b2 = new float[n]();
    float dampening = 0.9f;
    InitWindow(sw, sh, "Water ripple");
    Texture2D tex = LoadTextureFromImage(GenImageColor(sw, sh, BLACK));
    int *pixels = new int[n]();
    while (!WindowShouldClose())
    {
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            Vector2 pos = GetMousePosition();
            b2[(int)pos.y * sw + (int)pos.x] = 255;
        }
        for (int y = 1; y < sh - 1; y++)
        {
            for (int x = 1; x < sw - 1; x++)
            {
                int i = y * sw + x;
                b2[i] = (b1[i - 1] + b1[i + 1] + b1[i - sw] + b1[i + sw]) / 2 - b2[i];
                b2[i] *= dampening;
            }
        }
        for (int i = 0; i < n; i++)
            pixels[i] = (int)b2[i];
        UpdateTexture(tex, pixels);
        std::swap(b1, b2);
        BeginDrawing();
        ClearBackground(BLACK);
        DrawTexture(tex, 0, 0, WHITE);
        EndDrawing();
    }
    CloseWindow();
    delete[] b1;
    delete[] b2;
    delete[] pixels;
    return 0;
}