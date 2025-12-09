

/**!
 *  This program implements the Snake simulation.
 *  @author Thales Justino D. da Costa
 *  @author Guilherme Henrique S. de Melo
 */

#include "common.hpp"
#include "running.hpp"
#include "simulation.hpp"
#include "player.hpp"

using Error = std::optional<std::string>;

using namespace snz;

int main(int argc, char* argv[]) {

  RunningOptions running;
  
  Error cli_err = running.validateArgs(argc, argv);
  
  if (running.help) 
    return running.usage(std::nullopt);
  else if (cli_err.has_value()) 
    return running.usage(cli_err);
  
  SnazeSimulation simulation(running);
  
  Error file_err = simulation.load_file(running.maze_file);
  
  if (file_err.has_value()) {
    return running.usage(file_err);
  }

  // The Game Loop.  
  while (!simulation.is_over()) {
    simulation.render();
    simulation.process_events();
    simulation.update();
    simulation.wait();
  }

  return 0;
}
