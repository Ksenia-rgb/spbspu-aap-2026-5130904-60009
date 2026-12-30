#include <shape-operations.hpp>
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
  constexpr double TWO = 2.0;
}

double totalArea(Shape* const* shapes, std::size_t count)
{
  double area = 0.0;
  for (std::size_t i = 0; i < count; ++i) {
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
  bool has_frame = false;
  for (std::size_t i = 0; i < count; ++i) {
    const rectangle_t frame = shapes[i]->getFrameRect();
    if (frame.width == 0.0 && frame.height == 0.0) {
      continue;
    }
    if (!has_frame) {
      left = right = frame.pos.x;
      bottom = top = frame.pos.y;
      has_frame = true;
    }
    left = std::min(left, frame.pos.x - frame.width / TWO);
    right = std::max(right, frame.pos.x + frame.width / TWO);
    bottom = std::min(bottom, frame.pos.y - frame.height / TWO);
    top = std::max(top, frame.pos.y + frame.height / TWO);
  }
  return {right - left, top - bottom, {(left + right) / TWO, (bottom + top) / TWO}};
}

void scaleAround(Shape& shape, point_t anchor, double factor)
{
  if (!std::isfinite(factor) || factor <= 0.0 || !std::isfinite(anchor.x) || !std::isfinite(anchor.y)) {
    throw std::invalid_argument("Invalid scaling parameters");
  }
  const point_t before = shape.getFrameRect().pos;
  shape.move(anchor);
  const point_t after_move = shape.getFrameRect().pos;
  shape.scale(factor);
  shape.move((before.x - after_move.x) * factor, (before.y - after_move.y) * factor);
}

void scaleAll(Shape* const* shapes, std::size_t count, point_t anchor, double factor)
{
  for (std::size_t i = 0; i < count; ++i) {
    scaleAround(*shapes[i], anchor, factor);
  }
}
