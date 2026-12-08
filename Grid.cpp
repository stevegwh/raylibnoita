//
// Created by Steve Wheeler on 17/08/2023.
//
#include "Grid.hpp"

Grid::Grid()
{
}

void Grid::Update()
{
    visited_buffer.fill(false);
    for (size_t i = 0; i < grid_squares.size(); ++i)
    {
        auto block_type = grid_squares[i].block_type;
        if (block_type != BlockType::SAND || visited_buffer[i])
            continue;
        updateSandBlock(i);
    }
    for (size_t i = grid_squares.size(); i-- > 0;)
    {
        auto block_type = grid_squares[i].block_type;
        if (block_type != BlockType::WATER || visited_buffer[i])
            continue;
        updateWaterBlock(i);
    }
}

void Grid::Draw() const
{
    for (auto i = 0; i < grid_squares.size(); i++)
    {
        if (grid_squares[i].block_type == EMPTY)
            continue;
        auto gridPos = IndexToGridPos(i);

        int screenX = gridPos.x * BLOCK_SIZE;
        int screenY = gridPos.y * BLOCK_SIZE;

        DrawRectangle(screenX, screenY, BLOCK_SIZE, BLOCK_SIZE, grid_squares[i].color);
    }
}

void Grid::AddBlockAtPos(const int x, const int y, BlockType block_type)
{
    const auto idx = GridPosToIndex(x, y);
    grid_squares[idx].block_type = block_type;
    grid_squares[idx].color = block_colors[block_type];
}

const Block &Grid::GetBlockAtPos(const int x, const int y) const
{
    return grid_squares[GridPosToIndex(x, y)];
}

const Block &Grid::GetBlockAtPos(Vector2 pos) const
{
    return GetBlockAtPos(pos.x, pos.y);
}

int Grid::GridPosToIndex(const int x, const int y)
{
    return y * GRID_WIDTH + x;
}

Vector2 Grid::IndexToGridPos(const int i)
{
    float x = i % GRID_WIDTH;
    float y = i / GRID_WIDTH;
    return {x, y};
}

void Grid::updateSandBlock(int index)
{
    auto current_pos = Grid::IndexToGridPos(index);

    std::optional<int> next_index;
    int next_grid_y = current_pos.y + 1;
    if (next_grid_y >= Grid::GRID_HEIGHT)
    {
        visited_buffer[index] = true;
        return;
    }
    bool down_possible = GetBlockAtPos(current_pos.x, next_grid_y).block_type != SAND;
    // Try to move straight down
    if (down_possible)
    {
        next_index = GridPosToIndex(current_pos.x, next_grid_y);
    }
    else
    {
        // Can't move straight down, try diagonal movement
        int left_x = current_pos.x - 1;
        int right_x = current_pos.x + 1;
        // Check bounds and if diagonal positions are empty
        bool diag_left_possible = (left_x >= 0) && (GetBlockAtPos(left_x, next_grid_y).block_type != SAND);
        bool diag_right_possible =
            (right_x < Grid::GRID_WIDTH) && (GetBlockAtPos(right_x, next_grid_y).block_type != SAND);
        if (diag_left_possible && diag_right_possible)
        {
            // Both directions possible, choose randomly
            int rand = GetRandomValue(0, 1);
            int next_x = (rand == 0) ? left_x : right_x;
            next_index = GridPosToIndex(next_x, next_grid_y);
        }
        else if (diag_left_possible)
        {
            next_index = GridPosToIndex(left_x, next_grid_y);
        }
        else if (diag_right_possible)
        {
            next_index = GridPosToIndex(right_x, next_grid_y);
        }
    }
    if (next_index.has_value())
    {
        // TODO: This will RAISE water up like a pump if it is swapping it upwards. Water has to be displaced
        // differently.
        auto next_block_type = grid_squares[next_index.value()].block_type;
        grid_squares[index].block_type = next_block_type;
        grid_squares[index].color = block_colors[next_block_type];
        grid_squares[next_index.value()].block_type = SAND;
        grid_squares[next_index.value()].color = block_colors[SAND];
        visited_buffer[next_index.value()] = true;
    }
    visited_buffer[index] = true;
}

void Grid::updateWaterBlock(int index)
{
    auto current_pos = Grid::IndexToGridPos(index);
    std::optional<int> next_index;
    int next_grid_y = current_pos.y + 1;
    bool down_possible =
        next_grid_y < Grid::GRID_HEIGHT && GetBlockAtPos(current_pos.x, next_grid_y).block_type == EMPTY;
    // Try to move straight down
    if (down_possible)
    {
        next_index = GridPosToIndex(current_pos.x, next_grid_y);
    }
    else
    {
        // Can't move down, try to move horizontally
        int left_x = current_pos.x - 1;
        int right_x = current_pos.x + 1;
        bool left_possible = (left_x >= 0) && (GetBlockAtPos(left_x, current_pos.y).block_type == EMPTY);
        bool right_possible =
            (right_x < Grid::GRID_WIDTH) && (GetBlockAtPos(right_x, current_pos.y).block_type == EMPTY);
        bool diag_left_possible = next_grid_y < Grid::GRID_HEIGHT && (left_x >= 0) &&
                                  (GetBlockAtPos(left_x, next_grid_y).block_type == EMPTY);
        bool diag_right_possible = next_grid_y < Grid::GRID_HEIGHT && (right_x < Grid::GRID_WIDTH) &&
                                   (GetBlockAtPos(right_x, next_grid_y).block_type == EMPTY);
        if (diag_left_possible && diag_right_possible)
        {
            // Both directions possible, choose randomly
            int rand = GetRandomValue(0, 1);
            int next_x = (rand == 0) ? left_x : right_x;
            next_index = GridPosToIndex(next_x, next_grid_y);
        }
        else if (diag_left_possible)
        {
            next_index = GridPosToIndex(left_x, next_grid_y);
        }
        else if (diag_right_possible)
        {
            next_index = GridPosToIndex(right_x, next_grid_y);
        }
        else if (left_possible && right_possible)
        {
            // Both directions possible, choose randomly
            int rand = GetRandomValue(0, 1);
            int next_x = (rand == 0) ? left_x : right_x;
            next_index = GridPosToIndex(next_x, current_pos.y);
        }
        else if (left_possible)
        {
            next_index = GridPosToIndex(left_x, current_pos.y);
        }
        else if (right_possible)
        {
            next_index = GridPosToIndex(right_x, current_pos.y);
        }
    }
    if (next_index.has_value())
    {
        grid_squares[index].block_type = EMPTY;
        grid_squares[index].color = block_colors[EMPTY];
        grid_squares[next_index.value()].block_type = WATER;
        grid_squares[next_index.value()].color = block_colors[WATER];
        visited_buffer[next_index.value()] = true;
    }
    visited_buffer[index] = true;
}