//
// Created by Steve Wheeler on 17/08/2023.
//
#include "Grid.hpp"

void UpdateSandBlock(Grid& grid, int index);
void UpdateWaterBlock(Grid& grid, int index);

Grid::Grid() {
    updateFunctions[EMPTY] = [](Grid&, int) {};
    updateFunctions[SAND] = UpdateSandBlock;
    updateFunctions[WATER] = UpdateWaterBlock;
}


void Grid::Update() {
    for (int i = gridSquares.size() - 1; i >= 0; i--) {
        updateFunctions.at(gridSquares[i].gridType)(*this, i);
    }
}

void Grid::Draw() const {
    for (auto i = 0; i < gridSquares.size(); i++) {
        if (gridSquares[i].gridType == EMPTY) continue;
        auto gridPos = IndexToGridPos(i);

        int screenX = gridPos.x * BLOCK_SIZE;
        int screenY = gridPos.y * BLOCK_SIZE;

        DrawRectangle(screenX, screenY, BLOCK_SIZE, BLOCK_SIZE, gridSquares[i].color);
    }
}

void Grid::AddBlockAtPos(const int x, const int y, GridTypes gridType) {
    const auto idx = y * GRID_WIDTH + x;
    gridSquares[idx].gridType = gridType;
    gridSquares[idx].color = gridTypeColors[gridType];
}

const Block& Grid::GetBlockAtPos(const int x, const int y) const {
    return gridSquares[y * GRID_WIDTH + x];
}

const Block& Grid::GetBlockAtPos(Vector2 pos) const {
    return GetBlockAtPos(pos.x, pos.y);
}

int Grid::GridPosToIndex(const int x, const int y) {
    return y * GRID_WIDTH + x;
}

Vector2 Grid::IndexToGridPos(const int i) {
    float x = i % GRID_WIDTH;
    float y = i / GRID_WIDTH;
    return {x, y};
}

void UpdateSandBlock(Grid& grid, int index) {
    auto currentPos = Grid::IndexToGridPos(index);

    // Check if we can move down (one grid cell below)
    int newGridY = currentPos.y + 1;

    // Check bounds - make sure we don't go off the bottom of the grid
    if (newGridY >= Grid::GRID_HEIGHT) return;

    // Try to move straight down
    if (grid.GetBlockAtPos(currentPos.x, newGridY).gridType != SAND)
    {
        grid.gridSquares[index].gridType = EMPTY;
        grid.gridSquares[grid.GridPosToIndex(currentPos.x, newGridY)].gridType = SAND;
        grid.gridSquares[grid.GridPosToIndex(currentPos.x, newGridY)].color = gridTypeColors[SAND];
    }
    else
    {
        // Can't move straight down, try diagonal movement
        int leftX = currentPos.x - 1;
        int rightX = currentPos.x + 1;

        // Check bounds and if diagonal positions are empty
        bool leftPossible = (leftX >= 0) &&
                           (grid.GetBlockAtPos(leftX, newGridY).gridType != SAND);
        bool rightPossible = (rightX < Grid::GRID_WIDTH) &&
                            (grid.GetBlockAtPos(rightX, newGridY).gridType != SAND);

        if (leftPossible && rightPossible)
        {
            // Both directions possible, choose randomly
            int rand = GetRandomValue(0, 1);
            int newX = (rand == 0) ? leftX : rightX;
            grid.gridSquares[index].gridType = EMPTY;
            grid.gridSquares[grid.GridPosToIndex(newX, newGridY)].gridType = SAND;
            grid.gridSquares[grid.GridPosToIndex(newX, newGridY)].color = gridTypeColors[SAND];
        }
        else if (leftPossible)
        {
            grid.gridSquares[index].gridType = EMPTY;
            grid.gridSquares[grid.GridPosToIndex(leftX, newGridY)].gridType = SAND;
            grid.gridSquares[grid.GridPosToIndex(leftX, newGridY)].color = gridTypeColors[SAND];
        }
        else if (rightPossible)
        {
            grid.gridSquares[index].gridType = EMPTY;
            grid.gridSquares[grid.GridPosToIndex(rightX, newGridY)].gridType = SAND;
            grid.gridSquares[grid.GridPosToIndex(rightX, newGridY)].color = gridTypeColors[SAND];
        }
    }
}

void UpdateWaterBlock(Grid& grid, int index) {
    auto currentPos = Grid::IndexToGridPos(index);

    // Check if we can move down (one grid cell below)
    int newGridY = currentPos.y + 1;

    // Check bounds
    if (newGridY >= Grid::GRID_HEIGHT) return;

    // Try to move straight down
    if (grid.GetBlockAtPos(currentPos.x, newGridY).gridType == EMPTY)
    {
        grid.gridSquares[index].gridType = EMPTY;
        grid.gridSquares[grid.GridPosToIndex(currentPos.x, newGridY)].gridType = WATER;
        grid.gridSquares[grid.GridPosToIndex(currentPos.x, newGridY)].color = gridTypeColors[WATER];
    }
    else
    {
        // Can't move down, try to move horizontally
        int leftX = currentPos.x - 1;
        int rightX = currentPos.x + 1;

        bool leftPossible = (leftX >= 0) &&
                           (grid.GetBlockAtPos(leftX, currentPos.y).gridType == EMPTY);
        bool rightPossible = (rightX < Grid::GRID_WIDTH) &&
                            (grid.GetBlockAtPos(rightX, currentPos.y).gridType == EMPTY);

        if (leftPossible && rightPossible)
        {
            // Try diagonal movement first
            bool diagLeftPossible = (leftX >= 0) &&
                                   (grid.GetBlockAtPos(leftX, newGridY).gridType == EMPTY);
            bool diagRightPossible = (rightX < Grid::GRID_WIDTH) &&
                                    (grid.GetBlockAtPos(rightX, newGridY).gridType == EMPTY);

            if (diagLeftPossible)
            {
                grid.gridSquares[index].gridType = EMPTY;
                grid.gridSquares[grid.GridPosToIndex(leftX, newGridY)].gridType = WATER;
                grid.gridSquares[grid.GridPosToIndex(leftX, newGridY)].color = gridTypeColors[WATER];
            }
            else if (diagRightPossible)
            {
                grid.gridSquares[index].gridType = EMPTY;
                grid.gridSquares[grid.GridPosToIndex(rightX, newGridY)].gridType = WATER;
                grid.gridSquares[grid.GridPosToIndex(rightX, newGridY)].color = gridTypeColors[WATER];
            }
        }
        else if (leftPossible)
        {
            grid.gridSquares[index].gridType = EMPTY;
            grid.gridSquares[grid.GridPosToIndex(leftX, currentPos.y)].gridType = WATER;
            grid.gridSquares[grid.GridPosToIndex(leftX, currentPos.y)].color = gridTypeColors[WATER];
        }
        else if (rightPossible)
        {
            grid.gridSquares[index].gridType = EMPTY;
            grid.gridSquares[grid.GridPosToIndex(rightX, currentPos.y)].gridType = WATER;
            grid.gridSquares[grid.GridPosToIndex(rightX, currentPos.y)].color = gridTypeColors[WATER];
        }
    }
}