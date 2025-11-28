#pragma once

#include "common.hpp"

#include <list>

namespace snz {

class Snake {
  std::list<Pos> parts; //!< Snake parts' positions.
  
public:
  Snake();
  
  void respawn(Pos);
  void walk(DirectionEnum dir, bool ate = false);

  Pos head() const; //!< Returns the position of the snake's head.
  Pos tail() const; //!< Returns the position of the snake's tail.
  int length() const; //!< Returns the snake's length.
  DirectionEnum facing_dir() const;
  
  void draw() const;
  
  // std::array<bool, 4> available_positions();
  
};

} // namespace snz
