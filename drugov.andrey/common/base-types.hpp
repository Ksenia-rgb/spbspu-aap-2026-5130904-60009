#ifndef BASE_TYPES_HPP
#define BASE_TYPES_HPP

namespace drugov
{
  struct point_t
  {
    double x;
    double y;
  };

  struct rectangle_t
  {
    double width;
    double height;
    point_t pos;
  };

  constexpr double two = 2.0;
  constexpr double pi = 3.14159265358979323846;
  constexpr double sqrt_two = 1.4142135623730951;
}

#endif
