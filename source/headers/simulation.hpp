#pragma once

class SnazeSimulation {
  vector<string> buffer;

  Snake snake;
  Pos apple;
  
  Player player;
  
  int lives;
  int apples;
  
  int lives_left;
  int apples_left;
  
  vector<CellEnum> maze;
  
public:
  SnazeSimulation(PlayerEnum) {
    if (PlayerEnum == random)
    this->player = RandomPlayer();
  }
}
