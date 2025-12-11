#include "player.hpp"
#include "common.hpp"
#include <deque> 
#include <ctime>
#include <unordered_map>

struct TupleHash { // used in the memory hashtable which is indexed by tuple{head_pos, tail_pos, facing_dir}.
    std::size_t operator()(const std::tuple<snz::Pos, snz::Pos, snz::DirectionEnum>& k) const {
        std::size_t h1 = std::hash<int>{}(get<0>(k).x ^ get<0>(k).y);
        std::size_t h2 = std::hash<int>{}(get<1>(k).x ^ get<1>(k).y);
        std::size_t h3 = std::hash<int>{}((int)get<2>(k));
        
        return h1 ^ (h2 << 1) ^ (h3 << 2);
    }
};

snz::Player::Player(snz::PlayerEnum sol_method) {
    method = sol_method;
}

bool snz::Player::breadth_depth_solution(snz::Snake snake, snz::Pos food, const Maze& maze, bool breadth) {
   // Clears the previous solution;
    this->moves = std::vector<snz::DirectionEnum>();
    
    std::deque<std::vector<snz::DirectionEnum>> to_explore;
    
    to_explore.push_back({});
   
    // Array with the directions to be tested. 
    snz::DirectionEnum possible_directions[] = {
        snz::DirectionEnum::UP,
        snz::DirectionEnum::DOWN,
        snz::DirectionEnum::RIGHT,
        snz::DirectionEnum::LEFT
    };
    
    // Marks if visited 
    std::vector<std::vector< std::array<bool,4> >> visited;
    visited.resize(maze.height());
    for (auto &vec : visited) vec.resize(maze.width());
    // Snake Start position 
    // snz::Pos start_pos = snake.head();
    // visited[start_pos.y][start_pos.x] = true; 

    // DFS/BFS
    while(!to_explore.empty()){
        // Start the snake position. 
        std::vector<snz::DirectionEnum> current_path = (breadth ? to_explore.front() : to_explore.back());
        (breadth ? to_explore.pop_front() : to_explore.pop_back());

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
            } else if (visited[next_pos.y][next_pos.x][(int)direction]){
                continue;
                // Is the next pos a Snake part?
            } else if (cp_snake.is_at_pos(next_pos) && cp_snake.tail() != next_pos) { // skips the snake's tail, since it'll go away if the snake moves.
                continue;
            } else if(next_pos == cp_snake.head() - cp_snake.facing_dir()){
                continue;
            } else {
                std::vector<snz::DirectionEnum> next_path(current_path);
                next_path.push_back(direction);
                to_explore.push_back(next_path);
                visited[next_pos.y][next_pos.x][(int)direction] = true; 
            }
    
        }

    }

   return false; 
}

#include <iostream>

bool snz::Player::absolute_solution(snz::Snake snake, snz::Pos food, const Maze& maze, int iter) {
    // Clears the previous solution;
    this->moves = std::vector<snz::DirectionEnum>();
    
    bool breadth;
    bool check_exit; // check if the found solution doesn't kill the snake later.
    bool better_mem; // use the map<head_pos, tail_pos, facing_dir>.
    
    // std::cout << iter << '\n';
    
    breadth = iter % 2 == 0;
    check_exit = iter < 4;
    better_mem = (iter/2 % 2) == 0;
    
    // 0 true  true  false //
    // 1 false true  false //
    // 2 true  true  true  //
    // 3 false true  true  //
    // 4 true  false false //
    // 5 false false false //
    // 6 true  false true  //
    // 7 false false true  //
    
    // /* if (iter < 4) */ std::cout << iter << '\n';
    
    if (iter > 7) return false;
    
    std::deque<std::vector<snz::DirectionEnum>> to_explore; // would be better as a tree
    
    to_explore.push_back({});
   
    // Array with the directions to be tested. 
    snz::DirectionEnum possible_directions[] = {
        snz::DirectionEnum::UP,
        snz::DirectionEnum::DOWN,
        snz::DirectionEnum::RIGHT,
        snz::DirectionEnum::LEFT
    };
    
    // Marks if visited 
    std::vector<std::vector< std::array<bool,4> >> visited;
    std::unordered_map<std::tuple<snz::Pos, snz::Pos, snz::DirectionEnum>, bool, TupleHash> visited_tail;
        
    visited.resize(maze.height());
    for (auto &vec : visited) vec.resize(maze.width());

    while(!to_explore.empty()){
        // Start the snake position. 
        std::vector<snz::DirectionEnum> current_path = (breadth ? to_explore.front() : to_explore.back());
        (breadth ? to_explore.pop_front() : to_explore.pop_back());

        snz::Pos last_plus_1;

        snz::Snake cp_snake(snake);
        for (int i = 0; i < current_path.size(); ++i) {
            if (i + 2 == current_path.size()) last_plus_1 = cp_snake.tail();
            cp_snake.move(current_path[i]);
        }

        snz::Pos current_pos = cp_snake.head();

        // Checks if the current pos is the food.
        if(current_pos == food){
            cp_snake.add_to_tail(last_plus_1);
            if (check_exit && !absolute_solution(cp_snake, cp_snake.tail(), maze, 4)) {
                continue; // If it doesn't find an exit, eliminates this branch.
            }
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
            } else if (!better_mem && visited[next_pos.y][next_pos.x][(int)direction]){
                continue;
                // Is the next pos a Snake part?
            } else if (better_mem && visited_tail[{next_pos, cp_snake.tail(), direction}]){
                continue;
            } else if (cp_snake.is_at_pos(next_pos) && cp_snake.tail() != next_pos) { // skips the snake's tail, since it'll go away if the snake moves.
                continue;
            } else if(next_pos == cp_snake.head() - cp_snake.facing_dir()){
                continue;
            } else {
                std::vector<snz::DirectionEnum> next_path(current_path);
                next_path.push_back(direction);
                to_explore.push_back(next_path);
                
                if (better_mem) {
                    visited_tail[{next_pos, cp_snake.tail(), direction}] = true;
                } else {
                    visited[next_pos.y][next_pos.x][(int)direction] = true;
                }
            }
    
        }

    }
    
    // std::cout << "didnt find\n";

    return absolute_solution(snake, food, maze, iter+1); 
}

bool snz::Player::find_solution(snz::Snake snake, snz::Pos food, const Maze& maze){
    
    using snz::PlayerEnum;
    
    switch (method) {
    case PlayerEnum::BACKTRACKING:
        return breadth_depth_solution(snake, food, maze, false);
    case PlayerEnum::SHORTEST:
        return breadth_depth_solution(snake, food, maze, true);
    case PlayerEnum::ABSOLUTE:
        return absolute_solution(snake, food, maze);
    default:
        return false;
    }
}


snz::DirectionEnum snz::Player::next_move(snz::Snake snake, const Maze& maze){
    if(!this->moves.empty()){
        snz::DirectionEnum next = this->moves.front();
        this->moves.erase(this->moves.begin());
        return next; 
    }

    return random_move( snake, maze); 
}

size_t snz::Player::moves_left() const {
    return this->moves.size();
}

snz::DirectionEnum snz::Player::random_move(const snz::Snake &snake, const Maze& maze){
    // return snz::DirectionEnum::UP;
     std::vector<snz::DirectionEnum> directions = {
        snz::DirectionEnum::UP,
        snz::DirectionEnum::DOWN,
        snz::DirectionEnum::RIGHT,
        snz::DirectionEnum::LEFT
    };
    
    std::array<bool, 4> possible_dirs;
    possible_dirs.fill(true);
     
    for (size_t i = 0; i < 4; ++i) {
        snz::DirectionEnum direction = directions[i];
        // State the next pos.
        snz::Pos next_pos = snake.head() + direction;
        
        // Is the next pos a Wall?
        if (maze[next_pos.y][next_pos.x] == snz::CellEnum::WALL) {
            // std::cout << "direction: " << (int)direction << " is wall.\n";
            possible_dirs[i] = false;
        } else if (snake.is_at_pos(next_pos) && snake.tail() != next_pos) {
            // std::cout << "direction: " << (int)direction << " is snake.\n";
            possible_dirs[i] = false;
        } else if (next_pos == snake.head() - snake.facing_dir()) {
            // std::cout << "direction: " << (int)direction << " is, back.\n";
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

