#include <rectangle.hpp>
#include <ellipse.hpp>
#include <ring.hpp>
#include <composite-shape.hpp>

#include <cmath>
#include <iostream>
#include <stdexcept>

namespace zybtsev
{
  const char* const invalid_input = "Invalid input";
  const char* const invalid_scale_factor = "Invalid scale factor";

  constexpr double zero = 0.0;
  constexpr double one = 1.0;
  constexpr double two = 2.0;
  constexpr double three = 3.0;
  constexpr double four = 4.0;
  constexpr double five = 5.0;
  constexpr double six = 6.0;
  constexpr double half = 1.5;

  void printShape(const Shape& shape)
  {
    const rectangle_t frame = shape.getFrameRect();

    std::cout << "Area: " << shape.getArea() << '\n';
    std::cout << "Frame rectangle: " << frame.width << " x " << frame.height << '\n';
    std::cout << "Center: (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  void printComposite(const CompositeShape& composite)
  {
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      std::cout << "\nShape " << i + one << ":\n";
      printShape(*composite.at(i));
    }

    std::cout << "\nComposite shape:\n";
    printShape(composite);
  }
}

int main()
{
  try
  {
    zybtsev::CompositeShape composite;

    composite.add(new zybtsev::Rectangle({zybtsev::zero, zybtsev::zero}, zybtsev::four, zybtsev::three));

    composite.add(new zybtsev::Rectangle({zybtsev::five, zybtsev::two}, zybtsev::two, zybtsev::six));

    composite.add(new zybtsev::Ring({-zybtsev::two, zybtsev::one}, zybtsev::four, zybtsev::two));

    composite.add(new zybtsev::Ring({zybtsev::three, -zybtsev::one}, zybtsev::three, zybtsev::one));

    composite.add(new zybtsev::Ellipse({zybtsev::two, zybtsev::two}, zybtsev::three, zybtsev::two));

    composite.add(new zybtsev::Ellipse({-zybtsev::three, zybtsev::four}, zybtsev::two, zybtsev::half));

    std::cout << "Initial shapes:\n";
    zybtsev::printComposite(composite);

    double x = zybtsev::zero;
    double y = zybtsev::zero;
    double factor = zybtsev::zero;

    std::cout << "\nEnter scaling point and factor: ";

    if (!(std::cin >> x >> y >> factor))
    {
      throw std::invalid_argument(zybtsev::invalid_input);
    }

    if (!std::isfinite(x) || !std::isfinite(y))
    {
      throw std::invalid_argument(zybtsev::invalid_input);
    }

    if (!std::isfinite(factor) || factor <= zybtsev::zero)
    {
      throw std::invalid_argument(zybtsev::invalid_scale_factor);
    }

    composite.scale(factor);
    composite.move({x, y});

    std::cout << "\nScaled shapes:\n";
    zybtsev::printComposite(composite);
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }

  return 0;
}
