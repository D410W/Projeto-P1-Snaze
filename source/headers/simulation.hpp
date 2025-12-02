#pragma once

#include "common.hpp"
#include "snake.hpp"
#include "maze.hpp"
#include "running.hpp"
// #include "player.hpp"

#include <filesystem>
#include <vector>
#include <optional>
#include <chrono>

using Error = std::optional<std::string>;

using TimePoint = std::chrono::time_point<std::chrono::steady_clock>;
using TimeDuration = std::chrono::steady_clock::duration;
using Milliseconds = std::chrono::milliseconds;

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
  
  TimePoint start_time;
  TimePoint end_time;
  TimeDuration elapsed_time;
  Milliseconds elapsed_ms;
  Milliseconds target_ms;
  Milliseconds wait_ms;
  
public:
  SnazeSimulation(RunningOptions);
  
  Error load_file(std::filesystem::path);
  
  void update();
  void render();
  void wait();
  
  bool is_over() const;
  
};

} // namespace snz
