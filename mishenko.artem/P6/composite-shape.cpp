#include "composite-shape.hpp"
#include <stdexcept>
#include <algorithm>

namespace mishenko {

CompositeShape::CompositeShape() : shapes_(nullptr), size_(0), capacity_(0) {}

CompositeShape::CompositeShape(const CompositeShape &other) : shapes_(nullptr), size_(0), capacity_(0) {
    ensureCapacity(other.size_);
    for (size_t i = 0; i < other.size_; ++i) {
        shapes_[i] = other.shapes_[i]->clone();
    }
    size_ = other.size_;
}

CompositeShape& CompositeShape::operator=(const CompositeShape &other) {
    if (this != &other) {
        clear();
        ensureCapacity(other.size_);
        for (size_t i = 0; i < other.size_; ++i) {
            shapes_[i] = other.shapes_[i]->clone();
        }
        size_ = other.size_;
    }
    return *this;
}

CompositeShape::~CompositeShape() {
    clear();
}

void CompositeShape::clear() {
    for (size_t i = 0; i < size_; ++i) {
        delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
    capacity_ = 0;
}

void CompositeShape::ensureCapacity(size_t minCapacity) {
    if (capacity_ >= minCapacity) {
        return;
    }
    size_t newCapacity = capacity_ == 0 ? 4 : capacity_ * 2;
    while (newCapacity < minCapacity) {
        newCapacity *= 2;
    }
    Shape** newArray = new Shape*[newCapacity];
    for (size_t i = 0; i < size_; ++i) {
        newArray[i] = shapes_[i];
    }
    for (size_t i = size_; i < newCapacity; ++i) {
        newArray[i] = nullptr;
    }
    delete[] shapes_;
    shapes_ = newArray;
    capacity_ = newCapacity;
}

void CompositeShape::addShape(const Shape &shape) {
    ensureCapacity(size_ + 1);
    shapes_[size_] = shape.clone();
    ++size_;
}

double CompositeShape::getArea() const {
    double totalArea = 0.0;
    for (size_t i = 0; i < size_; ++i) {
        totalArea += shapes_[i]->getArea();
    }
    return totalArea;
}

rectangle_t CompositeShape::getFrameRect() const {
    if (size_ == 0) {
        return rectangle_t{0.0, 0.0, point_t{0.0, 0.0}};
    }
    double minX, maxX, minY, maxY;
    {
        rectangle_t frame = shapes_[0]->getFrameRect();
        minX = frame.pos.x - frame.width / 2.0;
        maxX = frame.pos.x + frame.width / 2.0;
        minY = frame.pos.y - frame.height / 2.0;
        maxY = frame.pos.y + frame.height / 2.0;
    }
    for (size_t i = 1; i < size_; ++i) {
        rectangle_t frame = shapes_[i]->getFrameRect();
        double left = frame.pos.x - frame.width / 2.0;
        double right = frame.pos.x + frame.width / 2.0;
        double bottom = frame.pos.y - frame.height / 2.0;
        double top = frame.pos.y + frame.height / 2.0;
        if (left < minX) minX = left;
        if (right > maxX) maxX = right;
        if (bottom < minY) minY = bottom;
        if (top > maxY) maxY = top;
    }
    double width = maxX - minX;
    double height = maxY - minY;
    point_t center{(minX + maxX) / 2.0, (minY + maxY) / 2.0};
    return rectangle_t{width, height, center};
}

void CompositeShape::move(point_t p) {
    rectangle_t frame = getFrameRect();
    double dx = p.x - frame.pos.x;
    double dy = p.y - frame.pos.y;
    move(dx, dy);
}

void CompositeShape::move(double dx, double dy) {
    for (size_t i = 0; i < size_; ++i) {
        shapes_[i]->move(dx, dy);
    }
}

void CompositeShape::scale(double k) {
    if (k <= 0.0) {
        throw std::invalid_argument("Scaling factor must be positive");
    }
    rectangle_t frame = getFrameRect();
    point_t center = frame.pos;
    for (size_t i = 0; i < size_; ++i) {
        rectangle_t shapeFrame = shapes_[i]->getFrameRect();
        double dx = shapeFrame.pos.x - center.x;
        double dy = shapeFrame.pos.y - center.y;
        shapes_[i]->move(center.x + dx * k, center.y + dy * k);
        shapes_[i]->scale(k);
    }
}

Shape* CompositeShape::clone() const {
    return new CompositeShape(*this);
}

} // namespace mishenko