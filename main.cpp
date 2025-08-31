#include <raylib.h>
#include "Grid.hpp"
#include "Block.hpp"
#include "Constants.hpp"


bool canMove;
double timer;


//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main()
{
    // Initialization
    //--------------------------------------------------------------------------------------
    InitWindow(screenWidth, screenHeight, "Noita Rip Off");
    

    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    //---------------------------------------------------------------------------------------
    // Main game loop
    Grid grid;
    
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        //----------------------------------------------------------------------------------
        
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) || IsMouseButtonDown(MOUSE_BUTTON_RIGHT)
        || IsMouseButtonDown(MOUSE_BUTTON_MIDDLE))
        {
            float x, y;
            x = GetMousePosition().x / BLOCK_SIZE;
            y = GetMousePosition().y / BLOCK_SIZE;

            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
            {
                if (grid.GetBlockAtPos(x, y).gridType == EMPTY)
                {
                    grid.AddBlockAtPos(x, y, SAND);
                }
            }
            else if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
            {
                if (grid.GetBlockAtPos(x, y).gridType == EMPTY)
                {
                    grid.AddBlockAtPos(x, y, WATER);
                }
            }
        }

        grid.Update();
        
        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

        ClearBackground(BLACK);

        grid.Draw();

        
        
        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------

    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}