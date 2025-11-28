#include "player.hpp"
#include "snake.hpp"
#include "common.hpp"
#include <random> 
#include <stack> 
#include <ctime>


bool Player::find_solution(snz::Snake, snz::Pos){
    std::stack<snz::DirectionEnum> moves; // Sequence of snake movements.
    
    
}


snz::DirectionEnum Player::next_move(){
    
}

snz::DirectionEnum Player::random_move(){
     
    // Select a random direction. 
    srand(time(0));
    int random = rand() % 4;
    return static_cast<snz::DirectionEnum>(random); 

}

