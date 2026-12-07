#include <iostream>
#include <exception>
#include <cmath>
#include <polygon.hpp>
#include <ring.hpp>
#include <rectangle.hpp>
#include <shape-utils.hpp>

int main()
{
  const int IN_ERR = 1;
  soloviev::point_t pos = {0.0, 0.0};
  double k = 0.0;
  if (!(std::cin >> pos.x >> pos.y >> k) || !(k > 0.0)
      || !std::isfinite(k) || !std::isfinite(pos.x) || !std::isfinite(pos.y)) {
    std::cerr << "Invalid input\n";
    return IN_ERR;
  }
  try {
    soloviev::Rectangle r1(2.0, 4.0, {0.0, 0.0});
    soloviev::Rectangle r2(4.0, 2.0, {3.0, 2.0});
    const soloviev::point_t PTS[] = {{0.0, 0.0}, {4.0, 0.0}, {4.0, 1.0}, {1.0, 1.0}, {1.0, 3.0}, {0.0, 3.0}};
    const std::size_t V = sizeof(PTS) / sizeof(PTS[0]);
    soloviev::Polygon poly(PTS, V);
    soloviev::Ring ring(3.0, 1.0, {6.0, 2.0});
    const std::size_t N = 4;
    soloviev::Shape *shapes[N] = {&r1, &r2, &poly, &ring};
    soloviev::printShapes(std::cout, shapes, N);
    soloviev::scaleAll(shapes, N, pos, k);
    soloviev::printShapes(std::cout, shapes, N);
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return IN_ERR;
  }
  return 0;
}
