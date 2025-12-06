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
        if(current_pos == food){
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

#include <iostream>

snz::DirectionEnum snz::Player::random_move(snz::Snake snake, const Maze& maze){
    // return snz::DirectionEnum::UP;
     std::vector<snz::DirectionEnum> directions = {
        snz::DirectionEnum::UP,
        snz::DirectionEnum::DOWN,
        snz::DirectionEnum::RIGHT,
        snz::DirectionEnum::LEFT
    }; 
    
    std::array<bool, 4> possible_dirs;
    possible_dirs.fill(true);
     
    for(size_t i = 0; i < 4; ++i){
        snz::DirectionEnum direction = directions[i];
        // State the next pos.
        snz::Pos next_pos = snake.head() + direction;
        
        // Is the next pos a Wall?
        if (maze[next_pos.y][next_pos.x] == snz::CellEnum::WALL) {
            // std::cout << "direction: " << (int)direction << " is wall.\n";
            possible_dirs[i] = false;
        } else if (snake.is_at_pos(next_pos)) {
            // std::cout << "direction: " << (int)direction << " is snake.\n";
            possible_dirs[i] = false;
        } else if (next_pos == snake.head() - snake.facing_dir()){
            // std::cout << "direction: " << (int)direction << " is back.\n";
            possible_dirs[i] = false;
        }
 
     }
     
     for (int i = 3; i >= 0; --i) {
        if (!possible_dirs[i]) {
            directions.erase(directions.begin() + i);
        }
     }
    
    // Select a random direction. 
    if (directions.size() == 0)
        return DirectionEnum::NONE;

    int random = rand() % directions.size();
    return directions[random];

}

