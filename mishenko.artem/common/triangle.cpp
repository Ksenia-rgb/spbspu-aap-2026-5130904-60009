// triangle.cpp
#include "triangle.hpp"
#include <stdexcept>
#include <algorithm>

namespace mishenko {

Triangle::Triangle(point_t a, point_t b, point_t c) : a_(a), b_(b), c_(c) {
    if (!isValidTriangle()) {
        throw std::invalid_argument("Points do not form a valid triangle");
    }
    updateCentroid();
}

Triangle::~Triangle() {}

void Triangle::updateCentroid() {
    centroid_.x = (a_.x + b_.x + c_.x) / 3.0;
    centroid_.y = (a_.y + b_.y + c_.y) / 3.0;
}

double Triangle::calculateArea() const {
    // Using Shoelace formula
    return 0.5 * std::abs(a_.x * (b_.y - c_.y) + b_.x * (c_.y - a_.y) + c_.x * (a_.y - b_.y));
}

bool Triangle::isValidTriangle() const {
    return calculateArea() > 1e-10; // consider float precision
}

double Triangle::getArea() const {
    return calculateArea();
}

rectangle_t Triangle::getFrameRect() const {
    double minX = std::min({a_.x, b_.x, c_.x});
    double maxX = std::max({a_.x, b_.x, c_.x});
    double minY = std::min({a_.y, b_.y, c_.y});
    double maxY = std::max({a_.y, b_.y, c_.y});
    double width = maxX - minX;
    double height = maxY - minY;
    point_t pos{(minX + maxX) / 2.0, (minY + maxY) / 2.0};
    return rectangle_t{width, height, pos};
}

void Triangle::move(point_t p) {
    double dx = p.x - centroid_.x;
    double dy = p.y - centroid_.y;
    move(dx, dy);
}

void Triangle::move(double dx, double dy) {
    a_.x += dx;
    a_.y += dy;
    b_.x += dx;
    b_.y += dy;
    c_.x += dx;
    c_.y += dy;
    updateCentroid();
}

void Triangle::scale(double k) {
    if (k <= 0.0) {
        throw std::invalid_argument("Scaling factor must be positive");
    }
    // scale relative to centroid
    a_.x = centroid_.x + (a_.x - centroid_.x) * k;
    a_.y = centroid_.y + (a_.y - centroid_.y) * k;
    b_.x = centroid_.x + (b_.x - centroid_.x) * k;
    b_.y = centroid_.y + (b_.y - centroid_.y) * k;
    c_.x = centroid_.x + (c_.x - centroid_.x) * k;
    c_.y = centroid_.y + (c_.y - centroid_.y) * k;
    updateCentroid();
}

point_t Triangle::getA() const {
    return a_;
}

point_t Triangle::getB() const {
    return b_;
}

point_t Triangle::getC() const {
    return c_;
}

point_t Triangle::getCentroid() const {
    return centroid_;
}

} // namespace mishenko