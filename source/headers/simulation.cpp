#include "simulation.hpp"

#include <fstream>

namespace fs = std::filesystem;

snz::SnazeSimulation::SnazeSimulation(PlayerEnum pe) { // STUB
  switch (pe) {
  case snz::PlayerEnum::RANDOM:
    // this->player = std::make_unique(snz::RandomPlayer);
    break;
  case snz::PlayerEnum::BACKTRACKING:
    // this->player = std::make_unique(snz::BacktrackingPlayer);
    break;
  case snz::PlayerEnum::BREADTH:
    
    break;
  case snz::PlayerEnum::ASTAR:
    
    break;
  }
}

Error snz::SnazeSimulation::load_file(fs::path file_name) {
  
  std::ifstream ifs { file_name }; // Creating and Opening the stream.
  
  if (!ifs) return "Could not open maze file.";
        
  std::string structure_err = "Maze file doesn't follow the correct structure.";
  
  Maze maze;
  std::vector<snz::CellEnum> line;
  
  while (!ifs.eof()) {
    std::string sheight, swidth;
    ifs >> sheight >> swidth;
    int height, width;
    
    if (ifs.eof()) break;
    
    auto oph = snz::string_to_integer(sheight);
    auto opw = snz::string_to_integer(swidth);
    
    if (!oph.has_value() || !opw.has_value()) return structure_err;
    
    height = oph.value();
    width = opw.value();
    
    for (int i = 0; i < height; ++i) {
      for (int j = 0; j < width; ++j) {
        if (ifs.peek() == '\n') ifs.get();
      
        if (ifs.eof()) return structure_err;
        
        char c = ifs.get();
        
        switch (c) {
        case '#':
          line.push_back(snz::CellEnum::WALL);
          break;
        case ' ':
          line.push_back(snz::CellEnum::FREE);
          break;
        case '&':
          // [ TODO ] !!!!!!!!!!!!!!!!!!!!!!!!!!!
          line.push_back(snz::CellEnum::FREE);
          this->spawn_pos = snz::Pos{j, i};
          break;
        case '.':
          line.push_back(snz::CellEnum::INV_WALL);
          break;
        default:
          return structure_err;
        }
      }
      maze.push_back(line);
      line.clear();
    }
    
    this->mazes.push_back(maze);
  }
  
  return std::nullopt;
}

void snz::SnazeSimulation::update() { // STUB
  
  // if (this->player->find_solution()) {
  
    // this->snake.move(this->player->chosen_dir);
    
  // }
  
}

void snz::SnazeSimulation::render() const { // STUB
  
}

bool snz::SnazeSimulation::is_over() const { // STUB
  return true;
}


