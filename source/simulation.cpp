#include "simulation.hpp"

#include "common.hpp"  
#include "tcolor.hpp"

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
    
  this->target_time = std::chrono::duration_cast<TimeDuration>(
    std::chrono::duration<double>(1.0/running.fps)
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

void snz::SnazeSimulation::snake_eat(){
  
  
  

}

void snz::SnazeSimulation::spawn_apple(){
   
  Maze &active_maze = this->t_mazes[this->active_maze];

  int test_x;
  int test_y;

  // Verificar esse pos após modificação da struct POS.
   do {
    test_x = rand() % active_maze.width();
    test_y = rand() % active_maze.height();
   } while (active_maze[test_y][test_x] == snz::CellEnum::WALL
      or active_maze[test_y][test_x] == snz::CellEnum::INV_WALL
      or t_snake.is_at_pos({test_x, test_y})
      or (snz::Pos{test_x, test_y} == active_maze.spawn_position()));

    this->apple_pos.x = test_x;
    this->apple_pos.y = test_y;
  
}

void snz::SnazeSimulation::process_events(){
   if(game_state == GameState::WELCOME){
      std::cin.get();
   } else if (game_state == GameState::WAITING){
      std::cin.get();
   }


}


void snz::SnazeSimulation::update() { 
  if(game_state == GameState::WELCOME){

    this->spawn_apple();
    this->t_snake.respawn(t_mazes[active_maze].spawn_position());
    player.find_solution(t_snake, apple_pos, t_mazes[0]);
    
    game_state = GameState::PLAYING;
    this->start_time = std::chrono::steady_clock::now() - this->target_time;
    
  
  } else if (game_state == GameState::PLAYING){
        
    snz::DirectionEnum move = this->player.next_move(t_snake, t_mazes[active_maze]);
    
    if (move == DirectionEnum::NONE) {
      --lives_left;
      this->t_snake.respawn(t_mazes[active_maze].spawn_position());
      player.find_solution(t_snake, apple_pos, t_mazes[0]);
      return;
    }
    
    bool ate = apple_pos == t_snake.head() + move;
    t_snake.move(move, ate);

    if (ate) {
      spawn_apple();
      // std::cout << apple_pos.x << ' ' << apple_pos.y << '\n';
      /* std::cout << */ player.find_solution(t_snake, apple_pos, t_mazes[active_maze]);
      apples_left--;
    }

    if(apples_left == 0){
      game_state = GameState::WAITING;
    }

  }

}

void snz::SnazeSimulation::render() {
  if (game_state == GameState::WELCOME) {
    std::cout << "Welcome to Snaze Simulation\n";
    std::cout << "Press enter to start\n";
  } else if (game_state == GameState::PLAYING){
    t_mazes[0].draw(t_render_buffer);
    t_snake.draw(t_render_buffer);
    t_render_buffer[apple_pos.y][apple_pos.x] = TColor::colorize("@", TColor::RED);
    
    std::cout << " -=- Snaze Simulation -=-\n"
              << "[Level: " << active_maze+1 << "] "
              << "[Apples left: " << apples_left << "] "
              << "[Remaining lives: " << lives_left << "] "
              << "[Snake's length: " << t_snake.length() << "]"
              << "\n";
    
    std::cout << "\n";
    
    for (std::vector<std::string> vec_s : t_render_buffer) {
      for (std::string s : vec_s) {
        std::cout << s << s;
      }
      std::cout << std::endl;
    }
  } else if(game_state == GameState::WAITING){
    std::cout << "Level ended!\n";
    std::cout << "Press enter to play the next level.\n";
  }
}

void snz::SnazeSimulation::wait() {
  end_time = std::chrono::steady_clock::now();
  elapsed_time = end_time - start_time;
  wait_time = target_time - elapsed_time;
  start_time += target_time;
  
  
  wait_ms = std::chrono::duration_cast<std::chrono::milliseconds>(wait_time);
  
  if (wait_ms.count() <= 0) {
    return;
  }
  
  std::this_thread::sleep_for(wait_ms);
}

bool snz::SnazeSimulation::is_over() const { // STUB
  return game_state == GameState::END;
}


