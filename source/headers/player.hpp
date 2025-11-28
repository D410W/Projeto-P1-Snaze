#pragma once 

#include<ctime>
#include "snake.hpp"
#include "common.hpp"
#include <stack> 

class Player {  
private: 
   std::stack<snz::DirectionEnum> moves;
   
public:
  Player();

  virtual bool find_solution(snz::Snake, snz::Pos);
  snz::DirectionEnum next_move();

  snz::DirectionEnum random_move();
 
};
 
class RandomPlayer : Player {
  
  bool find_solution(snz::Snake, snz::Pos);
  snz::DirectionEnum next_move();

};

class BacktrackingPlayer : Player {
   
  bool find_solution(snz::Snake, snz::Pos);
  snz::DirectionEnum next_move();

}; 

class StarPlayer : Player {

  bool find_solution(snz::Snake, snz::Pos);
  snz::DirectionEnum next_move();

};
