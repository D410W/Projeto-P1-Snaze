#pragma once

#include <cstdint>
#include <optional>
#include <string_view>

namespace snz {




enum class DirectionEnum {
  NONE = 0,
  UP,
  DOWN,
  LEFT,
  RIGHT,
};

/// 'x, y' Position struct used for better positions manipulation. 
struct Pos {
  int x;
  int y;
  
  Pos operator+(DirectionEnum rhs) const;
  Pos operator-(DirectionEnum rhs) const;
  
  bool operator==(Pos rhs) const;
};

/// Snake-player enum which dictates which pathfinding algorithm is being used. 
enum class PlayerEnum {
  RANDOM = 0,
  BACKTRACKING,
  SHORTEST,
  ABSOLUTE,
  ASTAR,
};

/// 'Maze cell' enum. Stores what's in a specific position.
enum class CellEnum : std::uint8_t {
    FREE = 0, //!< A free empty cell.
    WALL,     //!< A wall inside the maze.
    INV_WALL, //!< An invisible wall, to support irregular shape mazes.
};


std::optional<int> string_to_integer(const std::string_view str_num);

} // namespace snz
