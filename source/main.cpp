/**!
 *  This program implements the Snake simulation.
 *  @author Selan R. dos Santos
 */

#include "running.hpp"
#include "common.hpp"
#include "simulation.hpp"

#include <iostream>
#include <thread>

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
  
  SnazeSimulation simulation(running);
  
  Error file_err = simulation.load_file(running.maze_file);
  
  if (file_err.has_value()) {
    return running.usage(file_err);
  }

  // The Game Loop.  
  while (simulation.is_over()) {
    // simulation.process_events();
    simulation.update();
    simulation.render();
    simulation.wait();
  }
  return 0;
}
