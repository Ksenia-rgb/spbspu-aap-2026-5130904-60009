#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace anokhin
{
  const double step = 0.05;
  const double error = 1e-6;

  double f(double x, std::size_t k, double err)
  {
    double sum = x;
    double term = x;
    std::size_t n = 1;
    while (n < k && std::fabs(term) > err)
    {
      term = -term * x * x / ((2.0 * static_cast< double >(n)) * (2.0 * static_cast< double >(n) + 1.0));
      sum += term;
      ++n;
    }
    if (std::fabs(term) > err)
    {
      throw std::runtime_error("MATH ERROR");
    }
    return sum;
  }

  int run()
  {
    double left = 0.0;
    double right = 0.0;
    std::size_t k = 0;
    if (!(std::cin >> left >> right >> k))
    {
      std::cerr << "Error: invalid input\n";
      return 1;
    }
    if (k == 0 || left > right)
    {
      std::cerr << "Error: invalid interval or k\n";
      return 1;
    }

    std::cout << std::fixed << std::setprecision(6);
    double x = left;
    while (x <= right + step * 0.5)
    {
      std::cout << x << " ";
      try
      {
        std::cout << f(x, k, error);
      }
      catch (const std::exception &)
      {
        std::cout << "<MATH ERROR>";
      }
      std::cout << " " << std::sin(x) << "\n";
      x += step;
    }
    return 0;
  }
}

int main()
{
  return anokhin::run();
}
