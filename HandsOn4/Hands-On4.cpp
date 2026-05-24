#include "raylib.h"
#include "rlgl.h"
#include <cmath>

int main()
{
    InitWindow(2560, 1440, "Practica 5 - Movimientos Basicos en 3D");

    Camera3D camera = { 0 };
    camera.position = { 0.0f, 18.0f, 18.0f };
    camera.target = { 0.0f, 0.0f, 0.0f };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    SetTargetFPS(60);

    float reboteY = 1.0f;
    float velocidadY = 0.08f;
    float angulo = 0.0f;
    float x = 1.50f;

    while (!WindowShouldClose())
    {
            UpdateCamera(&camera, CAMERA_ORBITAL);

        float t = (float)GetTime();

        float senoY = 2.0f + sinf(t * 2.0f) * 1.5f;

        reboteY += velocidadY;
        if (reboteY > 4.0f || reboteY < 1.0f)
        {
            velocidadY *= -1.0f;
        }

        float radio = 2.0f;
        float orbitaX = cosf(t) * radio;
        float orbitaZ = sinf(t) * radio;

        float trayectoriaX = -2.5f + fmodf(t * 1.5f, 5.0f);
        float trayectoriaZ = sinf(t * 3.0f) * 1.2f;

        x += 0.02f;

        if (x > 4.5f) {
            x = 1.5f; // Topa con el borde derecho
        }

        angulo += 1.0f;

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(camera);

        DrawGrid(30, 1.0f);

        DrawCube({ -9.0f, 0.05f, 4.0f }, 5.0f, 0.1f, 5.0f, LIGHTGRAY);
        DrawCube({ -3.0f, 0.05f, 4.0f }, 5.0f, 0.1f, 5.0f, LIGHTGRAY);
        DrawCube({  3.0f, 0.05f, 4.0f }, 5.0f, 0.1f, 5.0f, LIGHTGRAY);
        DrawCube({  9.0f, 0.05f, 4.0f }, 5.0f, 0.1f, 5.0f, LIGHTGRAY);

        DrawCube({  3.0f, 0.05f, -4.0f }, 5.0f, 0.1f, 5.0f, LIGHTGRAY);
        DrawCube({  -3.0f, 0.05f, -4.0f }, 5.0f, 0.1f, 5.0f, LIGHTGRAY);
        //ESTO ES MOVIMIENTO SENOIDAL 
        DrawSphere({ -9.0f, senoY, 4.0f }, 0.45f, BLUE);
        DrawLine3D({ -9.0f, 0.0f, 4.0f }, { -9.0f, 4.0f, 4.0f }, BLUE);
        DrawSphere({ -9.0f, 4.0f, 4.0f }, 0.12f, BLUE);
        DrawSphere({ -9.0f, 1.0f, 4.0f }, 0.12f, BLUE);

        //ESTO ES REBOTE
        DrawSphere({ -3.0f, reboteY, 4.0f }, 0.45f, RED);
        DrawCube({ -3.0f, 0.15f, 4.0f }, 2.0f, 0.3f, 2.0f, GRAY);
        DrawLine3D({ -3.0f, 0.3f, 4.0f }, { -3.0f, 4.0f, 4.0f }, RED);

        //ESTO ES ORBITA
        DrawSphere({ 3.0f + orbitaX, 1.0f, 4.0f + orbitaZ }, 0.45f, GREEN);
        DrawSphere({ 3.0f, 1.0f, 4.0f }, 0.2f, DARKGREEN);
        DrawSphereWires({ 3.0f, 1.0f, 4.0f }, radio, 24, 24, DARKGREEN);

        //ESTO ES TRAYECTORIA
        for (int i = 0; i < 80; i++)
        {
            float x1 = -2.5f + i * (5.0f / 80.0f);
            float x2 = -2.5f + (i + 1) * (5.0f / 80.0f);

            float z1 = sinf(x1 * 3.0f) * 1.2f;
            float z2 = sinf(x2 * 3.0f) * 1.2f;

            DrawLine3D(
                { 9.0f + x1, 1.0f, 4.0f + z1 },
                { 9.0f + x2, 1.0f, 4.0f + z2 },
                ORANGE
            );
        }

        DrawSphere({ 9.0f + trayectoriaX, 1.0f, 4.0f + trayectoriaZ }, 0.45f, ORANGE);

        //ESTO ES TRASLACION
        DrawCube({ x, 1.0f, -4.0f }, 1.5f, 1.5f, 1.5f, PINK);
        DrawCubeWires({ x, 1.0f, -4.0f }, 1.5f, 1.5f, 1.5f, DARKPURPLE);

        //ESTO ES ROTACION
        rlPushMatrix();
        rlTranslatef(-3.0f, 1.0f, -4.0f);
        rlRotatef(angulo, 0.0f, 1.0f, 0.0f);
        DrawCube({ 0.0f, 0.0f, 0.0f }, 1.5f, 1.5f, 1.5f, PURPLE);
        DrawCubeWires({ 0.0f, 0.0f, 0.0f }, 1.5f, 1.5f, 1.5f, DARKPURPLE);     
        rlPopMatrix();

        EndMode3D();

        DrawText("Hands On 4 - Transformaciones en 3D", 20, 20, 30, DARKGRAY);

        DrawText("1. Movimiento senoidal", 20, 70, 22, BLUE);
        DrawText("Sube y baja suavemente", 20, 100, 18, DARKGRAY);

        DrawText("2. Rebote", 310, 70, 22, RED);
        DrawText("Cambia de direccion al tocar limites", 310, 100, 18, DARKGRAY);

        DrawText("3. Orbita", 660, 70, 22, GREEN);
        DrawText("Gira alrededor de un centro", 660, 100, 18, DARKGRAY);

        DrawText("4. Trayectoria", 940, 70, 22, ORANGE);
        DrawText("Sigue un camino ondulado", 940, 100, 18, DARKGRAY);

        DrawText("5. Traslacion", 1220, 70, 22, PINK);
        DrawText("Se mueve en una direccion constante", 1220, 100, 18, DARKGRAY);

        DrawText("6. Rotación", 1570, 70, 22, PURPLE);
        DrawText("Gira alrededor de un eje", 1570, 100, 18, DARKGRAY);
        //DrawText("La escena esta dividida en cuatro zonas para comparar los movimientos.", 20, 730, 20, GRAY);
        //DrawText("ESC para salir", 20, 760, 20, GRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
