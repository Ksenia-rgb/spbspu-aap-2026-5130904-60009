// base-types.hpp
#ifndef P5_BASE_TYPES_HPP
#define P5_BASE_TYPES_HPP

namespace mishenko {

struct point_t {
    double x;
    double y;
};

struct rectangle_t {
    double width;
    double height;
    point_t pos;
};

} // namespace mishenko

#endif // P5_BASE_TYPES_HPP