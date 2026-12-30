#include <iostream>
#include <stdexcept>

#include "common/base_types.hpp"
#include "common/rectangle.hpp"
#include "common/rubber.hpp"
#include "common/shape.hpp"
#include "common/xquare.hpp"
#include "common/comp_shape.hpp"

namespace stamboliyski
{
  void rectanglePrinter(rectangle_t r)
  {
    std::cout << "rectangle height : " << r.height << "\n";
    std::cout << "rectangle width : " << r.width << "\n";
    std::cout << "rectangle pos x : " << r.pos.x << "\n";
    std::cout << "rectangle pos y : " << r.pos.y << "\n";
  }

  double figureArea(const Shape *shape)
  {
    return shape->getArea();
  }
  double figureArea(const CompositeShape &comp_shape)
  {
    double sum_area = 0;
    size_t size = comp_shape.size();
    for (size_t i = 0; i < size; i++)
    {
      sum_area += comp_shape.at(i).getArea();
    }
    return sum_area;
  }

  double figureSumArea(Shape **shapes, size_t arr_size)
  {
    double sumarea = 0;
    for (size_t i = 0; i < arr_size; i++)
    {
      sumarea += shapes[i]->getArea();
    }
    return sumarea;
  }
  double figureSumArea(CompositeShape **comp_shape, size_t arr_size)
  {
    double sumarea = 0;
    for (size_t i = 0; i < arr_size; i++)
    {
      sumarea += figureArea(*comp_shape[i]);
    }
    return sumarea;
  }

  rectangle_t borderRect(const Shape *shape)
  {
    return shape->getFrameRect();
  }
  rectangle_t borderRectAll(Shape **shapes, size_t arr_size)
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
    return big_rect;
  }
  rectangle_t borderRect(const CompositeShape &comp_shape)
  {
    return borderRectAll(comp_shape.shapes(), comp_shape.size());
  }

  rectangle_t borderRectAll(CompositeShape **comp_shape, size_t arr_size)
  {
    rectangle_t f_r = borderRect(*comp_shape[0]);
    point_t top{f_r.pos.x, f_r.pos.y + f_r.height / 2};
    point_t bot{f_r.pos.x, f_r.pos.y - f_r.height / 2};
    point_t lft{f_r.pos.x - f_r.width / 2, f_r.pos.y};
    point_t right{f_r.pos.x + f_r.width / 2, f_r.pos.y};
    for (size_t i = 0; i < arr_size; i++)
    {
      rectangle_t rect = borderRect(*comp_shape[i]);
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
    return big_rect;
  }

  void printShapeInfo(Shape **shapes, size_t arr_size)
  {
    for (size_t i = 0; i < arr_size; i++)
    {
      std::cout << "Shape " << i + 1 << " / " << arr_size << " :\n";
      std::cout << "Shape area" << figureArea(shapes[i]) << "\n";
      rectanglePrinter(borderRect(shapes[i]));
    }
    std::cout << "Area of all shapes in collection : " << figureSumArea(shapes, arr_size) << "\n";
    rectanglePrinter(borderRectAll(shapes, arr_size));
  }
  void printShapeInfo(CompositeShape **comp_shape, size_t arr_size)
  {
    std::cout << "Printing composite shapes and their subshapes\n";
    for (size_t i = 0; i < arr_size; i++)
    {
      std::cout << "Composite_Shape " << i + 1 << " / " << arr_size << " :\n";
      std::cout << "Size : " << comp_shape[i]->size() << "\n";
      std::cout << "Shapes contained:\n";
      printShapeInfo(comp_shape[i]->shapes(), comp_shape[i]->size());
    }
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
  void scaleAll(CompositeShape **comp_shape, size_t arr_size, point_t scale_point, double scale_coef)
  {
    for (size_t i = 0; i < arr_size; i++)
    {
      scaleAll(comp_shape[i]->shapes(), comp_shape[i]->size(), scale_point, scale_coef);
    }
  }
}

int main()
{
  size_t arr_size = 2;
  stamboliyski::CompositeShape **comp_shapes = nullptr;

  try
  {
    comp_shapes = new stamboliyski::CompositeShape *[arr_size]
    { new stamboliyski::CompositeShape(), new stamboliyski::CompositeShape() };

    comp_shapes[0]->append(stamboliyski::Rectangle(5.0, 7.0, 3.0, 3.0));
    comp_shapes[0]->append(stamboliyski::Xquare(9.0, -4.0, 6.0));
    comp_shapes[0]->preappend(stamboliyski::Rubber(2.0, 5.0, 2.0, -5.0, 3.0, -6.0));

    comp_shapes[1]->append(stamboliyski::Rectangle(4.0, 2.0, 0.0, 0.0));
    comp_shapes[1]->append(stamboliyski::Xquare(3.0, 10.0, -2.0));

    std::cout << "before scaling\n";
    stamboliyski::printShapeInfo(comp_shapes, arr_size);
    std::cout << "area of all Comp_Shapes: "
              << stamboliyski::figureSumArea(comp_shapes, arr_size) << "\n";
    std::cout << "big rectangle:\n";
    stamboliyski::rectanglePrinter(stamboliyski::borderRectAll(comp_shapes, arr_size));

    stamboliyski::point_t scale_point{0, 0};
    double scale_coef = 1;

    std::cout << "\nEnter scale point (x y) and scale coefficient: ";
    if (!(std::cin >> scale_point.x >> scale_point.y >> scale_coef))
    {
      throw std::invalid_argument("Invalid input format for scale parameters");
    }
    if (scale_coef <= 0)
    {
      throw std::invalid_argument("Scale coefficient must be greater than 0");
    }

    stamboliyski::scaleAll(comp_shapes, arr_size, scale_point, scale_coef);

    std::cout << "\nafter scaling\n";
    stamboliyski::printShapeInfo(comp_shapes, arr_size);
    std::cout << "area of all Comp_Shapes: "
              << stamboliyski::figureSumArea(comp_shapes, arr_size) << "\n";
    std::cout << "Big rectangle:\n";
    stamboliyski::rectanglePrinter(stamboliyski::borderRectAll(comp_shapes, arr_size));
  }
  catch (const std::invalid_argument &e)
  {
    std::cerr << "invalid arg " << e.what() << "\n";
    if (comp_shapes != nullptr)
    {
      for (size_t i = 0; i < arr_size; ++i)
      {
        delete comp_shapes[i];
      }
      delete[] comp_shapes;
    }
    return 1;
  }
  catch (const std::bad_alloc &e)
  {
    std::cerr << "Bad Alloc " << e.what() << "\n";
    if (comp_shapes != nullptr)
    {
      for (size_t i = 0; i < arr_size; ++i)
      {
        delete comp_shapes[i];
      }
      delete[] comp_shapes;
    }
    return 2;
  }

  for (size_t i = 0; i < arr_size; ++i)
  {
    delete comp_shapes[i];
  }
  delete[] comp_shapes;

  return 0;
}
