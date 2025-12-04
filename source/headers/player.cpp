#include "player.hpp"
#include "common.hpp"
// #include <random> 
#include <stack> 
#include <ctime>

 snz::Player::Player(snz::PlayerEnum sol_method) {
       method = sol_method;
 }


bool snz::Player::find_solution(snz::Snake snake, snz::Pos food, const Maze& maze){
   
    // Clears the previous solution;
    this->moves = std::vector<snz::DirectionEnum>();
   
    std::stack<std::vector<snz::DirectionEnum>> to_explore;
    
    to_explore.push({});
   
    // Array with the directions to be tested. 
    snz::DirectionEnum possible_directions[] = {
        snz::DirectionEnum::UP,
        snz::DirectionEnum::DOWN,
        snz::DirectionEnum::RIGHT,
        snz::DirectionEnum::LEFT
    };
    
    // Marks if visited 
    std::vector<std::vector<bool>> visited;
    visited.resize(maze.height());
    for (auto &vec : visited) vec.resize(maze.width());
    // Snake Start position 
    snz::Pos start_pos = snake.head();
    visited[start_pos.y][start_pos.x] = true; 

    // DFS 
    while(!to_explore.empty()){
    // Start the snake position. 
    std::vector<snz::DirectionEnum> current_path = to_explore.top();
    to_explore.pop();

    snz::Snake cp_snake(snake);
    for (snz::DirectionEnum dir : current_path)
        cp_snake.move(dir);

    snz::Pos current_pos = cp_snake.head();

    // Checks if the current pos is the food.
     if(current_pos.x == food.x && current_pos.y == food.y){
        this->moves = current_path;
        return true;
     }
     
     // Iterate each possible direction
     for(snz::DirectionEnum direction : possible_directions){
        // State the next pos.
        snz::Pos next_pos = current_pos + direction;
        
        // Is the next pos a Wall?
        if(maze[next_pos.y][next_pos.x] == snz::CellEnum::WALL){
           continue;
       // Is the next pos visited?
        } else if (visited[next_pos.y][next_pos.x]){
           continue;
       // Is the next pos a Snake part?
        } else if (cp_snake.is_at_pos(next_pos)) {
           continue;
        } else if(next_pos == cp_snake.head() - cp_snake.facing_dir()){
            continue;
        } else {
            std::vector<snz::DirectionEnum> next_path(current_path);
            next_path.push_back(direction);
            to_explore.push(next_path);
            visited[next_pos.y][next_pos.x] = true; 
        }
 
     }

    }


   return false;
}


snz::DirectionEnum snz::Player::next_move(snz::Snake snake, const Maze& maze){
    if(!this->moves.empty()){
        snz::DirectionEnum next = this->moves.front();
        this->moves.erase(this->moves.begin());
        return next; 
    }

    return random_move( snake, maze); 
}

size_t snz::Player::moves_left() const{
    return this->moves.size();
}

snz::DirectionEnum snz::Player::random_move(snz::Snake snake, const Maze& maze){
    // return snz::DirectionEnum::UP;
     std::vector<snz::DirectionEnum> possible_directions = {
        snz::DirectionEnum::UP,
        snz::DirectionEnum::DOWN,
        snz::DirectionEnum::RIGHT,
        snz::DirectionEnum::LEFT
    }; 
     
    for(size_t i = 0; i < possible_directions.size(); ++i){
        snz::DirectionEnum direction = possible_directions[i];
        // State the next pos.
        snz::Pos next_pos = snake.head() + direction;
        
        // Is the next pos a Wall?
        if (!(maze[next_pos.y][next_pos.x] == snz::CellEnum::WALL)){
            
            continue;
        // Is the next pos a Snake part?
        } else if (!snake.is_at_pos(next_pos)) {
            continue; 
        } else if(!(next_pos == snake.head() - snake.facing_dir())){
            continue;
        } else {
            possible_directions.erase(std::begin(possible_directions) + i);
            i--;
        }
 
     }
    
    // Select a random direction. 

    int random = rand() % possible_directions.size();
    return possible_directions[random]; 

}

