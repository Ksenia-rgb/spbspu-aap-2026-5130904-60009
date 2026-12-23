#include <iostream>
#include "composite-shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/square.hpp"
#include "../common/triangle.hpp"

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

    mishenko::CompositeShape composite;
    composite.addShape(rect);
    composite.addShape(square);
    composite.addShape(triangle);

    std::cout << "CompositeShape before scaling:" << std::endl;
    std::cout << "Area: " << composite.getArea() << "\n";
    auto frame = composite.getFrameRect();
    std::cout << "Frame rectangle: width=" << frame.width << ", height=" << frame.height << ", pos=(" << frame.pos.x << ", " << frame.pos.y << ")\n";

    composite.scale(k);

    std::cout << "CompositeShape after scaling by factor " << k << ":" << std::endl;
    std::cout << "Area: " << composite.getArea() << "\n";
    frame = composite.getFrameRect();
    std::cout << "Frame rectangle: width=" << frame.width << ", height=" << frame.height << ", pos=(" << frame.pos.x << ", " << frame.pos.y << ")\n";

    return 0;
}