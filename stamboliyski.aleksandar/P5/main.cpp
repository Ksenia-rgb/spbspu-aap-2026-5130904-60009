#include <iostream>
#include <stdexcept>

#include "common/base_types.hpp"
#include "common/rectangle.hpp"
#include "common/rubber.hpp"
#include "common/shape.hpp"
#include "common/xquare.hpp"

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
    std::cout << shape->getFrameRect().pos.x << "\n"
              << shape->getFrameRect().pos.y << "\n"
              << shape->getFrameRect().height << "\n"
              << shape->getFrameRect().width << "\n";
  }

  void borderRectAll(Shape **shapes, size_t arr_size)
  {
    rectangle_t f_r = shapes[0]->getFrameRect();
    point_t top{f_r.pos.x, f_r.pos.y + f_r.height / 2};
    point_t bot{f_r.pos.x, f_r.pos.y - f_r.height / 2};
    point_t lft{f_r.pos.x - f_r.width / 2, f_r.pos.y};
    point_t right{f_r.pos.x + f_r.width / 2, f_r.pos.y};
    for (size_t i = 0; i < arr_size; i++)
    {
      rectangle_t rect = shapes[i]->getFrameRect();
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
    rectangle_t big_rect{right.x - lft.x, top.y - bot.y, {lft.x + (right.x - lft.x) / 2, bot.y + (top.y - bot.y) / 2}};
    std::cout << big_rect.pos.x << "\n"
              << big_rect.pos.y << "\n"
              << big_rect.height << "\n"
              << big_rect.width << "\n";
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
      double x = shapes[i]->getFrameRect().pos.x;
      double y = shapes[i]->getFrameRect().pos.y;
      shapes[i]->move(scale_point.x + scale_coef * (x - scale_point.x), scale_point.y + scale_coef * (y - scale_point.y), 0);
    }
  }
}

int main()
{
  size_t arr_size = 3;
  Shape **shapes = new Shape *[arr_size]
  {
    new Rectangle(5, 7, 3, 3),
        new Xquare(9, -4, 6),
        new Rubber(2, 5, 2, -5, 3, -6)
  };
  double scale_coef = 1;
  point_t scale_point{0, 0};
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
    for (size_t i = 0; i < arr_size; ++i)
    {
      delete shapes[i];
    }
    delete[] shapes;
    return 1;
  }
  stamboliyski::scaleAll(shapes, arr_size, scale_point, scale_coef);
  stamboliyski::printShapeInfo(shapes, arr_size);
  for (size_t i = 0; i < arr_size; ++i)
  {
    delete shapes[i];
  }
  delete[] shapes;
  return 0;
}
