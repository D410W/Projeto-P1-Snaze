#pragma once 

#include<ctime>
#include "snake.hpp"
#include "common.hpp"
#include <stack> 

class Player {
  
  private: 
   std::stack<DirectEnum> moves;
   
  public:                                            

   Player(); 

   

   virtual bool find_solution(snz::Snake, snz::Pos);
    DirectEnum next_move();

    DirectEnum random_move();
 
};
 
class RandomPlayer : Player {
  
    bool find_solution(snz::Snake, snz::Pos);
    DirectEnum next_move();

};

class BacktrackingPlayer : Player {
   
    bool find_solution(snz::Snake, snz::Pos);
    DirectEnum next_move();

}; 

class StarPlayer : Player {

    bool find_solution(snz::Snake, snz::Pos);
    DirectEnum next_move();

};