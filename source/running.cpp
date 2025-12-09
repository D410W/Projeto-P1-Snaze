#include "running.hpp" // This file implements some definitions from this .hpp

#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

snz::RunningOptions::RunningOptions() = default;

Error snz::RunningOptions::parseArg(int argc, char** argv, int &i) {
  std::string_view str(argv[i]);

  if (str == "--help") {
    this->help = true;
  } else if (str == "--fps") {
    if (i + 1 == argc) return "No number passed after '--fps'.";
    
    std::optional<int> num = snz::string_to_integer(argv[++i]);
    
    if (!num.has_value()) {
      return "Passed value '" + std::string(argv[i]) + "' isn't a number.";
    } else if (num.value() < 1) {
      return "Passed value after '--fps' is less than 1.";
    }
    
    this->fps = num.value();
  } else if (str == "--lives") {
    if (i + 1 == argc) return "No number passed after '--lives'.";
    
    std::optional<int> num = snz::string_to_integer(argv[++i]);
    
    if (!num.has_value()) {
      return "Passed value '" + std::string(argv[i]) + "' isn't a number.";
    } else if (num.value() < 1) {
      return "Passed value after '--lives' is less than 1.";
    }
    
    this->lives = num.value();
  } else if (str == "--food") {
    if (i + 1 == argc) return "No number passed after '--food'.";
    
    std::optional<int> num = snz::string_to_integer(argv[++i]);
    
    if (!num.has_value()) {
      return "Passed value '" + std::string(argv[i]) + "' isn't a number.";
    } else if (num.value() < 1) {
      return "Passed value after '--food' is less than 1.";
    }
    
    this->apples = num.value();
  } else if (str == "--playertype") {
    if (i + 1 == argc) return "No number passed after '--playertype'.";
    
    std::string_view player = argv[++i];
    
    if (player == "random") {
      this->player_type = snz::PlayerEnum::RANDOM;
    } else if (player == "backtracking") {
      this->player_type = snz::PlayerEnum::BACKTRACKING;
    } else if (player == "shortest_path") {
      this->player_type = snz::PlayerEnum::SHORTEST;
    } else if (player == "absolute") {
      this->player_type = snz::PlayerEnum::ABSOLUTE;
    } else {
      return "'" + std::string(player) + "' isn't a valid player choice.";
    }
  } else {
    return "Passed value '" + std::string(str) + "' isn't a valid argument.";
  }
  
  return std::nullopt;
}

Error snz::RunningOptions::validateArgs(int argc, char** argv) {
  
  for (int i = 1 ; i < argc; ++i) {
    if (argv[i][0] == '-') {
      
      if ( Error err = parseArg(argc, argv, i); err.has_value() ) {
        return err;
      }
      
    } else { // must be an input file
      
      if (!fs::exists(argv[i])) {
        return "Passed file '" + std::string(argv[i]) + "' not found.";
      }
      
      this->maze_file = argv[i];
      
    }
  }
  
  if (this->maze_file.empty()) return "No game file passed.";
  
  return std::nullopt;
  
}

int snz::RunningOptions::usage(Error err = std::nullopt) {
  std::string usage_str = R"(Usage: snaze [<options>] <input_level_file>
  Game simulation options:
    --help Print this help text.
    --fps <num> Number of frames (board) presented per second. Default = 10.
    --lives <num> Number of lives the snake shall have. Default = 5.
    --food <num> Number of food pellets for the entire simulation. Default = 10.
    --playertype <type> Type of snake intelligence:
        random: Picks a random move that hopefully won't kill the snake.
        backtracking: Picks a route based on DFS.
        shortest_path: Picks a path based on BFS
        absolute: Uses all methods and tries to always find a path (more computationally expensive).
      Default = backtracking.
)";

  if (err.has_value()) {
    std::cout << "\n Error: " << err.value() << "\n\n"
              << usage_str;
    
    return 1;
  }
  
  std::cout << usage_str; 
  
  return 0;
}
