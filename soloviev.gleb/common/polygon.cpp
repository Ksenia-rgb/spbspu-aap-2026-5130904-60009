#include <polygon.hpp>
#include <cmath>
#include <stdexcept>

namespace soloviev {
  double cross(const point_t &a, const point_t &b)
  {
    return a.x * b.y - a.y * b.x;
  }

  double area2(const point_t *pts, std::size_t n)
  {
    double sum = 0.0;
    for (std::size_t i = 0; i < n; ++i) {
      sum += cross(pts[i], pts[(i + 1) % n]);
    }
    return sum;
  }
}

soloviev::Polygon::Polygon(const point_t *pts, std::size_t n):
  pts_(nullptr),
  n_(n)
{
  if (pts == nullptr || n < 3) {
    throw std::invalid_argument("Invalid polygon");
  }
  for (std::size_t i = 0; i < n; ++i) {
    if (!std::isfinite(pts[i].x) || !std::isfinite(pts[i].y)) {
      throw std::invalid_argument("Invalid point");
    }
  }
  const double A = area2(pts, n);
  if (A == 0.0 || !std::isfinite(A)) {
    throw std::invalid_argument("Invalid polygon area");
  }
  pts_ = new point_t[n];
  for (std::size_t i = 0; i < n; ++i) {
    pts_[i] = pts[i];
  }
}

soloviev::Polygon::~Polygon()
{
  delete[] pts_;
}

double soloviev::Polygon::getArea() const
{
  return std::abs(area2(pts_, n_)) / 2.0;
}

soloviev::point_t soloviev::Polygon::center() const
{
  point_t pos = {0.0, 0.0};
  double sum = 0.0;
  for (std::size_t i = 0; i < n_; ++i) {
    const point_t &a = pts_[i];
    const point_t &b = pts_[(i + 1) % n_];
    const double C = cross(a, b);
    sum += C;
    pos.x += (a.x + b.x) * C;
    pos.y += (a.y + b.y) * C;
  }
  return {pos.x / (3.0 * sum), pos.y / (3.0 * sum)};
}

soloviev::rectangle_t soloviev::Polygon::getFrameRect() const
{
  double left = pts_[0].x;
  double right = left;
  double bot = pts_[0].y;
  double top = bot;
  for (std::size_t i = 1; i < n_; ++i) {
    const point_t &p = pts_[i];
    left = p.x < left ? p.x : left;
    right = p.x > right ? p.x : right;
    bot = p.y < bot ? p.y : bot;
    top = p.y > top ? p.y : top;
  }
  return {right - left, top - bot, {(left + right) / 2.0, (bot + top) / 2.0}};
}

void soloviev::Polygon::move(const point_t &pos)
{
  const point_t C = center();
  move(pos.x - C.x, pos.y - C.y);
}

void soloviev::Polygon::move(double dx, double dy)
{
  if (!std::isfinite(dx) || !std::isfinite(dy)) {
    throw std::invalid_argument("Invalid position");
  }
  for (std::size_t i = 0; i < n_; ++i) {
    pts_[i].x += dx;
    pts_[i].y += dy;
  }
}

void soloviev::Polygon::scale(double k)
{
  if (!(k > 0.0) || !std::isfinite(k)) {
    throw std::invalid_argument("Invalid scale");
  }
  const point_t C = center();
  for (std::size_t i = 0; i < n_; ++i) {
    pts_[i].x = C.x + (pts_[i].x - C.x) * k;
    pts_[i].y = C.y + (pts_[i].y - C.y) * k;
  }
}

soloviev::Shape *soloviev::Polygon::clone() const
{
  return new Polygon(pts_, n_);
}
