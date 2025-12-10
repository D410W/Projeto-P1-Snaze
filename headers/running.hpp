#pragma once

#include "common.hpp"

#include <optional>
#include <vector>
#include <string>

using Error = std::optional<std::string>;

namespace snz {
/// CLI Arguments handler and storage class.
class RunningOptions {
public:
  std::string maze_file; //!< Passed levels file.
  snz::PlayerEnum player_type{ snz::PlayerEnum::BACKTRACKING };
  int lives{ 5 }; //!< Passed 'snake lives' number.
  int apples{ 10 }; //!< Passed 'number of apples' required to beat a level.
  int fps{ 10 };
  
  bool help{ false }; //!< Did the user pass '-h'?
  
private:
  [[nodiscard]] Error parseArg(int argc, char** argv, int &i); //!< Parses a single 'dash' argument.
  
public:
  /// Running Options class initializer.
  RunningOptions();
  
  /// Validates cli arguments and fills it with the arguments passed via CLI. Returns optional<string> which represent errors.
  [[nodiscard]] Error validateArgs(int argc, char** argv);
  
  /// Prints a error message along with the help screen. 
  int usage(Error);

};

} // namespace sdk
