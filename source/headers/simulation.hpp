#pragma once

#include "common.hpp"
#include "snake.hpp"
// #include "player.hpp"

#include <filesystem>
#include <vector>
#include <optional>

using Error = std::optional<std::string>;

using Maze = std::vector<std::vector<snz::CellEnum>>;

namespace snz {

class SnazeSimulation {
public:
  std::vector<Maze> mazes;
private:
  std::vector<std::string> render_buffer;

  // Player player;
  Snake snake;
  Pos spawn_pos;
  
  Pos apple_pos;
  
  int lives;
  int apples;
  
  int lives_left;
  int apples_left;
  
public:
  SnazeSimulation(PlayerEnum);
  
  Error load_file(std::filesystem::path);
  
  void update();
  void render() const;
  
  bool is_over() const;
  
};

} // namespace snz
