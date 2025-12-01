#pragma once

#include "common.hpp"

#include <list>

namespace snz {

class Snake {
  std::list<Pos> t_parts; //!< Snake parts' positions.
  
public:
  Snake();
  Snake(const Snake& other);
  
  void respawn(Pos);
  void walk(DirectionEnum dir, bool ate = false);

  DirectionEnum facing_dir() const; //!< Returns the Snake's forward direction.
  int length() const; //!< Returns the Snake's length.
  Pos head() const; //!< Returns the position of the Snake's head.
  Pos tail() const; //!< Returns the position of the Snake's tail.
  bool is_at_Snake(const Pos position) const; //!< Checks if there's a snake part in that position.
  
  void draw() const;
  
  // std::array<bool, 4> available_positions();
  
};

} // namespace snz
