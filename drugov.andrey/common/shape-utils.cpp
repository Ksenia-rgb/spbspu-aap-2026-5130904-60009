#include "shape-utils.hpp"
#include "base-types.hpp"
#include "shape.hpp"
namespace drugov
{
  void scaleAround(Shape &shape, const point_t &center, double factor)
  {
    const point_t before = shape.getFrameRect().pos;
    shape.scale(factor);
    const point_t after = shape.getFrameRect().pos;
    const point_t target = {center.x + (before.x - center.x) * factor, center.y + (before.y - center.y) * factor};
    shape.move(target.x - after.x, target.y - after.y);
  }

  rectangle_t joinFrames(const rectangle_t &lhs, const rectangle_t &rhs)
  {
    const double lhs_left = lhs.pos.x - lhs.width / two;
    const double lhs_right = lhs.pos.x + lhs.width / two;
    const double lhs_bottom = lhs.pos.y - lhs.height / two;
    const double lhs_top = lhs.pos.y + lhs.height / two;
    const double rhs_left = rhs.pos.x - rhs.width / two;
    const double rhs_right = rhs.pos.x + rhs.width / two;
    const double rhs_bottom = rhs.pos.y - rhs.height / two;
    const double rhs_top = rhs.pos.y + rhs.height / two;

    const double left = lhs_left < rhs_left ? lhs_left : rhs_left;
    const double right = lhs_right > rhs_right ? lhs_right : rhs_right;
    const double bottom = lhs_bottom < rhs_bottom ? lhs_bottom : rhs_bottom;
    const double top = lhs_top > rhs_top ? lhs_top : rhs_top;

    return {right - left, top - bottom, {(left + right) / two, (bottom + top) / two}};
  }
}
