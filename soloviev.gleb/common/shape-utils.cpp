#include <shape-utils.hpp>
#include <cmath>
#include <ostream>
#include <stdexcept>

void soloviev::scaleAll(Shape *const *shapes, std::size_t n, const point_t &pos, double k)
{
  if (!(k > 0.0) || !std::isfinite(k) || !std::isfinite(pos.x) || !std::isfinite(pos.y)) {
    throw std::invalid_argument("Invalid scaling parameters");
  }
  for (std::size_t i = 0; i < n; ++i) {
    const point_t OLD = shapes[i]->getFrameRect().pos;
    const point_t TARGET = {pos.x + k * (OLD.x - pos.x), pos.y + k * (OLD.y - pos.y)};
    shapes[i]->scale(k);
    const point_t CUR = shapes[i]->getFrameRect().pos;
    shapes[i]->move(TARGET.x - CUR.x, TARGET.y - CUR.y);
  }
}

soloviev::rectangle_t soloviev::totalFrame(const Shape *const *shapes, std::size_t n)
{
  if (n == 0) {
    return {0.0, 0.0, {0.0, 0.0}};
  }
  const rectangle_t FIRST = shapes[0]->getFrameRect();
  double left = FIRST.pos.x - FIRST.width / 2.0;
  double right = FIRST.pos.x + FIRST.width / 2.0;
  double bot = FIRST.pos.y - FIRST.height / 2.0;
  double top = FIRST.pos.y + FIRST.height / 2.0;
  for (std::size_t i = 1; i < n; ++i) {
    const rectangle_t R = shapes[i]->getFrameRect();
    const double L = R.pos.x - R.width / 2.0;
    const double RR = R.pos.x + R.width / 2.0;
    const double B = R.pos.y - R.height / 2.0;
    const double T = R.pos.y + R.height / 2.0;
    left = L < left ? L : left;
    right = RR > right ? RR : right;
    bot = B < bot ? B : bot;
    top = T > top ? T : top;
  }
  return {right - left, top - bot, {(left + right) / 2.0, (bot + top) / 2.0}};
}

void soloviev::printShapes(std::ostream &out, const Shape *const *shapes, std::size_t n)
{
  double sum = 0.0;
  for (std::size_t i = 0; i < n; ++i) {
    const double AREA = shapes[i]->getArea();
    const rectangle_t R = shapes[i]->getFrameRect();
    out << AREA << ' ' << R.width << ' ' << R.height << ' ' << R.pos.x << ' ' << R.pos.y << '\n';
    sum += AREA;
  }
  const rectangle_t R = totalFrame(shapes, n);
  out << sum << ' ' << R.width << ' ' << R.height << ' ' << R.pos.x << ' ' << R.pos.y << '\n';
}
