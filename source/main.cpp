/**!
 *  This program implements the Snake simulation.
 *  @author Selan R. dos Santos
 */

#include "running.hpp"
// #include "simulation.hpp"

using Error = std::optional<std::string>;

using namespace snz;

int main(int argc, char* argv[]) {

  RunningOptions running;
  
  Error err = running.validateArgs(argc, argv);
  
  if (err.has_value() || running.help) {
    return running.usage(err);
  }

  // The Game Loop.
  while (not SnazeSimulation::is_over()) {
    SnazeSimulation::process_events();
    SnazeSimulation::update();
    SnazeSimulation::render();
  }
  return 0;
}

enum CellEnum {
  WALL,
  AIR,
  APPLE,
}
