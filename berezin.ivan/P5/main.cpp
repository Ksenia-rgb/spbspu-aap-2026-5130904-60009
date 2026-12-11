#include <iosfwd>
#include "../common/scaling-demo.hpp"

namespace berezin
{
  static void runLab(std::istream& input, std::ostream& output)
  {
    demo_shapes_t examples = makeDemoShapes();
    const shape_array_t shapes{
        &examples.rectangle,
        &examples.circle,
        &examples.triangle,
        &examples.second_rectangle,
        &examples.second_circle,
        &examples.second_triangle,
    };
    demonstrateScaling(input, output, shapes);
  }
}

int main()
{
  return berezin::runDemo(berezin::runLab);
}
