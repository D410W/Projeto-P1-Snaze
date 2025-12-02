#pragma once 

#include<ctime>
#include "maze.hpp"
#include "snake.hpp"
#include "common.hpp"
#include "simulation.hpp"
#include <stack> 


namespace snz {
class Player {  
private: 
   std::stack<snz::DirectionEnum> moves;
   
public:
  Player();

  bool find_solution(snz::Snake snake, snz::Pos food, const snz::Maze& maze);

  snz::DirectionEnum next_move();

  snz::DirectionEnum random_move();
 
};
} 