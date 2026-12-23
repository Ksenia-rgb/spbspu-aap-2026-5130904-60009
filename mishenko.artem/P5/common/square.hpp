// square.hpp
#ifndef P5_SQUARE_HPP
#define P5_SQUARE_HPP

#include "shape.hpp"

namespace mishenko {

class Square : public Shape {
public:
    Square(double side, point_t pos);
    virtual ~Square();

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

    double getSide() const;
    point_t getPosition() const;

private:
    double side_;
    point_t pos_;
};

} // namespace mishenko

#endif // P5_SQUARE_HPP