//
// Created by Steve Wheeler on 17/08/2023.
//

#pragma once
#include "Block.hpp"
#include "Constants.hpp"
#include "raylib.h"
#include <array>
#include <functional>
#include <unordered_map>

class Grid
{
    size_t frame_count = 0;
    bool canSandEnter(int target_index) const;
    void moveSandTo(int from_index, int to_index);
    void updateSandBlock(int index);
    void updateWaterBlock(int index);

  public:
    static constexpr int GRID_WIDTH = screenWidth / BLOCK_SIZE;
    static constexpr int GRID_HEIGHT = screenHeight / BLOCK_SIZE;
    Grid();
    std::array<Block, GRID_WIDTH * GRID_HEIGHT> grid_squares = {};
    std::array<bool, GRID_WIDTH * GRID_HEIGHT> visited_buffer = {};
    [[nodiscard]] const Block &GetBlockAtPos(int x, int y) const;
    [[nodiscard]] const Block &GetBlockAtPos(Vector2 pos) const;
    void AddBlockAtPos(int x, int y, BlockType block_type);

    static int GridPosToIndex(int x, int y);
    static Vector2 IndexToGridPos(int i);

    void Update();
    void Draw() const;
};
