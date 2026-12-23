// rectangle.hpp
#ifndef P5_RECTANGLE_HPP
#define P5_RECTANGLE_HPP

#include "shape.hpp"

namespace mishenko {

class Rectangle : public Shape {
public:
    Rectangle(double width, double height, point_t pos);
    virtual ~Rectangle();

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

    double getWidth() const;
    double getHeight() const;
    point_t getPosition() const;

private:
    double width_;
    double height_;
    point_t pos_;
};

} // namespace mishenko

#endif // P5_RECTANGLE_HPP