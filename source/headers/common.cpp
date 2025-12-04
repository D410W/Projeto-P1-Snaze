#include "common.hpp"

#include <string>

snz::Pos snz::Pos::operator+(snz::DirectionEnum rhs) const {
  switch (rhs) {
  case snz::DirectionEnum::NONE:
    return snz::Pos{this->x, this->y};
  case snz::DirectionEnum::UP:
    return snz::Pos{this->x, this->y - 1};
  case snz::DirectionEnum::DOWN:
    return snz::Pos{this->x, this->y + 1};
  case snz::DirectionEnum::LEFT:
    return snz::Pos{this->x - 1, this->y};
  case snz::DirectionEnum::RIGHT:
    return snz::Pos{this->x + 1, this->y};
  }
}

snz::Pos snz::Pos::operator-(snz::DirectionEnum rhs) const {
  switch (rhs) {
  case snz::DirectionEnum::NONE:
    return snz::Pos{this->x, this->y};
  case snz::DirectionEnum::UP:
    return snz::Pos{this->x, this->y + 1};
  case snz::DirectionEnum::DOWN:
    return snz::Pos{this->x, this->y - 1};
  case snz::DirectionEnum::LEFT:
    return snz::Pos{this->x + 1, this->y};
  case snz::DirectionEnum::RIGHT:
    return snz::Pos{this->x - 1, this->y};
  }
}

bool snz::Pos::operator==(Pos rhs) const {
  return (this->x == rhs.x) && (this->y == rhs.y);
}

std::optional<int> snz::string_to_integer(const std::string_view str_num) {

  int result{ 0 };
  bool neg = false;
  
  constexpr int base = 10;

  if (str_num.empty()) return std::nullopt;

  if (str_num[0] == '-') {
    neg = true;
  } else if (isdigit(str_num[0])) {
    result = str_num[0] - '0';
  } else {
    return std::nullopt;
  }

  for (size_t i = 1; i < str_num.length(); ++i) {
    const char& c = str_num[i];
    if (isdigit(c)) {
      result *= base;
      result += c - '0';
    } else {
      return std::nullopt;
    }
  }

  return (neg ? -result : result);
}
