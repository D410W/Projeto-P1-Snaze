#include "running.hpp" // This file implements some definitions from this .hpp

#include <filesystem>
#include <algorithm>
#include <string_view>
#include <iostream>

std::optional<int> string_to_integer(const std::string_view str_num) {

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

namespace fs = std::filesystem;

snz::RunningOptions::RunningOptions() = default;

Error snz::RunningOptions::parseArg(int argc, char** argv, int &i) {
  std::string_view str(argv[i]);

  if (str == "--help") {
    this->help = true;
  } else if (str == "--fps") {
    if (i + 1 == argc) return "No number passed after '--fps'.";
    
    std::optional<int> num = string_to_integer(argv[++i]);
    
    if (!num.has_value()) {
      return "Passed value '" + std::string(argv[i]) + "' isn't a number.";
    } else if (num.value() < 1) {
      return "Passed value after '--fps' is less than 1.";
    }
    
    this->fps = num.value();
  } else if (str == "--lives") {
    if (i + 1 == argc) return "No number passed after '--lives'.";
    
    std::optional<int> num = string_to_integer(argv[++i]);
    
    if (!num.has_value()) {
      return "Passed value '" + std::string(argv[i]) + "' isn't a number.";
    } else if (num.value() < 1) {
      return "Passed value after '--lives' is less than 1.";
    }
    
    this->lives = num.value();
  } else if (str == "--food") {
    if (i + 1 == argc) return "No number passed after '--food'.";
    
    std::optional<int> num = string_to_integer(argv[++i]);
    
    if (!num.has_value()) {
      return "Passed value '" + std::string(argv[i]) + "' isn't a number.";
    } else if (num.value() < 1) {
      return "Passed value after '--food' is less than 1.";
    }
    
    this->apples = num.value();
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
      
      this->game_file = argv[i];
      
    }
  }
  
  if (this->game_file.empty()) return "No game file passed.";
  
  return std::nullopt;
  
}

int snz::RunningOptions::usage(Error err = std::nullopt) {
  std::string usage_str = R"(Usage: snaze [<options>] <input_level_file>
  Game simulation options:
    --help Print this help text.
    --fps <num> Number of frames (board) presented per second. Default = 10.
    --lives <num> Number of lives the snake shall have. Default = 5.
    --food <num> Number of food pellets for the entire simulation. Default = 10.
    --playertype <type> Type of snake intelligence: random, backtracking. Default = backtracking.
)";

  if (err.has_value()) {
    std::cout << "\n Error: " << err.value() << "\n\n"
              << usage_str;
    
    return 1;
  }
  
  std::cout << usage_str; 
  
  return 0;
}
