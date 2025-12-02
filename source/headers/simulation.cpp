#include "simulation.hpp"
#include "common.hpp"
  
#include <iostream>
#include <fstream>
#include <thread>

namespace fs = std::filesystem;

snz::SnazeSimulation::SnazeSimulation(RunningOptions running) : 
  player(running.player_type) { // STUB  

  srand(time(0));

  this->lives = running.lives;
  this->lives_left = this->lives;
  
  this->apples = running.apples;
  this->apples_left = this->apples;
    
  this->start_time = std::chrono::steady_clock::now();
  this->target_ms = std::chrono::duration_cast<Milliseconds>(
    std::chrono::duration<float>(1.0/running.fps)
  );
     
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


void snz::SnazeSimulation::spawn_apple(){
   
  Maze &active_maze = this->t_mazes[this->maze_index];

  int test_x;
  int test_y;

  // Verificar esse pos após modificação da struct POS.
   do {
    test_x = rand() % active_maze.width();
    test_y = rand() % active_maze.height();
   } while (active_maze[test_y][test_x] == snz::CellEnum::WALL
      or active_maze[test_y][test_x] == snz::CellEnum::INV_WALL
      or snake.is_at_pos({test_x, test_y}));

    this->apple_pos.x = test_x;
    this->apple_pos.y = test_y;
  
}

void snz::SnazeSimulation::process_events(){
   if(game_state == GameState::WELCOME){
        
      std::cin.get();
      game_state = GameState::PLAYING;
   }

}


void snz::SnazeSimulation::update() { // STUB
  if(game_state == GameState::WELCOME){

    std::cout << "Welcome to Snaze Simulation\n";
    std::cout << "Press enter to start\n";

  } else if (game_state == GameState::PLAYING){
    
    this->spawn_apple();
    player.find_solution(snake, {1,1}, t_mazes[0]);

  }

}

void snz::SnazeSimulation::render() {
  if (game_state == GameState::PLAYING){
  t_mazes[0].draw(t_render_buffer);

  t_render_buffer[apple_pos.y][apple_pos.x] = '&';

  // snake.draw(t_render_buffer);

  while (this->player.moves_left() > 0) {
    snz::DirectionEnum move = this->player.next_move();
    switch (move) {
    case (snz::DirectionEnum::UP):
      std::cout << "up";
      break;
    case (snz::DirectionEnum::DOWN):
      std::cout << "down";
      break;
    case (snz::DirectionEnum::LEFT):
      std::cout << "left";
      break;
    case (snz::DirectionEnum::RIGHT):
      std::cout << "right";
      break;
    default:
      break;
    }
    std::cout << std::endl;
  }

  std::cout << "This is the Snaze Simulation!!!\n\n";
  
  for (std::string s : t_render_buffer) {
    std::cout << s << std::endl;
  }
  }
}

void snz::SnazeSimulation::wait() {
  
  end_time = std::chrono::steady_clock::now();
  elapsed_time = end_time - start_time;
  start_time += elapsed_time;
  elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(elapsed_time);
  
  
  wait_ms = target_ms - elapsed_ms;
  
  if (wait_ms.count() <= 0) return;
  
  std::this_thread::sleep_for(wait_ms);
  
}

bool snz::SnazeSimulation::is_over() const { // STUB
  return false;
}


