#include <cstddef>
#include <iosfwd>
#include "../common/composite-shape.hpp"
#include "../common/scaling-demo.hpp"

namespace berezin
{
  static void runLab(std::istream& input, std::ostream& output)
  {
    const demo_shapes_t examples = makeDemoShapes();
    CompositeShape composite;
    composite.append(examples.rectangle);
    composite.append(examples.circle);
    composite.append(examples.triangle);
    composite.append(examples.second_rectangle);
    composite.append(examples.second_circle);
    composite.append(examples.second_triangle);

    shape_array_t shapes{};
    for (std::size_t i = 0; i < shape_count; ++i)
    {
      shapes[i] = &composite.at(i);
    }
    demonstrateScaling(input, output, shapes);
  }
}

int main()
{
  return berezin::runDemo(berezin::runLab);
}
