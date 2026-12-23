// main.cpp
#include <iostream>
#include "common/rectangle.hpp"
#include "common/square.hpp"
#include "common/triangle.hpp"

namespace mishenko {

void printShapeInfo(const Shape &shape) {
    rectangle_t frame = shape.getFrameRect();
    std::cout << "Area: " << shape.getArea() << "\n";
    std::cout << "Frame rectangle: width=" << frame.width << ", height=" << frame.height << ", pos=(" << frame.pos.x << ", " << frame.pos.y << ")\n";
}

} // namespace mishenko

int main() {
    mishenko::point_t p;
    double k;
    std::cout << "Enter x, y coordinates (point): ";
    std::cin >> p.x >> p.y;
    std::cout << "Enter scaling factor k (>0): ";
    std::cin >> k;
    if (k <= 0) {
        std::cerr << "Scaling factor must be positive.\n";
        return 1;
    }

    mishenko::Rectangle rect(4.0, 6.0, p);
    mishenko::Square square(5.0, p);
    mishenko::Triangle triangle(
        {p.x, p.y+1.0},
        {p.x+1.0, p.y-1.0},
        {p.x-1.0, p.y-1.0}
    );

    std::cout << "Before scaling:" << std::endl;
    std::cout << "Rectangle: " << std::endl;
    mishenko::printShapeInfo(rect);
    std::cout << "Square: " << std::endl;
    mishenko::printShapeInfo(square);
    std::cout << "Triangle: " << std::endl;
    mishenko::printShapeInfo(triangle);

    rect.scale(k);
    square.scale(k);
    triangle.scale(k);

    std::cout << "After scaling by factor " << k << ":" << std::endl;
    std::cout << "Rectangle: " << std::endl;
    mishenko::printShapeInfo(rect);
    std::cout << "Square: " << std::endl;
    mishenko::printShapeInfo(square);
    std::cout << "Triangle: " << std::endl;
    mishenko::printShapeInfo(triangle);

    return 0;
  }
}
