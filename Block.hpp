//
// Created by Steve Wheeler on 17/08/2023.
//

#pragma once

#include <raylib.h>
#include <unordered_map>

class Grid;

enum GridTypes
{
    EMPTY,
    SAND,
    WATER
};

inline std::unordered_map<GridTypes, Color> gridTypeColors = {
    {EMPTY, BLANK},
    {SAND, YELLOW},
    {WATER, BLUE}
};

struct Block {
    Color color{};
    GridTypes gridType{};
};

