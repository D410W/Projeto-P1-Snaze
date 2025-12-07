#pragma once 

#include<ctime>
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

  snz::DirectionEnum next_move(snz::Snake snake, const Maze& maze);
  size_t moves_left() const;

  snz::DirectionEnum random_move(snz::Snake snake, const Maze& maze);
 
};

} 
