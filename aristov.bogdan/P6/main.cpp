#include "../common/rectangle.hpp"
#include "../common/xquare.hpp"
#include "../common/circle.hpp"
#include "../common/composite-shape.hpp"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <exception>

namespace aristov
{
  namespace
  {
    constexpr double rectangle_width = 4.0;
    constexpr double rectangle_height = 2.0;
    constexpr double xquare_diagonal = 3.0;
    constexpr double circle_radius = 2.0;
  }

  void printComposite(const CompositeShape& composite)
  {
    std::cout << "Number of shapes: " << composite.size() << '\n';

    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      const Shape& shape = composite.at(i);
      const rectangle_t frame = shape.getFrameRect();

      std::cout << "Shape " << i + 1 << " area: "
                << shape.getArea() << '\n';

      std::cout << "Frame rectangle: "
                << frame.width << " x " << frame.height
                << ", center: (" << frame.pos.x
                << ", " << frame.pos.y << ")\n";
    }

    const rectangle_t frame = composite.getFrameRect();

    std::cout << "Total area: " << composite.getArea() << '\n';

    std::cout << "Common frame rectangle: "
              << frame.width << " x " << frame.height
              << ", center: (" << frame.pos.x
              << ", " << frame.pos.y << ")\n";
  }

  int run()
  {
    try
    {
      Rectangle rectangle(rectangle_width, rectangle_height, {1.0, 2.0});
      Xquare xquare(xquare_diagonal, {4.0, 3.0});
      Circle circle(circle_radius, {-2.0, 1.0});

      CompositeShape composite;

      composite.append(rectangle);
      composite.append(xquare);
      composite.append(circle);

      std::cout << std::fixed << std::setprecision(2);

      std::cout << "Before scaling:\n";
      printComposite(composite);

      point_t point = {};
      double coefficient = 0.0;

      std::cout << "\nEnter scaling point coordinates (x y): ";

      if (!(std::cin >> point.x >> point.y)
          || !std::isfinite(point.x)
          || !std::isfinite(point.y))
      {
        std::cerr << "Invalid point coordinates\n";
        return 1;
      }

      std::cout << "Enter scaling coefficient: ";

      if (!(std::cin >> coefficient)
          || !std::isfinite(coefficient)
          || coefficient <= 0.0)
      {
        std::cerr << "Invalid scaling coefficient\n";
        return 1;
      }

      const point_t oldCenter = composite.getFrameRect().pos;

      composite.move(point);
      composite.scale(coefficient);

      const point_t newCenter = {
        point.x + (oldCenter.x - point.x) * coefficient,
        point.y + (oldCenter.y - point.y) * coefficient
      };

      composite.move(newCenter);

      std::cout << "\nAfter scaling:\n";
      printComposite(composite);
    }
    catch (const std::exception& error)
    {
      std::cerr << error.what() << '\n';
      return 1;
    }

    return 0;
  }
}

int main()
{
  return aristov::run();
}
