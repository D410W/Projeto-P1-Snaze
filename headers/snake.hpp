#pragma once

#include "common.hpp"
#include "tcolor.hpp"

#include <list>
#include <vector>

namespace snz {

class Snake {
  std::list<Pos> t_parts; //!< Snake parts' positions.
  
  DirectionEnum facing_direction{ DirectionEnum::NONE };
  
public:
  Snake();
  Snake(const Snake& other);
  
  /// Treat the new snake position after death. 
  void respawn(Pos);

  /// Move the snake and increase its body if ate.
  void move(DirectionEnum dir, bool ate = false);

  DirectionEnum facing_dir() const; //!< Returns the Snake's forward direction.
  int length() const; //!< Returns the Snake's length.
  Pos head() const; //!< Returns the position of the Snake's head.
  Pos tail() const; //!< Returns the position of the Snake's tail.
  bool is_at_pos(const Pos position) const; //!< Checks if there's a snake part in that position.
  
  void draw(std::vector<std::vector<std::string>> &render_buffer, std::pair<short, short> color = {TColor::GREEN, TColor::BRIGHT_GREEN}) const;
  
  // std::array<bool, 4> available_positions();
  
};

} // namespace snz
