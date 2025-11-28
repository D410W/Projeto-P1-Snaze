#pragma once

#include <cstdint>
#include <optional>
#include <string_view>

namespace snz {

struct Pos {
  int x;
  int y;
};

enum class DirectionEnum {
  NONE = 0,
  UP,
  DOWN,
  LEFT,
  RIGHT,
};

enum class PlayerEnum {
  RANDOM = 0,
  BACKTRACKING,
  BREADTH,
  ASTAR,
};

enum class CellEnum : std::uint8_t {
    FREE = 0, //!< A free empty cell.
    WALL,     //!< A wall inside the maze.
    INV_WALL, //!< An invisible wall, to support irregular shape mazes.
};

std::optional<int> string_to_integer(const std::string_view str_num);

} // namespace snz
