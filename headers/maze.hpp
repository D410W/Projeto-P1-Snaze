#pragma once

#include "common.hpp"

#include <vector>
#include <span>
#include <string>

namespace snz {

/// Maze class which stores the maze's relevant data.
class Maze {
private:
  std::vector<CellEnum> t_cells; //!< CellEnum vector storing the Maze's cells.
  
  size_t t_height; //!< Maze's height.
  size_t t_width; //!< Maze's width.
  
  Pos t_spawn_position;

public:
  Maze(const std::vector<CellEnum> &maze_vec, int height, int width, Pos spawn_pos);
  
  /// Overload of the operator[] so that the Maze class can have it's elements accessed as: maze[line][column]
  std::span<const CellEnum> operator[](size_t line) const;

  /// Overload of the opeartor[] so that a Maze's cell may be directly checked with the 'Pos' struct.
  const CellEnum& operator[](Pos position) const;
  
  /// Draw method which renders the Maze.
  void draw(std::vector<std::vector<std::string>> &buffer) const;
  
  [[nodiscard]] int height() const; //!< Access to the Maze's height.
  [[nodiscard]] int width() const; //!< Access to the Maze's width.
  [[nodiscard]] Pos spawn_position() const; //!< Access to the Maze's default spawn position.
  
};

} // namespace snz
