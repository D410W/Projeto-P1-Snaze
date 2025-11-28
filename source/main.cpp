/**!
 *  This program implements the Snake simulation.
 *  @author Selan R. dos Santos
 */

#include "running.hpp"
#include "common.hpp"
#include "snake.hpp"
#include "simulation.hpp"

#include <iostream>

using Error = std::optional<std::string>;

using namespace snz;

int main(int argc, char* argv[]) {

  RunningOptions running;
  
  Error cli_err = running.validateArgs(argc, argv);
  
  if (cli_err.has_value() || running.help) {
    return running.usage(cli_err);
  }
  
  // Snake snake;
  // snake.respawn({20,20});
  
  // std::cout << snake.head().x << ' ' << snake.head().y << '\n';
  // snake.walk(DirectionEnum::UP);
  // std::cout << snake.head().x << ' ' << snake.head().y << '\n';
  
  SnazeSimulation simulation(running.player_type);
  
  Error file_err = simulation.load_file(running.maze_file);
  
  if (file_err.has_value()) {
    return running.usage(file_err);
  }
  
  auto m_maze = simulation.mazes[0];
  
  for (int i = 0; i < m_maze.size(); ++i) {
    for (int j = 0; j < m_maze[i].size(); ++j) {
      std::string toout;
      switch (m_maze[i][j]) {
      case snz::CellEnum::WALL:
        toout = "█";
        break;
      case snz::CellEnum::FREE:
        toout = " ";
        break;
      case snz::CellEnum::INV_WALL:
        toout = " ";
        break;
      }
      std::cout << toout;
    }
    std::cout << std::endl;
  }

  // The Game Loop.
  // while (not simulation.is_over()) {
    // SnazeSimulation::process_events();
    // simulation.update();
    // simulation.render();
  // }
  return 0;
}

// enum CellEnum {
//   WALL,
//   AIR,
//   APPLE,
// }
