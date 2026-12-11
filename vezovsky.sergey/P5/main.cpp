#include <exception>
#include <iostream>
#include "../common/scaling-demo.hpp"

int main()
{
  try
  {
    vezovsky::DemoFigures figures = vezovsky::makeDemoFigures();
    vezovsky::shape_array_t shapes{};
    vezovsky::fillDemoView(figures, shapes);
    return vezovsky::runScalingDemo(shapes);
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return vezovsky::error_code;
  }
}
