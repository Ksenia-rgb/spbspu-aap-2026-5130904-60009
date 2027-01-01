#include <cstddef>
#include <exception>
#include <iostream>
#include "base-types.hpp"
#include "bubble.hpp"
#include "composite-shape.hpp"
#include "rectangle.hpp"
#include "ring.hpp"
#include "shape-utils.hpp"

namespace chugunov {
  const size_t SHAPES_COUNT = 3;
  const int ERROR_CODE = 1;

  void printInfo(std::ostream &output, const CompositeShape &composite, const char *const *names)
  {
    for (size_t i = 0; i < composite.size(); ++i) {
      output << names[i] << ": area = " << composite.at(i).getArea() << "; frame: ";
      printFrame(output, composite.at(i).getFrameRect());
    }
    output << "total area = " << composite.getArea() << '\n';
    output << "total frame: ";
    printFrame(output, composite.getFrameRect());
  }

  void scaleAll(CompositeShape &composite, point_t p, double k)
  {
    for (size_t i = 0; i < composite.size(); ++i) {
      scaleAbout(composite.at(i), p, k);
    }
  }
}

int main()
{
  using namespace chugunov;

  point_t scalePoint = {0.0, 0.0};
  double k = 0.0;
  std::cout << "enter x y and scale: ";
  if (!(std::cin >> scalePoint.x >> scalePoint.y >> k)) {
    std::cerr << "invalid input\n";
    return ERROR_CODE;
  }
  if (k <= 0.0) {
    std::cerr << "scale must be pos\n";
    return ERROR_CODE;
  }

  try {
    CompositeShape composite;
    composite.preappend(Ring({-3.0, 0.0}, 5.0, 2.0));
    composite.append(Rectangle({1.0, 2.0}, 4.0, 2.0));
    composite.add(1, Bubble({5.0, 5.0}, 3.0, {6.0, 4.0}));
    const char *const names[SHAPES_COUNT] = {"Ring", "Bubble", "Rectangle"};

    CompositeShape copy(composite);
    std::cout << "before scaling:\n";
    printInfo(std::cout, composite, names);
    scaleAll(composite, scalePoint, k);
    std::cout << "after scaling:\n";
    printInfo(std::cout, composite, names);
    std::cout << "copy:\n";
    printInfo(std::cout, copy, names);
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return ERROR_CODE;
  }
  return 0;
}
