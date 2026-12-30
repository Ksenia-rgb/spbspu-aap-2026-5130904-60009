#include <iostream>
#include <limits>
#include <stdexcept>
#include "../common/rectangle.hpp"
#include "../common/concave.hpp"
#include "../common/polygon.hpp"
namespace savkin
{

  constexpr double cg_is_satan = 1.0;
  constexpr int success_code = 0;
  constexpr int invalid_arg_code = 1;
  constexpr int internal_error_code = 2;

  void printShape(std::ostream& output, Shape& shape)
  {
    const rectangle_t rect = shape.getFrameRect();
    output << shape.getArea() << ' ';
    output << rect.width << ' ' << rect.height << ' ';
    output << rect.pos.x << ' ' << rect.pos.y << '\n';
  }
  void scaleShape(Shape& s, point_t m, double k)
  {
    const rectangle_t frame = s.getFrameRect();
    const point_t c = frame.pos;
    const point_t new_c = {m.x + k * (c.x - m.x), m.y + k * (c.y - m.y)};

    s.move(new_c);
    s.scale(k);
  }
  void labRun(std::ostream& output)
  {
    point_t* const points = new point_t[4];
    points[0] = {0.0, 0.0};
    points[0].x = 0.0;
    points[1] = {4 * cg_is_satan, 0.0};
    points[2] = {4 * cg_is_satan, 4 * cg_is_satan};
    points[3] = {0.0, 4 * cg_is_satan};
    if (points == nullptr)
    {
    }
    try
    {
      Rectangle rectangle(4 * cg_is_satan, 2 * cg_is_satan, {cg_is_satan, cg_is_satan});
      Concave conc({0.0, 0.0}, {4 * cg_is_satan, 0.0}, {0.0, 4 * cg_is_satan}, {cg_is_satan, cg_is_satan});
      Polygon poly(points, 4);

      printShape(output, rectangle);
      printShape(output, conc);
      printShape(output, poly);
      double px = 0.0;
      double py = 0.0;
      double k = 0.0;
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
    catch (const std::invalid_argument& e)
    {
      delete[] points;
      throw e;
    }
    delete[] points;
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
  catch (const std::bad_alloc& error)
  {
    std::cerr << "Проблема с выделением памяти\n";
    return savkin::internal_error_code;
  }
  catch (...)
  {
    std::cerr << "Неожидаемое исключение\n";
    return savkin::internal_error_code;
  }
  return savkin::success_code;
}
