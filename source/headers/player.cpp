#include "player.hpp"
// #include <random> 
#include <stack> 
#include <ctime>

// snz::Player::Player() {}


bool snz::Player::find_solution(snz::Snake snake, snz::Pos food, const Maze& maze){
   
    // Clears the previous solution;
    this->moves = std::stack<snz::DirectionEnum>();
   
    std::stack<snz::Pos> to_explore;
    
    to_explore.push(snake.head());
   
    snz::DirectionEnum possible_directions[] = {
        snz::DirectionEnum::UP,
        snz::DirectionEnum::DOWN,
        snz::DirectionEnum::RIGHT,
        snz::DirectionEnum::LEFT
    };
    
    // Marks if visited 
    std::vector<std::vector<bool>> visited;
    // Snake Start position 
    snz::Pos start_pos = snake.head();
    visited[start_pos.x][start_pos.y] = true; 

    // DFS 
    while(!to_explore.empty()){
    // Start the snake position. 
    snz::Pos current_pos = to_explore.top();
    to_explore.pop();
    // Checks if the current pos is the food.
     if(current_pos.x == food.x && current_pos.y == food.y){
        
        return true;
     }
     
     // Iterate each possible direction
     for(snz::DirectionEnum direction : possible_directions){
        // State the next pos.
        snz::Pos next_pos = current_pos + direction;
        
        // Is the next pos a Wall?
        if(maze[next_pos.x][next_pos.y] == snz::CellEnum::WALL){
           continue;
       // Is the next pos visited?
        } else if (visited[next_pos.x][next_pos.y] == true){
           continue;
       // 
        } else if (snake.is_at_pos(next_pos)) {
           continue; 
        } else {

            to_explore.push(next_pos);
            visited[next_pos.x][next_pos.y] = true; 
        }
 
     }

    }


   return false;
}


snz::DirectionEnum snz::Player::next_move(){
    if(!this->moves.empty()){
        snz::DirectionEnum next = this->moves.top();
        this->moves.pop();
        return next; 
    }

    return random_move();
}

snz::DirectionEnum snz::Player::random_move(){
     
    // Select a random direction. 
    int random = rand() % 4;
    return static_cast<snz::DirectionEnum>(random); 

}

