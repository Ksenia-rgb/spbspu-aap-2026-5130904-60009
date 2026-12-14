#include "shape-utils.hpp"
#include <algorithm>
#include <ostream>
#include <stdexcept>

namespace chugunov {
  rectangle_t unite(rectangle_t first, rectangle_t second)
  {
    double const left = std::min(first.pos.x - first.width / 2.0, second.pos.x - second.width / 2.0);
    double const right = std::max(first.pos.x + first.width / 2.0, second.pos.x + second.width / 2.0);
    double const bottom = std::min(first.pos.y - first.height / 2.0, second.pos.y - second.height / 2.0);
    double const top = std::max(first.pos.y + first.height / 2.0, second.pos.y + second.height / 2.0);
    return {right - left, top - bottom, {(left + right) / 2.0, (bottom + top) / 2.0}};
  }

  void scaleAbout(Shape &shape, point_t p, double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("scale must be pos");
    }
    point_t const before = shape.getFrameRect().pos;
    shape.move(p);
    point_t const after = shape.getFrameRect().pos;
    shape.scale(k);
    shape.move(k * (before.x - after.x), k * (before.y - after.y));
  }

  void printFrame(std::ostream &output, rectangle_t frame)
  {
    output << "width = " << frame.width << ", height = " << frame.height;
    output << ", center = (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }
}
