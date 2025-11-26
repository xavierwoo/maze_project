#include <raylib.h>
#include <format>
#include "maze.h"
int main(void){
    InitWindow(800, 480, "Game");
    Maze maze("../assets/maze0.txt");


    while (!WindowShouldClose()){


        BeginDrawing();
            ClearBackground(RAYWHITE);

            maze.draw();
            
            DrawText(std::format("FPS: {}", GetFPS()).c_str(), 5, 5, 20, WHITE);
        EndDrawing();
    }
    CloseWindow(); 
    return 0;
}