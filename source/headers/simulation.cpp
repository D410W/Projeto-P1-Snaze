#include "simulation.hpp"

#include <iostream>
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
  
  std::vector<snz::CellEnum> maze_vec;
  std::vector<snz::CellEnum> line;
  
  while (!ifs.eof()) {
    std::string sheight, swidth;
    ifs >> sheight >> swidth;
    int height, width;
    snz::Pos spawn_pos;
    
    if (ifs.eof()) break;
    
    auto oph = snz::string_to_integer(sheight);
    auto opw = snz::string_to_integer(swidth);
    
    if (!oph.has_value() || !opw.has_value()) return structure_err;
    
    height = oph.value();
    width = opw.value();
    
    line.reserve(width);
    maze_vec.reserve(height * width);
    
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
          line.push_back(snz::CellEnum::FREE);
          spawn_pos = snz::Pos{j, i};
          break;
        case '.':
          line.push_back(snz::CellEnum::INV_WALL);
          break;
        default:
          return structure_err;
        }
      }
      maze_vec.insert(std::end(maze_vec), std::begin(line), std::end(line));
      line.clear();
    }
    
    this->t_mazes.push_back(Maze(maze_vec, height, width, spawn_pos));
  }
  
  return std::nullopt;
}

void snz::SnazeSimulation::update() { // STUB
  
  // if (this->player->find_solution()) {
  
    // this->snake.move(this->player->chosen_dir);
    
  // }
  
}

void snz::SnazeSimulation::render() {

  t_mazes[0].draw(t_render_buffer);
  
  for (std::string s : t_render_buffer) {
    std::cout << s << std::endl;
  }
  
}

bool snz::SnazeSimulation::is_over() const { // STUB
  return true;
}


