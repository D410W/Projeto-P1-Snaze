#pragma once 

#include "maze.hpp"
#include "snake.hpp"
#include "common.hpp"
#include <vector>

namespace snz {

class Player {
private: 
   std::vector<snz::DirectionEnum> moves;
   snz::PlayerEnum method;
public:
  Player(snz::PlayerEnum sol_method);

  bool find_solution(snz::Snake snake, snz::Pos food, const snz::Maze& maze);
  bool absolute_solution(snz::Snake snake, snz::Pos food, const Maze& maze, int iter = 0);
  bool breadth_depth_solution(snz::Snake snake, snz::Pos food, const snz::Maze& maze, bool breadth = false);

  snz::DirectionEnum next_move(snz::Snake snake, const Maze& maze);
  size_t moves_left() const;

  snz::DirectionEnum random_move(const snz::Snake &snake, const Maze& maze);
 
};

}
