// square.cpp
#include "square.hpp"
#include <stdexcept>

namespace mishenko {

Square::Square(double side, point_t pos) : side_(side), pos_(pos) {
    if (side <= 0.0) {
        throw std::invalid_argument("Side must be positive");
    }
}

Square::~Square() {}

double Square::getArea() const {
    return side_ * side_;
}

rectangle_t Square::getFrameRect() const {
    return rectangle_t{ side_, side_, pos_ };
}

void Square::move(point_t p) {
    pos_ = p;
}

void Square::move(double dx, double dy) {
    pos_.x += dx;
    pos_.y += dy;
}

void Square::scale(double k) {
    if (k <= 0.0) {
        throw std::invalid_argument("Scaling factor must be positive");
    }
    side_ *= k;
}

double Square::getSide() const {
    return side_;
}

point_t Square::getPosition() const {
    return pos_;
}

} // namespace mishenko