#include "snake.hpp"

snz::Snake::Snake() {
  // initialize the snake's head.
  this->parts.push_back( snz::Pos{0, 0} );
}

void snz::Snake::walk(DirectionEnum dir, bool ate) {
  if (ate) {
    parts.push_front(parts.front());
  } else if (parts.size() > 1) {
    // push the body forward, excluding the head:
    auto end_itr = parts.end();
    
    for (auto itr = std::prev(end_itr); itr != parts.begin(); ++itr) {
      auto prev_itr = std::prev(itr);
      
      *(itr) = *(prev_itr); // current body part receives the next body part's position.
    }
    
  }
  
  switch (dir) {
  case DirectionEnum::UP:
    ++parts.begin()->y;
    break;
  case DirectionEnum::DOWN:
    --parts.begin()->y;
    break;
  case DirectionEnum::RIGHT:
    ++parts.begin()->x;
    break;
  case DirectionEnum::LEFT:
    --parts.begin()->x;
    break;
  default:
    break;
  }
  
}

snz::Pos snz::Snake::head() const { return parts.front(); }
snz::Pos snz::Snake::tail() const { return parts.back(); }
int snz::Snake::length() const { return parts.size(); }

void snz::Snake::respawn(Pos spawn) {
  
  for (Pos &part : parts) {
    part = spawn;
  }
  
}

snz::DirectionEnum snz::Snake::facing_dir() const {
  
  auto first = parts.begin();
  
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

void snz::Snake::draw() const {

}
