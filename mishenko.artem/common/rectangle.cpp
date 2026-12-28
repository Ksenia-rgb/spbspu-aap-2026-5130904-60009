// rectangle.cpp
#include "rectangle.hpp"
#include <stdexcept>

namespace mishenko {

Rectangle::Rectangle(double width, double height, point_t pos) : width_(width), height_(height), pos_(pos) {
    if (width <= 0.0 || height <= 0.0) {
        throw std::invalid_argument("Width and height must be positive");
    }
}

Rectangle::~Rectangle() {}

double Rectangle::getArea() const {
    return width_ * height_;
}

rectangle_t Rectangle::getFrameRect() const {
    return rectangle_t{ width_, height_, pos_ };
}

void Rectangle::move(point_t p) {
    pos_ = p;
}

void Rectangle::move(double dx, double dy) {
    pos_.x += dx;
    pos_.y += dy;
}

void Rectangle::scale(double k) {
    if (k <= 0.0) {
        throw std::invalid_argument("Scaling factor must be positive");
    }
    width_ *= k;
    height_ *= k;
}

double Rectangle::getWidth() const {
    return width_;
}

double Rectangle::getHeight() const {
    return height_;
}

point_t Rectangle::getPosition() const {
    return pos_;
}

} // namespace mishenko