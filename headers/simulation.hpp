#pragma once

#include "common.hpp"
#include "snake.hpp"
#include "maze.hpp"
#include "running.hpp"
 #include "player.hpp"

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
private:
  enum class GameState : std::uint8_t {
    WELCOME = 0,
    PLAYING,
    WAITING,
    END
  };

  std::vector<std::vector<std::string>> t_render_buffer; //!< Used by the other classes to render the maze.
  
  std::vector<Maze> t_mazes;
  size_t active_maze{ 0 };
  
  Player player;
  Snake t_snake;
  
  Pos apple_pos;
  
  int lives;
  int apples;
  
  int lives_left;
  int apples_left;
  
  int lives_max;
  int apples_max; 

  GameState game_state{GameState::WELCOME}; 

  TimePoint start_time;
  TimePoint end_time;
  TimeDuration elapsed_time;
  TimeDuration target_time;
  TimeDuration wait_time;
  Milliseconds wait_ms;
  
public:
  SnazeSimulation(RunningOptions);
  
  Error load_file(std::filesystem::path);
  
  void snake_eat();

  void spawn_apple();

  void process_events();
  void update();
  void render();
  void wait();
  
  bool is_over() const;
  
};

} // namespace snz
