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
   

  
  /*!
   * @brief Choose the algorithm based on player method. 
   * @param snake The snake and your atributes. 
   * @param food Food position.
   * @param maze Current "map". 
   */
  bool find_solution(snz::Snake snake, snz::Pos food, const snz::Maze& maze);

  
  /*!
   * @brief A algorithm that implements a combination of BFS and DFS. 
   * @param snake The snake and your atributes. 
   * @param food Food position.
   * @param maze Current "map". 
   * @param iter Iterator.
   */
  bool absolute_solution(snz::Snake snake, snz::Pos food, const Maze& maze, int iter = 0);

  /*!
   * @brief Implements a BFS/DFS algorithm to find the path. 
   * @param snake The snake and your atributes. 
   * @param food Food position.
   * @param maze Current "map". 
   */
  bool breadth_depth_solution(snz::Snake snake, snz::Pos food, const snz::Maze& maze, bool breadth = false);
    
  /*!
   * @brief Returns the next snake movement. 
   * @param snake The snake and your atributes. 
   * @param maze Current "map". 
   */
  snz::DirectionEnum next_move(snz::Snake snake, const Maze& maze);

  /*!
   * @brief Returns how many movements left.
   */
   size_t moves_left() const;


   /*!
   * @brief Generates a new random movement.
   * @param snake The snake and your atributes. 
   * @param maze Current "map". 
   */
  snz::DirectionEnum random_move(const snz::Snake &snake, const Maze& maze);
 
};

}
