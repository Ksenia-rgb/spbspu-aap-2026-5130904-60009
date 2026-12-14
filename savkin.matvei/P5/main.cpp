#include <iostream>
#include <limits>
#include <stdexcept>
#include "rectangle.hpp"
#include "concave.hpp"
#include "polygon.hpp"
namespace savkin
{

  constexpr int success_code = 0;
  constexpr int invalid_arg_code = 1;
  constexpr int internal_error_code = 2;
  static void labRun(std::ostream& output)
  {
    Rectangle rectangle(4.0, 2.0, {1.0, 1.0});
    Concave conc({0.0, 0.0}, {4.0, 0.0}, {0.0, 4.0}, {1.0, 1.0});
    Polygon poly({{0.0, 0.0}, {4.0, 0.0}, {4.0, 4.0}, {0.0, 4.0}});
    printShape(output, rectangle);
    printShape(output, conc);
    printShape(output, poly);
    double px, py, k;
    output << "Введите точку относительно которой маштабирование: " << '\n';
    if (!(std::cin >> px >> py))
    {
      throw std::invalid_argument("Неправильный ввод координат");
    }

    std::cout << "Введите коэффициент масштабирования: ";
    if (!(std::cin >> k) || k < 0)
    {
      throw std::invalid_argument("Неправильный коэффициент масштабирования");
    }

    scaleShape(rectangle, {px, py}, k);
    scaleShape(conc, {px, py}, k);
    scaleShape(poly, {px, py}, k);
    printShape(output, rectangle);
    printShape(output, conc);
    printShape(output, poly);
  }
  static void printShape(std::ostream& output, const Shape shape)
  {
    rectangle_t rect = shape.getFrameRect();
    output << shape.getArea() << ' ';
    output << rect.width << ' ' << rect.height << ' ';
    output << rect.pos.x << ' ' << rect.pos.y << '\n';
  }
  void scaleShape(Shape s, point_t m, double k)
  {
    rectangle_t frame = s.getFrameRect();
    point_t c = frame.pos;
    point_t newC = {m.x + k * (c.x - m.x), m.y + k * (c.y - m.y)};

    s.move(newC);
    s.scale(k);
  }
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
