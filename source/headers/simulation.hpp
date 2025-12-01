#pragma once

#include "common.hpp"
#include "snake.hpp"
#include "maze.hpp"
// #include "player.hpp"

#include <filesystem>
#include <vector>
#include <optional>

using Error = std::optional<std::string>;

namespace snz {

class SnazeSimulation {
public:
  std::vector<Maze> t_mazes;
private:
  std::vector<std::string> t_render_buffer;

  // Player player;
  Snake snake;
  
  Pos apple_pos;
  
  int lives;
  int apples;
  
  int lives_left;
  int apples_left;
  
public:
  SnazeSimulation(PlayerEnum);
  
  Error load_file(std::filesystem::path);
  
  void update();
  void render();
  
  bool is_over() const;
  
};

} // namespace snz
