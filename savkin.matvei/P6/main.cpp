#include <iostream>
#include <limits>
#include <cmath>
#include <stdexcept>
#include "../common/rectangle.hpp"
#include "../common/concave.hpp"
#include "../common/composite_shape.hpp"
#include "../common/polygon.hpp"
namespace savkin
{

  constexpr int success_code = 0;
  constexpr int invalid_arg_code = 1;
  constexpr int internal_error_code = 2;
  void labRun(std::ostream& output)
  {
    const point_t* points = new point_t[4];
    points[0] = {0.0, 0.0};
    points[1] = {4.0, 0.0};
    points[2] = {4.0, 4.0};
    points[3] = {0.0, 4.0};
    try
    {
      Rectangle rectangle(4.0, 2.0, {1.0, 1.0});
      Concave conc({0.0, 0.0}, {4.0, 0.0}, {0.0, 4.0}, {1.0, 1.0});
      Polygon poly(points, 4);

      CompositeShape composite;
      composite.append(rectangle);
      composite.append(conc);
      composite.append(poly);
      printCompositeShape(output, composite);
      double px, py, k;
      output << "Введите точку относительно которой маштабирование: " << '\n';
      if (!(std::cin >> px >> py))
      {
        throw std::invalid_argument("Неправильный ввод координат");
      }
      point_t m = {px, py};
      std::cout << "Введите коэффициент масштабирования: " << '\n';
      if (!(std::cin >> k) || k < 0)
      {
        throw std::invalid_argument("Неправильный коэффициент масштабирования");
      }
      scaleShapesAroundPoint(shapes, m, k);
      printCompositeShape(output, composite);
    }
    catch (const std::exception& e)
    {
      delete[] points;
      throw e;
    }
  }
  void scaleShapes(const CompositeShape shapes, point_t m, double k)
  {
    for (size_t i = 1; i < shapes.size(); i++)
    {
      scaleShape(shapes.at(i), m, k);
    }
  }
  void printCompositeShape(std::ostream& output, const CompositeShape shapes)
  {
    Shape& first = shapes.at(0);
    printShape(output, first);
    rectangle_t rect = first.getFrameRect();
    rect.height += rect.pos.y;
    double area = shapes.getArea();
    for (size_t i = 1; i < shapes.size(); i++)
    {
      Shape& next = shapes.at(i);
      printShape(output, first);
      rectangle_t next_rect = next.getFrameRect();
      rect.pos.x = std::min(rect.pos.x, next_rect.pos.x);
      rect.pos.y = std::min(rect.pos.y, next_rect.pos.y);
      rect.width = std::max(rect.width, next_rect.pos.x + next_rect.width);
      rect.height = std::max(rect.height, next_rect.pos.y + next_rect.height);
      area += next.getArea();
    }
    output << "Композитная форма: ";
    output << area << ' ';
    output << rect.width - rect.pos.x << ' ' << rect.height - rect.pos.y << ' ';
    output << rect.pos.x << ' ' << rect.pos.y << '\n';
  }
  void printShape(std::ostream& output, const Shape& shape)
  {
    rectangle_t rect = shape.getFrameRect();

    output << "Форма: ";
    output << shape.getArea() << ' ';
    output << rect.width << ' ' << rect.height << ' ';
    output << rect.pos.x << ' ' << rect.pos.y << '\n';
  }
  void scaleShape(Shape& s, point_t m, double k)
  {
    rectangle_t frame = s.getFrameRect();
    point_t c = frame.pos;
    point_t newC = {m.x + k * (c.x - m.x), m.y + k * (c.y - m.y)};

    s.move(newC);
    s.scale(k);
  }
}

int main()
{
  try
  {
    savkin::labRun(std::cout);
  }
  catch (const std::invalid_argument& error)
  {
    std::cerr << error.what();
    return savkin::invalid_arg_code;
  }
  return savkin::success_code;
}
