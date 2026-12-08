//
// Created by Steve Wheeler on 17/08/2023.
//
#include "Grid.hpp"
#include <optional>

Grid::Grid()
{
}

void Grid::Update()
{
    auto func = [&](size_t i) {
        auto block_type = grid_squares[i].block_type;
        if (block_type == BlockType::EMPTY || visited_buffer[i])
            return;
        if (block_type == SAND)
        {
            updateSandBlock(i);
        }
        else if (block_type == WATER)
        {
            updateWaterBlock(i);
        }
    };
    visited_buffer.fill(false);
    for (size_t ROW = GRID_HEIGHT; ROW-- > 0;)
    {
        auto left = (ROW + frame_count) % 2 == 0;
        if (left)
        {
            for (size_t COL = GRID_WIDTH; COL-- > 0;)
            {
                func(GridPosToIndex(COL, ROW));
            }
        }
        else
        {
            for (size_t COL = 0; COL < GRID_WIDTH; ++COL)
            {
                func(GridPosToIndex(COL, ROW));
            }
        }
    }
    ++frame_count;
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
    grid_squares[idx].is_falling = false;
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

bool Grid::canSandEnter(int target_index) const
{
    const auto target_type = grid_squares[target_index].block_type;
    return target_type == EMPTY || (target_type == WATER && !visited_buffer[target_index]);
}

void Grid::moveSandTo(int from_index, int to_index)
{
    if (grid_squares[to_index].block_type == EMPTY)
    {
        grid_squares[from_index].block_type = EMPTY;
        grid_squares[from_index].color = block_colors[EMPTY];
        grid_squares[from_index].is_falling = false;

        grid_squares[to_index].block_type = SAND;
        grid_squares[to_index].color = block_colors[SAND];
        grid_squares[to_index].is_falling = true;
        visited_buffer[to_index] = true;
        return;
    }

    // Target is WATER: push water sideways to an EMPTY neighbor if one exists, otherwise swap
    const auto to_pos = IndexToGridPos(to_index);
    const auto from_pos = IndexToGridPos(from_index);
    const int to_x = static_cast<int>(to_pos.x);
    const int to_y = static_cast<int>(to_pos.y);
    const int from_x = static_cast<int>(from_pos.x);
    const int from_y = static_cast<int>(from_pos.y);

    auto findEmptySide = [&](int x, int y) -> std::optional<int> {
        bool left_ok = (x - 1 >= 0) && (GetBlockAtPos(x - 1, y).block_type == EMPTY);
        bool right_ok = (x + 1 < GRID_WIDTH) && (GetBlockAtPos(x + 1, y).block_type == EMPTY);
        if (left_ok && right_ok)
        {
            int next_x = (GetRandomValue(0, 1) == 0) ? (x - 1) : (x + 1);
            return GridPosToIndex(next_x, y);
        }
        if (left_ok)
            return GridPosToIndex(x - 1, y);
        if (right_ok)
            return GridPosToIndex(x + 1, y);
        return std::nullopt;
    };

    std::optional<int> displace_index = findEmptySide(to_x, to_y);
    if (!displace_index.has_value())
    {
        displace_index = findEmptySide(from_x, from_y);
    }

    if (displace_index.has_value())
    {
        grid_squares[displace_index.value()].block_type = WATER;
        grid_squares[displace_index.value()].color = block_colors[WATER];
        grid_squares[displace_index.value()].is_falling = false;
        visited_buffer[displace_index.value()] = true;

        grid_squares[from_index].block_type = EMPTY;
        grid_squares[from_index].color = block_colors[EMPTY];
        grid_squares[from_index].is_falling = false;
    }
    else
    {
        grid_squares[from_index].block_type = WATER;
        grid_squares[from_index].color = block_colors[WATER];
        grid_squares[from_index].is_falling = false;
        visited_buffer[from_index] = true;
    }

    grid_squares[to_index].block_type = SAND;
    grid_squares[to_index].color = block_colors[SAND];
    grid_squares[to_index].is_falling = true;
    visited_buffer[to_index] = true;
}

void Grid::updateSandBlock(int index)
{
    auto current_pos = Grid::IndexToGridPos(index);
    int x = static_cast<int>(current_pos.x);
    int next_grid_y = static_cast<int>(current_pos.y) + 1;

    if (next_grid_y >= Grid::GRID_HEIGHT)
    {
        grid_squares[index].is_falling = false;
        return;
    }

    int down_index = GridPosToIndex(x, next_grid_y);
    if (canSandEnter(down_index))
    {
        moveSandTo(index, down_index);
        return;
    }

    // Only try diagonal movement if the cell below is resting
    if (!grid_squares[down_index].is_falling)
    {
        int left_x = x - 1;
        int right_x = x + 1;
        bool diag_left_possible = (left_x >= 0) && canSandEnter(GridPosToIndex(left_x, next_grid_y));
        bool diag_right_possible = (right_x < Grid::GRID_WIDTH) && canSandEnter(GridPosToIndex(right_x, next_grid_y));

        if (diag_left_possible && diag_right_possible)
        {
            int next_x = (GetRandomValue(0, 1) == 0) ? left_x : right_x;
            moveSandTo(index, GridPosToIndex(next_x, next_grid_y));
            return;
        }
        if (diag_left_possible)
        {
            moveSandTo(index, GridPosToIndex(left_x, next_grid_y));
            return;
        }
        if (diag_right_possible)
        {
            moveSandTo(index, GridPosToIndex(right_x, next_grid_y));
            return;
        }
    }

    grid_squares[index].is_falling = false;
}

void Grid::updateWaterBlock(int index)
{
    auto current_pos = Grid::IndexToGridPos(index);
    int x = static_cast<int>(current_pos.x);
    int y = static_cast<int>(current_pos.y);
    int next_grid_y = y + 1;

    auto moveWaterTo = [&](int next_index, bool falling) {
        grid_squares[index].block_type = EMPTY;
        grid_squares[index].color = block_colors[EMPTY];
        grid_squares[index].is_falling = false;

        grid_squares[next_index].block_type = WATER;
        grid_squares[next_index].color = block_colors[WATER];
        grid_squares[next_index].is_falling = falling;
        visited_buffer[next_index] = true;
    };

    if (next_grid_y < Grid::GRID_HEIGHT)
    {
        // Try straight down
        if (GetBlockAtPos(x, next_grid_y).block_type == EMPTY)
        {
            moveWaterTo(GridPosToIndex(x, next_grid_y), true);
            return;
        }

        // Try diagonally down
        int left_x = x - 1;
        int right_x = x + 1;
        bool diag_left_possible = (left_x >= 0) && (GetBlockAtPos(left_x, next_grid_y).block_type == EMPTY);
        bool diag_right_possible =
            (right_x < Grid::GRID_WIDTH) && (GetBlockAtPos(right_x, next_grid_y).block_type == EMPTY);

        if (diag_left_possible && diag_right_possible)
        {
            int next_x = (GetRandomValue(0, 1) == 0) ? left_x : right_x;
            moveWaterTo(GridPosToIndex(next_x, next_grid_y), true);
            return;
        }
        if (diag_left_possible)
        {
            moveWaterTo(GridPosToIndex(left_x, next_grid_y), true);
            return;
        }
        if (diag_right_possible)
        {
            moveWaterTo(GridPosToIndex(right_x, next_grid_y), true);
            return;
        }

        // Scan left and right (stopping at SAND/bounds) for the nearest drop (EMPTY below)
        int left_drop_dist = 0;
        if (left_x >= 0 && GetBlockAtPos(left_x, y).block_type == EMPTY)
        {
            for (int lx = left_x; lx >= 0; --lx)
            {
                if (GetBlockAtPos(lx, y).block_type == SAND)
                    break;
                if (GetBlockAtPos(lx, next_grid_y).block_type == EMPTY)
                {
                    left_drop_dist = x - lx;
                    break;
                }
            }
        }

        int right_drop_dist = 0;
        if (right_x < Grid::GRID_WIDTH && GetBlockAtPos(right_x, y).block_type == EMPTY)
        {
            for (int rx = right_x; rx < Grid::GRID_WIDTH; ++rx)
            {
                if (GetBlockAtPos(rx, y).block_type == SAND)
                    break;
                if (GetBlockAtPos(rx, next_grid_y).block_type == EMPTY)
                {
                    right_drop_dist = rx - x;
                    break;
                }
            }
        }

        if (left_drop_dist > 0 && right_drop_dist > 0)
        {
            int next_x;
            if (left_drop_dist < right_drop_dist)
                next_x = x - 1;
            else if (right_drop_dist < left_drop_dist)
                next_x = x + 1;
            else
                next_x = (GetRandomValue(0, 1) == 0) ? (x - 1) : (x + 1);
            moveWaterTo(GridPosToIndex(next_x, y), false);
            return;
        }
        if (left_drop_dist > 0)
        {
            moveWaterTo(GridPosToIndex(x - 1, y), false);
            return;
        }
        if (right_drop_dist > 0)
        {
            moveWaterTo(GridPosToIndex(x + 1, y), false);
            return;
        }
    }

    grid_squares[index].is_falling = false;
}