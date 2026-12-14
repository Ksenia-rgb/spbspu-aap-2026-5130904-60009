#include <shape-operations.hpp>
#include <algorithm>
#include <cmath>
#include <stdexcept>

double totalArea(Shape* const* shapes, std::size_t count)
{
  double area = 0.0;
  for (std::size_t i = 0; i < count; ++i)
  {
    area += shapes[i]->getArea();
  }
  return area;
}

rectangle_t boundingBox(Shape* const* shapes, std::size_t count)
{
  double left = 0.0;
  double right = 0.0;
  double bottom = 0.0;
  double top = 0.0;
  bool hasFrame = false;
  for (std::size_t i = 0; i < count; ++i)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();
    if (frame.width == 0.0 && frame.height == 0.0)
    {
      continue;
    }
    if (!hasFrame)
    {
      left = right = frame.pos.x;
      bottom = top = frame.pos.y;
      hasFrame = true;
    }
    left = std::min(left, frame.pos.x - frame.width / 2.0);
    right = std::max(right, frame.pos.x + frame.width / 2.0);
    bottom = std::min(bottom, frame.pos.y - frame.height / 2.0);
    top = std::max(top, frame.pos.y + frame.height / 2.0);
  }
  return {right - left, top - bottom, {(left + right) / 2.0, (bottom + top) / 2.0}};
}

void scaleAround(Shape& shape, point_t anchor, double factor)
{
  if (!std::isfinite(factor) || factor <= 0.0 || !std::isfinite(anchor.x) || !std::isfinite(anchor.y))
  {
    throw std::invalid_argument("Invalid scaling parameters");
  }
  const point_t before = shape.getFrameRect().pos;
  shape.move(anchor);
  const point_t afterMove = shape.getFrameRect().pos;
  shape.scale(factor);
  shape.move((before.x - afterMove.x) * factor, (before.y - afterMove.y) * factor);
}

void scaleAll(Shape* const* shapes, std::size_t count, point_t anchor, double factor)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    scaleAround(*shapes[i], anchor, factor);
  }
}
