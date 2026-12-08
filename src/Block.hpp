//
// Created by Steve Wheeler on 17/08/2023.
//

#pragma once

#include <raylib.h>
#include <unordered_map>

class Grid;

enum BlockType
{
    EMPTY,
    SAND,
    WATER
};

inline std::unordered_map<BlockType, Color> block_colors = {{EMPTY, BLANK}, {SAND, YELLOW}, {WATER, BLUE}};

struct Block
{
    Color color{};
    BlockType block_type{};
    bool is_falling{};
};
