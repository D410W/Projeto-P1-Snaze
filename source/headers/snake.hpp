#pragma once

#include <list>

namespace snz {

struct Pos {
  int x;
  int y;
};

class Snake {
  std::list<Pos> parts; //!< Snake parts' positions.
  
public:
  Snake();
  
  void walk(DirectionEnum dir, bool ate = false);

  std::pair<int,int> head(); //!< Returns the position of the snake's head.
  std::pair<int,int> tail(); //!< Returns the position of the snake's tail.
  int length(); //!< Returns the snake's length.
  
  void respawn(Pos);
  
  // std::array<bool, 4> available_positions();
  
}; 

}// namespace snz
