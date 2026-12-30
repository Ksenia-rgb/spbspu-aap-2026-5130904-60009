#include <iostream>
#include <stdexcept>

#include "../common/base_types.hpp"
#include "../common/rectangle.hpp"
#include "../common/rubber.hpp"
#include "../common/shape.hpp"
#include "../common/xquare.hpp"

namespace stamboliyski
{
  void figureArea(const Shape *shape)
  {
    std::cout << shape->getArea() << "\n";
  }

  void figureSumArea(Shape **shapes, size_t arr_size)
  {
    double sumarea = 0;
    for (size_t i = 0; i < arr_size; i++)
    {
      sumarea += shapes[i]->getArea();
    }
    std::cout << sumarea << "\n";
  }

  void borderRect(const Shape *shape)
  {
    std::cout << shape->getFrameRect().pos.x << "\n";
    std::cout << shape->getFrameRect().pos.y << "\n";
    std::cout << shape->getFrameRect().height << "\n";
    std::cout << shape->getFrameRect().width << "\n";
  }

  void borderRectAll(Shape **shapes, size_t arr_size)
  {
    const rectangle_t f_r = shapes[0]->getFrameRect();
    point_t top{f_r.pos.x, f_r.pos.y + f_r.height / 2};
    point_t bot{f_r.pos.x, f_r.pos.y - f_r.height / 2};
    point_t lft{f_r.pos.x - f_r.width / 2, f_r.pos.y};
    point_t right{f_r.pos.x + f_r.width / 2, f_r.pos.y};
    for (size_t i = 0; i < arr_size; i++)
    {
      const rectangle_t rect = shapes[i]->getFrameRect();
      if (rect.pos.y + rect.height / 2 > top.y)
      {
        top.y = rect.pos.y + rect.height / 2;
      }
      if (rect.pos.y - rect.height / 2 < bot.y)
      {
        bot.y = rect.pos.y - rect.height / 2;
      }
      if (rect.pos.x + rect.width / 2 > right.x)
      {
        right.x = rect.pos.x + rect.width / 2;
      }
      if (rect.pos.x - rect.width / 2 < lft.x)
      {
        lft.x = rect.pos.x - rect.width / 2;
      }
    }
    const double width = right.x - lft.x;
    const double height = top.y - bot.y;
    const rectangle_t big_rect{width, height, {lft.x + width / 2, bot.y + height / 2}};
    std::cout << big_rect.pos.x << "\n";
    std::cout << big_rect.pos.y << "\n";
    std::cout << big_rect.height << "\n";
    std::cout << big_rect.width << "\n";
  }

  void printShapeInfo(Shape **shapes, size_t arr_size)
  {
    for (size_t i = 0; i < arr_size; i++)
    {
      figureArea(shapes[i]);
      borderRect(shapes[i]);
    }
    figureSumArea(shapes, arr_size);
    borderRectAll(shapes, arr_size);
  }

  void scaleAll(Shape **shapes, size_t arr_size, point_t scale_point, double scale_coef)
  {
    for (size_t i = 0; i < arr_size; i++)
    {
      shapes[i]->scale(scale_coef);
      const double x = shapes[i]->getFrameRect().pos.x;
      const double y = shapes[i]->getFrameRect().pos.y;
      const double dx = scale_point.x + scale_coef * (x - scale_point.x);
      const double dy = scale_point.y + scale_coef * (y - scale_point.y);
      shapes[i]->move(dx, dy, 0);
    }
  }
  void cleanUp(stamboliyski::Shape **shapes, const size_t arr_size)
  {
    if (shapes != nullptr)
    {
      for (size_t i = 0; i < arr_size; ++i)
      {
        delete shapes[i];
      }
      delete[] shapes;
    }
  }
}

int main()
{
  const int err_code_one = 1;
  const int err_code_two = 1;

  const size_t arr_size = 3;
  const double one = 5;
  const double two = 7;
  const double three = 3;
  const double four = 9;
  const double five = 6;
  const double six = 2;
  const double seven = -5;
  const double eig = -6;
  stamboliyski::Shape **shapes = nullptr;
  try
  {
    shapes = new stamboliyski::Shape *[arr_size]();
    shapes[0] = new stamboliyski::Rectangle(one, two, three, three);
    shapes[1] = new stamboliyski::Xquare(four, five, six);
    shapes[2] = new stamboliyski::Rubber(six, one, six, seven, three, eig);
  }
  catch (const std::bad_alloc &e)
  {
    std::cerr << "Bad alloc";
    stamboliyski::cleanUp(shapes, arr_size);
    shapes = nullptr;
    return err_code_two;
  }
  double scale_coef = 1;
  stamboliyski::point_t scale_point{0, 0};
  stamboliyski::printShapeInfo(shapes, arr_size);
  try
  {
    if (!(std::cin >> scale_point.x))
    {
      throw std::invalid_argument("Invalid argument in scale point x");
    }
    if (!(std::cin >> scale_point.y))
    {
      throw std::invalid_argument("Invalid argument in scale point y");
    }
    if (!(std::cin >> scale_coef))
    {
      throw std::invalid_argument("Invalid argument in scale coeficient");
    }
    if (scale_coef <= 0)
    {
      throw std::invalid_argument("Scale coef cannot be 0 or <0");
    }
  }
  catch (const std::invalid_argument &e)
  {
    std::cerr << "Invalid arg: " << e.what() << '\n';
    stamboliyski::cleanUp(shapes, arr_size);
    return err_code_one;
  }
  stamboliyski::scaleAll(shapes, arr_size, scale_point, scale_coef);
  stamboliyski::printShapeInfo(shapes, arr_size);
  stamboliyski::cleanUp(shapes, arr_size);
  return 0;
}
