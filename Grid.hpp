//
// Created by Steve Wheeler on 17/08/2023.
//

#pragma once
#include "raylib.h"
#include "Block.hpp"
#include "Constants.hpp"
#include <array>
#include <functional>
#include <unordered_map>

class Grid
{

    std::unordered_map<GridTypes, std::function<void(Grid&, int)>> updateFunctions;


public:
    static constexpr int GRID_WIDTH = screenWidth / BLOCK_SIZE;
    static constexpr int GRID_HEIGHT = screenHeight / BLOCK_SIZE;
    Grid();
    std::array<Block, screenWidth * screenHeight> gridSquares = {};
    [[nodiscard]] const Block& GetBlockAtPos(int x, int y) const;
    [[nodiscard]] const Block& GetBlockAtPos(Vector2 pos) const;
    void AddBlockAtPos(int x, int y, GridTypes gridType);

    static int GridPosToIndex(int x, int y);
    static Vector2 IndexToGridPos(int i) ;
    void Update();
    void Draw() const;

};

