#include "simulation.hpp"

#include "common.hpp"  
#include "tcolor.hpp"

#include <iostream>
#include <sstream>
#include <fstream>
#include <thread>

namespace fs = std::filesystem;

snz::SnazeSimulation::SnazeSimulation(RunningOptions running) : 
  player(running.player_type) { // STUB  

  srand(time(0));

  this->lives_max = running.lives;
  this->lives_left = running.lives;
  
  this->apples_max = running.apples;
  this->apples_left = running.apples;
    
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
  
  while (true) {
    maze_vec.clear();
    line.clear();
    
    std::string sheight, swidth, size_line;
    if (!std::getline(ifs, size_line)) break;
    
    std::stringstream size_oss(size_line);
    if (!(size_oss >> sheight)) break;
    if (!(size_oss >> swidth)) break;
    
    int height, width;
    snz::Pos spawn_pos;
    
    if (ifs.eof()) break;
    
    auto oph = snz::string_to_integer(sheight);
    auto opw = snz::string_to_integer(swidth);
    
    if (!oph.has_value() || !opw.has_value()) return structure_err;
    
    height = oph.value();
    width = opw.value();
    
    line.resize(width);
    maze_vec.reserve(height * width);
    
    for (int i = 0; i < height; ++i) {
      std::string this_line;
      if (!std::getline(ifs, this_line)) return structure_err;
      
      for (int j = 0; j < this_line.length(); ++j) {
        char &c = this_line[j];
        
        switch (c) {
        case '#':
          line[j] = (snz::CellEnum::WALL);
          break;
        case ' ':
          line[j] = (snz::CellEnum::FREE);
          break;
        case '&':
          line[j] = (snz::CellEnum::FREE);
          spawn_pos = snz::Pos{j, i};
          break;
        case '.':
          line[j] = (snz::CellEnum::INV_WALL);
          break;
        default:
          return structure_err;
        }
      }
      
      for (int j = this_line.length(); j < width; ++j) {
        line[j] = snz::CellEnum::INV_WALL;
      }
      
      maze_vec.insert(std::end(maze_vec), std::begin(line), std::end(line));
      // line.clear();
    }
    // std::cout << height << ' ' << width << '\n';
    this->t_mazes.push_back(Maze(maze_vec, height, width, spawn_pos));
  }
  
  return std::nullopt;
}

void snz::SnazeSimulation::spawn_apple(){
   
  Maze &active_maze = this->t_mazes[this->active_level];

  int test_x;
  int test_y;
  
  int frustration = 0;

  // Verificar esse pos após modificação da struct POS.
   do {
    test_x = rand() % active_maze.width();
    test_y = rand() % active_maze.height();
    
    if (frustration > 100000) { // we suppose this means that there's no empty space left in the maze.
      t_snake.respawn(active_maze.spawn_position());
      // --lives_left;
    }
    
    ++frustration;
   } while (
         active_maze[test_y][test_x] == snz::CellEnum::WALL
      or active_maze[test_y][test_x] == snz::CellEnum::INV_WALL
      or t_snake.is_at_pos({test_x, test_y})
      or (snz::Pos{test_x, test_y} == active_maze.spawn_position()));

    this->apple_pos.x = test_x;
    this->apple_pos.y = test_y;
  
}

void snz::SnazeSimulation::process_events(){
  std::string input;
  
  if (game_state == GameState::WELCOME || 
      game_state == GameState::NEXT_LEVEL || 
      game_state == GameState::GAME_OVER) {
    
    std::getline(std::cin, input);
  }
  
  this->player_input = input;
}

void snz::SnazeSimulation::update() { 
  if(game_state == GameState::WELCOME){

    this->spawn_apple();
    this->t_snake.respawn(t_mazes[active_level].spawn_position());
    this->has_found_sol = player.find_solution(t_snake, apple_pos, t_mazes[active_level]);
    
    game_state = GameState::PLAYING;
    this->start_time = std::chrono::steady_clock::now() - this->target_time;
    this->player_score = 500 * this->lives_left;
    
  } else if (game_state == GameState::PLAYING){
    snz::DirectionEnum move = this->player.next_move(t_snake, t_mazes[active_level]);
    
    if (move == DirectionEnum::NONE) {
      --lives_left;
      this->t_snake.respawn(t_mazes[active_level].spawn_position());
      this->has_found_sol = player.find_solution(t_snake, apple_pos, t_mazes[active_level]);
      return;
    }
    
    bool ate = apple_pos == t_snake.head() + move;
    t_snake.move(move, ate);

    if (ate) {
      spawn_apple();
      player_score += 500 * this->lives_left;

      this->has_found_sol = player.find_solution(t_snake, apple_pos, t_mazes[active_level]);
      apples_left--;
    } else {
      player_score -= 20.0 / t_snake.length();
    }

    if (apples_left == 0){
      game_state = GameState::NEXT_LEVEL;
    }
    
    if (lives_left == 0) {
      game_state = GameState::GAME_OVER;
    }
  } else if (game_state == GameState::NEXT_LEVEL) {
    if (player_input == "q") {
    
      game_state = GameState::END;
      
    } else if (player_input == "") {
    
      lives_left = lives_max;
      apples_left = apples_max;
      ++active_level;
      this->player_score += 500 * this->lives_left;
      
      game_state = GameState::PLAYING;
      if (active_level >= t_mazes.size()) { // end game logic
      
        game_state = GameState::END;
        
      } else { // respawn logic
      
        t_snake.respawn(t_mazes[active_level].spawn_position());
        spawn_apple();
        has_found_sol = player.find_solution(t_snake, apple_pos, t_mazes[active_level]);
        
      }
    }
    
    this->start_time = std::chrono::steady_clock::now() - this->target_time;
  } else if (game_state == GameState::GAME_OVER) {
    if (player_input == "r") {
    
      active_level = 0;
      lives_left = lives_max;
      
      t_snake.respawn(t_mazes[active_level].spawn_position());
      spawn_apple();
      has_found_sol = player.find_solution(t_snake, apple_pos, t_mazes[active_level]);

      game_state = GameState::PLAYING;
      
    } else if (player_input == "") {
    
      game_state = GameState::END;
      
    }
    
    this->start_time = std::chrono::steady_clock::now() - this->target_time;
  }
}

void snz::SnazeSimulation::render_screen() {
  t_mazes[active_level].draw(t_render_buffer);
  t_render_buffer[apple_pos.y][apple_pos.x] = TColor::colorize("@", TColor::RED);
  if (player.moves_left() == 0) {
    t_snake.draw(t_render_buffer, {TColor::YELLOW, TColor::BRIGHT_YELLOW});
  } else {
    t_snake.draw(t_render_buffer);
  }
  
  std::cout << " -=- Snaze Simulation -=-\n"
            << "[Level: " << active_level+1 << "] "
            << "[Apples left: " << apples_left << "] "
            << "[Remaining lives: " << lives_left << "]\n"
            << "[Snake's length: " << t_snake.length() << "] "
            << "[Player score: " << player_score << "]";
  
  if (!has_found_sol) {
    std::cout << TColor::colorize(" [Didn't find solution!]", TColor::YELLOW);
  }
  
  std::cout << "\n\n";
  
  for (std::vector<std::string> vec_s : t_render_buffer) {
    for (std::string s : vec_s) {
      std::cout << s << s;
    }
    std::cout << std::endl;
  }
}

void snz::SnazeSimulation::render() {
  if (game_state == GameState::WELCOME) {
  
    std::cout << "Welcome to Snaze Simulation!\n\n";
    std::cout << "Press enter to start" << std::endl;
    
  } else if (game_state == GameState::PLAYING){
  
    render_screen();
    
    std::cout << "\n\n\n";
    
  } else if(game_state == GameState::NEXT_LEVEL){
  
    // rendering the map
    render_screen();
  
    std::cout << "Level ended!" << std::endl;
    
    if (active_level + 2 > t_mazes.size()) {
      std::cout << "\nAll levels were beaten! Press enter to close the game." << std::endl;
    } else {
      std::cout << "Press enter to play the next level ( level " << active_level+2 << " )." << std::endl;
      std::cout << "If you wish, you may exit the game with 'q'." << std::endl;
    }
    
  } else if(game_state == GameState::GAME_OVER){
  
    render_screen();
  
    std::cout << "The snake has lost all it's lives!" << std::endl;
    std::cout << "Press enter to close the game." << std::endl;
    std::cout << "If you wish, enter 'r' to restart the game." << std::endl;
    
  }
}

void snz::SnazeSimulation::wait() {
  end_time = std::chrono::steady_clock::now();
  elapsed_time = end_time - start_time;
  wait_time = target_time - elapsed_time;
  start_time += target_time;
  
  
  wait_ms = std::chrono::duration_cast<std::chrono::milliseconds>(wait_time);
  
  if (wait_ms.count() <= 0) {
    
    if (wait_ms.count() <= 100) {
      start_time = std::chrono::steady_clock::now();
    }
    
    return;
  }
  
  std::this_thread::sleep_for(wait_ms);
}

bool snz::SnazeSimulation::is_over() const { // STUB
  return game_state == GameState::END;
}


