#include <demo.hpp>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

namespace
{
  void printFrame(rectangle_t frame)
  {
    std::cout << "(width " << frame.width << ", height " << frame.height << ", center (" << frame.pos.x << ", "
              << frame.pos.y << "))\n";
  }
}

scaling_t readScaling()
{
  std::cout << "Enter anchor point x y and scale factor: ";
  scaling_t input{};
  if (!(std::cin >> input.anchor.x >> input.anchor.y >> input.factor) || !std::isfinite(input.anchor.x)
      || !std::isfinite(input.anchor.y) || !std::isfinite(input.factor) || input.factor <= 0.0)
  {
    throw std::invalid_argument("Expected finite coordinates and a positive scale factor");
  }
  std::string rest;
  if (std::getline(std::cin, rest) && rest.find_first_not_of(" \t\r") != std::string::npos)
  {
    throw std::invalid_argument("Unexpected characters after scale factor");
  }
  return input;
}

void printShape(std::size_t number, const Shape& shape)
{
  const int precision = 8;
  std::cout << std::setprecision(precision) << "Figure " << number << ": area = " << shape.getArea() << ", frame = ";
  printFrame(shape.getFrameRect());
}

void printTotals(double area, rectangle_t frame)
{
  std::cout << "Total area = " << area << '\n' << "Overall frame = ";
  printFrame(frame);
}
