#include "rectangle.hpp"
#include "xquare.hpp"
#include "circle.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <iomanip>
#include <iostream>

namespace aristov
{
  void printShapes(const std::array<Shape*, 3>& shapes)
  {
    double totalArea = 0.0;

    double minX = 0.0;
    double maxX = 0.0;
    double minY = 0.0;
    double maxY = 0.0;

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const double area = shapes[i]->getArea();
      const rectangle_t frame = shapes[i]->getFrameRect();

      totalArea += area;

      const double left = frame.pos.x - frame.width / 2.0;
      const double right = frame.pos.x + frame.width / 2.0;
      const double bottom = frame.pos.y - frame.height / 2.0;
      const double top = frame.pos.y + frame.height / 2.0;

      if (i == 0)
      {
        minX = left;
        maxX = right;
        minY = bottom;
        maxY = top;
      }
      else
      {
        minX = std::min(minX, left);
        maxX = std::max(maxX, right);
        minY = std::min(minY, bottom);
        maxY = std::max(maxY, top);
      }

      std::cout << "Shape " << i + 1 << " area: " << area << '\n';
      std::cout << "Frame rectangle: "
                << frame.width << " x " << frame.height
                << ", center: (" << frame.pos.x
                << ", " << frame.pos.y << ")\n";
    }

    std::cout << "Total area: " << totalArea << '\n';
    std::cout << "Common frame rectangle: "
              << maxX - minX << " x " << maxY - minY
              << ", center: ("
              << (minX + maxX) / 2.0 << ", "
              << (minY + maxY) / 2.0 << ")\n";
  }

  void scaleAroundPoint(Shape& shape, const point_t& point, double coefficient)
  {
    const rectangle_t frame = shape.getFrameRect();
    const point_t oldPosition = frame.pos;

    shape.move(point);
    shape.scale(coefficient);

    const point_t newPosition = {
      point.x + (oldPosition.x - point.x) * coefficient,
      point.y + (oldPosition.y - point.y) * coefficient
    };

    shape.move(newPosition);
  }

  int run()
  {
    try
    {
      Rectangle rectangle(4.0, 2.0, {1.0, 2.0});
      Xquare xquare(3.0, {4.0, 3.0});
      Circle circle(2.0, {-2.0, 1.0});

      std::array<Shape*, 3> shapes = {
        &rectangle,
        &xquare,
        &circle
      };

      std::cout << std::fixed << std::setprecision(2);

      std::cout << "Before scaling:\n";
      printShapes(shapes);

      point_t point = {};
      double coefficient = 0.0;

      std::cout << "\nEnter scaling point coordinates (x y): ";

      if (!(std::cin >> point.x >> point.y))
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

      if (!std::isfinite(point.x) || !std::isfinite(point.y))
      {
        std::cerr << "Invalid point coordinates\n";
        return 1;
      }

      for (Shape* shape : shapes)
      {
        scaleAroundPoint(*shape, point, coefficient);
      }

      std::cout << "\nAfter scaling:\n";
      printShapes(shapes);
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
