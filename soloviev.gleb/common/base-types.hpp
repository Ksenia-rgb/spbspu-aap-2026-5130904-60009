#ifndef SOLOVIEV_BASE_TYPES_HPP
#define SOLOVIEV_BASE_TYPES_HPP

namespace soloviev {
  struct point_t {
    double x;
    double y;
  };

  struct rectangle_t {
    double width;
    double height;
    point_t pos;
  };
}

#endif
