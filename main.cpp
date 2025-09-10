#include "raylib.h"

int main(void)
{
    // Init window + OpenGL context
    InitWindow(1280, 720, "LokeFlightSim - OBJ Test");
    SetTargetFPS(60);

    // Camera
    Camera3D camera = { 0 };
    camera.position = (Vector3){ 10.0f, 10.0f, 10.0f }; // Eye
    camera.target = (Vector3){ 0.0f, 2.0f, 0.0f };      // Looking at plane
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };          // Up is +Y
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    // Load model
    Model aircraft = LoadModel("resources/11805_airplane_v2_L2.obj");

    // Load texture (if your .obj doesn’t embed one)
    Texture2D tex = LoadTexture("resources/airplane_body_diffuse_v1.jpg");
    aircraft.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = tex;

    // Main loop
    while (!WindowShouldClose())
    {
        // Update
        UpdateCamera(&camera, CAMERA_FREE); // Move camera with mouse/keys

        // Draw
        BeginDrawing();
            ClearBackground(SKYBLUE);

            BeginMode3D(camera);

                // Ground plane
                DrawPlane((Vector3){ 0.0f, 0.0f, 0.0f },
                          (Vector2){ 500.0f, 500.0f }, GREEN);

                // Draw the airplane model
                //DrawModel(aircraft, (Vector3){ 0.0f, 1.0f, 0.0f }, 1.0f, WHITE);

                DrawModelEx(
                    aircraft,
                    (Vector3){ 0.0f, 1.0f, 0.0f },   // Position
                    (Vector3){ 0.0f, 1.0f, 1.0f },   // Rotation axis (Y for now)
                    180.0f,                            // Rotation angle
                    (Vector3){ 0.05f, 0.05f, 0.05f },// Scale down (adjust factor)
                    WHITE
                );

                DrawGrid(20, 1.0f); // Debug grid

            EndMode3D();

            DrawText("LokeFlightSim - OBJ Load Test", 10, 10, 20, DARKGRAY);
        EndDrawing();
    }

    // Cleanup
    UnloadTexture(tex);
    UnloadModel(aircraft);
    CloseWindow();

    return 0;
}
