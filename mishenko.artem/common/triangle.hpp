// triangle.hpp
#ifndef P5_TRIANGLE_HPP
#define P5_TRIANGLE_HPP

#include "shape.hpp"

namespace mishenko {

class Triangle : public Shape {
public:
    Triangle(point_t a, point_t b, point_t c);
    virtual ~Triangle();

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

    point_t getA() const;
    point_t getB() const;
    point_t getC() const;
    point_t getCentroid() const;

private:
    point_t a_;
    point_t b_;
    point_t c_;
    point_t centroid_;
    void updateCentroid();
    double calculateArea() const;
    bool isValidTriangle() const;
};

} // namespace mishenko

#endif // P5_TRIANGLE_HPP