#include "../common/rectangle.hpp"
#include "../common/ellipse.hpp"
#include "../common/ring.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>

namespace
{
  const char* invalid_input = "Invalid input";
  const char* invalid_scale_factor = "Invalid scale factor";

  constexpr double zero = 0.0;
  constexpr double one = 1.0;
  constexpr double two = 2.0;
  constexpr double three = 3.0;
  constexpr double four = 4.0;
  constexpr double five = 5.0;
  constexpr double six = 6.0;
  constexpr double half = 1.5;
}

namespace zybtsev
{
  void printShape(const Shape& shape)
  {
    const rectangle_t frame = shape.getFrameRect();

    std::cout << "Area: " << shape.getArea() << '\n';
    std::cout << "Frame rectangle: " << frame.width << " x " << frame.height << '\n';
    std::cout << "Center: (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  void scaleShapes(Shape** shapes, std::size_t count, point_t point, double factor)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();

      const double newX = point.x + (frame.pos.x - point.x) * factor;
      const double newY = point.y + (frame.pos.y - point.y) * factor;

      shapes[i]->scale(factor);
      shapes[i]->move({newX, newY});
    }
  }
}

int main()
{
  try
  {
    zybtsev::Rectangle rectangle1({zero, zero}, four, three);
    zybtsev::Rectangle rectangle2({five, two}, two, six);

    zybtsev::Ring ring1({-two, one}, four, two);
    zybtsev::Ring ring2({three, -one}, three, one);

    zybtsev::Ellipse ellipse1({two, two}, three, two);
    zybtsev::Ellipse ellipse2({-three, four}, two, half);

    zybtsev::Shape* shapes[] = {&rectangle1, &rectangle2, &ring1, &ring2, &ellipse1, &ellipse2};

    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "Initial shapes:\n";

    for (std::size_t i = 0; i < count; ++i)
    {
      std::cout << "\nShape " << i + one << ":\n";
      zybtsev::printShape(*shapes[i]);
    }

    double x = zero;
    double y = zero;
    double factor = zero;

    std::cout << "\nEnter scaling point and factor: ";

    if (!(std::cin >> x >> y >> factor))
    {
      throw std::invalid_argument(invalid_input);
    }

    if (!std::isfinite(x) || !std::isfinite(y))
    {
      throw std::invalid_argument(invalid_input);
    }

    if (!std::isfinite(factor) || factor <= zero)
    {
      throw std::invalid_argument(invalid_scale_factor);
    }

    zybtsev::scaleShapes(shapes, count, {x, y}, factor);

    std::cout << "\nScaled shapes:\n";

    for (std::size_t i = 0; i < count; ++i)
    {
      std::cout << "\nShape " << i + one << ":\n";
      zybtsev::printShape(*shapes[i]);
    }
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }

  return 0;
}
