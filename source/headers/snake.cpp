#include "snake.hpp"

snz::Snake::Snake() {
  // initialize the snake's head.
  this->t_parts.push_back( snz::Pos{0, 0} );
}

snz::Snake::Snake(const Snake& other) : t_parts(other.t_parts) {}

void snz::Snake::respawn(Pos spawn) {
  
  for (Pos &part : t_parts) {
    part = spawn;
  }
  
}

void snz::Snake::move(DirectionEnum dir, bool ate) {
  if (ate) {
    t_parts.push_front(t_parts.front());
  } else if (t_parts.size() > 1) {
    // push the body forward starting from the tail, excluding the head:
    auto end_itr = t_parts.end();
    
    for (auto itr = std::prev(end_itr); itr != t_parts.begin(); --itr) {
      auto prev_itr = std::prev(itr);
      
      *(itr) = *(prev_itr); // current body part receives the next body part's position.
    }
    
  }
  
  auto head = t_parts.begin();
  *head = *head + dir;
}

snz::Pos snz::Snake::head() const { return t_parts.front(); }
snz::Pos snz::Snake::tail() const { return t_parts.back(); }
int snz::Snake::length() const { return t_parts.size(); }

snz::DirectionEnum snz::Snake::facing_dir() const {
  
  auto first = t_parts.begin();
  
  snz::Pos head = *first;
  snz::Pos head_prev = *std::next(first);
  
  int diff_x = head.x - head_prev.x;
  int diff_y = head.y - head_prev.y;
  
  switch (diff_x) {
  case 1:
    return snz::DirectionEnum::RIGHT;
    break;
  case -1:
    return snz::DirectionEnum::LEFT;
    break;
  default:
    switch (diff_y) {
    case 1:
      return snz::DirectionEnum::UP;
      break;
    case -1:
      return snz::DirectionEnum::DOWN;
      break;
    default:
      return snz::DirectionEnum::NONE;
    }
  }
  
}

bool snz::Snake::is_at_pos(Pos position) const {
  for (const Pos &sp : t_parts) {
    if (sp == position) return true;
  }
  return false;
}

#include "tcolor.hpp"

void snz::Snake::draw(std::vector<std::vector<std::string>> &render_buffer) const {
  for (auto itr = t_parts.begin(); itr != t_parts.end(); ++itr) {
    const Pos &part = *itr;
    render_buffer[part.y][part.x] = TColor::colorize("█",
                                                     TColor::BRIGHT_GREEN);
  }
}
