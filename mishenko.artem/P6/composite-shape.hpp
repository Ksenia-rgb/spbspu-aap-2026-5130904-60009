#ifndef P6_COMPOSITESHAPE_HPP
#define P6_COMPOSITESHAPE_HPP

#include "../common/shape.hpp"

namespace mishenko {

class CompositeShape : public Shape {
public:
    CompositeShape();
    CompositeShape(const CompositeShape &other);
    CompositeShape& operator=(const CompositeShape &other);
    ~CompositeShape();

    void addShape(const Shape &shape);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;

private:
    Shape** shapes_;
    size_t size_;
    size_t capacity_;
    void ensureCapacity(size_t minCapacity);
    void clear();
};

} // namespace mishenko

#endif // P6_COMPOSITESHAPE_HPP