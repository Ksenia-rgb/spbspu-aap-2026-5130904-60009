#include "shape-utils.hpp"
#include <algorithm>
#include <iomanip>
#include <ostream>
#include <stdexcept>
#include "composite-shape.hpp"
#include "geometry.hpp"

namespace
{
  yuzhakov::rectangle_t joinFrames(const yuzhakov::rectangle_t& left, const yuzhakov::rectangle_t& right)
  {
    const yuzhakov::point_t leftMin = yuzhakov::getMin(left);
    const yuzhakov::point_t leftMax = yuzhakov::getMax(left);
    const yuzhakov::point_t rightMin = yuzhakov::getMin(right);
    const yuzhakov::point_t rightMax = yuzhakov::getMax(right);
    const yuzhakov::point_t min{std::min(leftMin.x, rightMin.x), std::min(leftMin.y, rightMin.y)};
    const yuzhakov::point_t max{std::max(leftMax.x, rightMax.x), std::max(leftMax.y, rightMax.y)};
    return yuzhakov::makeFrame(min, max);
  }

  void setPrecision(std::ostream& out)
  {
    const int precision = 1;
    out << std::fixed << std::setprecision(precision);
  }

  void printLine(std::ostream& out, const double area, const yuzhakov::rectangle_t& frame)
  {
    out << area << ' ';
    yuzhakov::printFrame(out, frame);
    out << '\n';
  }
}

double yuzhakov::getTotalArea(const Shape* const* shapes, const size_t count)
{
  double total = 0.0;
  for (size_t i = 0; i < count; ++i)
  {
    total += shapes[i]->getArea();
  }
  return total;
}

double yuzhakov::getTotalArea(const CompositeShape& shapes)
{
  double total = 0.0;
  for (size_t i = 0; i < shapes.size(); ++i)
  {
    total += shapes.get(i).getArea();
  }
  return total;
}

yuzhakov::rectangle_t yuzhakov::getTotalFrame(const Shape* const* shapes, const size_t count)
{
  if ((shapes == nullptr) || (count == 0))
  {
    throw std::invalid_argument("No shapes");
  }
  rectangle_t total = shapes[0]->getFrameRect();
  for (size_t i = 1; i < count; ++i)
  {
    total = joinFrames(total, shapes[i]->getFrameRect());
  }
  return total;
}

yuzhakov::rectangle_t yuzhakov::getTotalFrame(const CompositeShape& shapes)
{
  rectangle_t total = shapes.first().getFrameRect();
  for (size_t i = 1; i < shapes.size(); ++i)
  {
    total = joinFrames(total, shapes.get(i).getFrameRect());
  }
  return total;
}

void yuzhakov::scaleAt(Shape& shape, const point_t& point, const double ratio)
{
  checkRatio(ratio);
  const point_t before = shape.getFrameRect().pos;
  shape.move(point);
  const point_t after = shape.getFrameRect().pos;
  shape.scale(ratio);
  const double dx = (before.x - after.x) * ratio;
  const double dy = (before.y - after.y) * ratio;
  shape.move(dx, dy);
}

void yuzhakov::scaleAll(Shape* const* shapes, const size_t count, const point_t& point, const double ratio)
{
  checkRatio(ratio);
  for (size_t i = 0; i < count; ++i)
  {
    scaleAt(*shapes[i], point, ratio);
  }
}

void yuzhakov::scaleAll(CompositeShape& shapes, const point_t& point, const double ratio)
{
  checkRatio(ratio);
  for (size_t i = 0; i < shapes.size(); ++i)
  {
    scaleAt(shapes.get(i), point, ratio);
  }
}

std::ostream& yuzhakov::printFrame(std::ostream& out, const rectangle_t& frame)
{
  const point_t min = getMin(frame);
  const point_t max = getMax(frame);
  out << min.x << ' ' << min.y << ' ' << max.x << ' ' << max.y;
  return out;
}

std::ostream& yuzhakov::printShapes(std::ostream& out, const Shape* const* shapes, const size_t count)
{
  setPrecision(out);
  for (size_t i = 0; i < count; ++i)
  {
    printLine(out, shapes[i]->getArea(), shapes[i]->getFrameRect());
  }
  printLine(out, getTotalArea(shapes, count), getTotalFrame(shapes, count));
  return out;
}

std::ostream& yuzhakov::printShapes(std::ostream& out, const CompositeShape& shapes)
{
  setPrecision(out);
  for (size_t i = 0; i < shapes.size(); ++i)
  {
    printLine(out, shapes.get(i).getArea(), shapes.get(i).getFrameRect());
  }
  printLine(out, getTotalArea(shapes), getTotalFrame(shapes));
  return out;
}
