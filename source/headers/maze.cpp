#include "maze.hpp"

snz::Maze::Maze(const std::vector<CellEnum> &maze_vec, int p_height, int p_width, snz::Pos p_spawn_pos) :
  t_cells(maze_vec), t_height(p_height), t_width(p_width), t_spawn_position(p_spawn_pos) {}

std::span<const snz::CellEnum> snz::Maze::operator[](size_t index) const {
  return std::span<const CellEnum>(
    t_cells.data() + (index) * t_width,
    t_cells.data() + (index + 1) * t_width
  );
}

const snz::CellEnum& snz::Maze::operator[](Pos position) const {
  return t_cells[position.y * t_width + position.x];
}

void snz::Maze::draw(std::vector<std::vector<std::string>> &buffer) const {

  buffer.resize(t_height);
  
  for (int i = 0; i < t_height; ++i) {
    buffer[i].resize(t_width);
    
    for (int j = 0; j < t_width; ++j) {
      std::string toout;
      
      switch ((*this)[i][j]) {
      case snz::CellEnum::WALL:
        toout = "█";
        break;
      case snz::CellEnum::FREE:
        toout = " ";
        break;
      case snz::CellEnum::INV_WALL:
        toout = " ";
        break;
      }
      
      buffer[i][j] = toout;
    }
  }
  
}

[[nodiscard]] int snz::Maze::height() const { return t_height; }
[[nodiscard]] int snz::Maze::width() const { return t_width; }
[[nodiscard]] snz::Pos snz::Maze::spawn_position() const { return t_spawn_position; }
