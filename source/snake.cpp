#include "snake.hpp"

snz::Snake::Snake() {
  // initialize the snake's head.
  this->t_parts.push_back( snz::Pos{0, 0} );
}

snz::Snake::Snake(const Snake& other) : t_parts(other.t_parts), facing_direction(other.facing_direction) {}

void snz::Snake::respawn(Pos spawn) {
  t_parts.clear();
  t_parts.push_back( spawn );
}

void snz::Snake::move(DirectionEnum dir, bool ate) {
  this->facing_direction = dir;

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

snz::Pos snz::Snake::head(int i) const {
  auto itr = t_parts.begin();
  
  for (; i > 0; --i) {
    if (itr == --t_parts.end()) break;
    ++itr;
  }
  
  return *itr;
}

snz::Pos snz::Snake::tail(int i) const {
  auto itr = --t_parts.end();
  
  for (; i > 0; --i) {
    if (itr == t_parts.begin()) break;
    --itr;
  }
  
  return *itr;
}

void snz::Snake::add_to_tail(snz::Pos p) { t_parts.push_back(p); }

int snz::Snake::length() const { return t_parts.size(); }

snz::DirectionEnum snz::Snake::facing_dir() const {
  
  return facing_direction;
  
}

bool snz::Snake::is_at_pos(Pos position) const {
  for (const Pos &sp : t_parts) {
    if (sp == position) return true;
  }
  return false;
}

void snz::Snake::draw(std::vector<std::vector<std::string>> &render_buffer, std::pair<short, short> color) const {

  // make the head stand out if surrounded by body

  snz::Pos neighbor;
  int neighbor_counter{ 0 };
  
  for (int i = 1; i < 5; ++i) {
    neighbor = t_parts.front() + static_cast<snz::DirectionEnum>(i);
    
    if (is_at_pos(neighbor)) ++neighbor_counter;
  }
  
  neighbor = t_parts.front();
  if (neighbor_counter >= 2) {
    render_buffer[neighbor.y][neighbor.x] = TColor::colorize("█", TColor::BRIGHT_RED); // renders head with a different color
  } else {
    render_buffer[neighbor.y][neighbor.x] = TColor::colorize("█", color.first); // renders head with the passed color
  }
  
  // same with the tail
  neighbor_counter = 0;
  
  for (int i = 1; i < 5; ++i) {
    neighbor = t_parts.back() + static_cast<snz::DirectionEnum>(i);
    
    if (is_at_pos(neighbor)) {
      ++neighbor_counter;
    }
  }
  
  neighbor = t_parts.back();
  if (neighbor_counter >= 2) {
    render_buffer[neighbor.y][neighbor.x] = TColor::colorize("█", TColor::BRIGHT_RED); // renders head with a different color
  } else {
    render_buffer[neighbor.y][neighbor.x] = TColor::colorize("█", color.first); // renders head with the passed color
  }
  
  // now draw the rest of the body
  
  int counter = 0;
  
  for (auto itr = ++t_parts.begin(); itr != --t_parts.end() && itr != t_parts.end(); ++itr) {
    const Pos &part = *itr;
    if (counter++ % 3 == 0) {
      render_buffer[part.y][part.x] = TColor::colorize("█",
                                                       color.first);
      continue;
    }
    render_buffer[part.y][part.x] = TColor::colorize("█",
                                                     color.second);
  }
}
