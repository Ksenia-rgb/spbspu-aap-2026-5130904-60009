#include "shape-utils.hpp"
#include <algorithm>
#include <iomanip>
#include <ostream>
#include <stdexcept>
#include "geometry.hpp"

double yuzhakov::getTotalArea(const Shape* const* shapes, const size_t count)
{
  double total = 0.0;
  for (size_t i = 0; i < count; ++i)
  {
    total += shapes[i]->getArea();
  }
  return total;
}

yuzhakov::rectangle_t yuzhakov::getTotalFrame(const Shape* const* shapes, const size_t count)
{
  if ((shapes == nullptr) || (count == 0))
  {
    throw std::invalid_argument("No shapes");
  }
  const rectangle_t first = shapes[0]->getFrameRect();
  point_t min = getMin(first);
  point_t max = getMax(first);
  for (size_t i = 1; i < count; ++i)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();
    const point_t frameMin = getMin(frame);
    const point_t frameMax = getMax(frame);
    min.x = std::min(min.x, frameMin.x);
    min.y = std::min(min.y, frameMin.y);
    max.x = std::max(max.x, frameMax.x);
    max.y = std::max(max.y, frameMax.y);
  }
  return makeFrame(min, max);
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

std::ostream& yuzhakov::printFrame(std::ostream& out, const rectangle_t& frame)
{
  const point_t min = getMin(frame);
  const point_t max = getMax(frame);
  out << min.x << ' ' << min.y << ' ' << max.x << ' ' << max.y;
  return out;
}

std::ostream& yuzhakov::printShapes(std::ostream& out, const Shape* const* shapes, const size_t count)
{
  const int precision = 1;
  out << std::fixed << std::setprecision(precision);
  for (size_t i = 0; i < count; ++i)
  {
    out << shapes[i]->getArea() << ' ';
    printFrame(out, shapes[i]->getFrameRect());
    out << '\n';
  }
  out << getTotalArea(shapes, count) << ' ';
  printFrame(out, getTotalFrame(shapes, count));
  out << '\n';
  return out;
}
