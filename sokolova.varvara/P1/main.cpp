#include <iostream>
#include <limits>

namespace sokolova {

  int number4()
  {
    int x = 0;

    if (!(std::cin >> x)) {
      std::cerr << "Input error\n";
      return 1;
    }

    if (x == 0) {
      std::cout << 0 << std::endl;
      return 0;
    }

    int prev = x;
    size_t len = 1;
    size_t max_len = 1;

    while (true) {
      if (!(std::cin >> x)) {
        std::cerr << "Input error\n";
        return 1;
      }

      if (x == 0) {
        break;
      }

      if (x == prev) {
        if (len == std::numeric_limits< size_t >::max()) {
          std::cerr << "Overflow error\n";
          return 2;
        }

        len++;
      } else {
        len = 1;
      }

      if (len > max_len) {
        max_len = len;
      }

      prev = x;
    }

    std::cout << max_len << std::endl;
    return 0;
  }

  int maxDecreasingLength()
  {
    int n = 0;

    if (!(std::cin >> n)) {
      std::cerr << "Input error\n";
      return 1;
    }

    if (n == 0) {
      std::cout << 0 << std::endl;
      return 0;
    }

    int prev = n;
    size_t len = 1;
    size_t max_len = 1;

    while (true) {
      if (!(std::cin >> n)) {
        std::cerr << "Input error\n";
        return 1;
      }

      if (n == 0) {
        break;
      }

      if (n <= prev) {
        if (len == std::numeric_limits< size_t >::max()) {
          std::cerr << "Overflow error\n";
          return 2;
        }

        len++;
      } else {
        len = 1;
      }

      if (len > max_len) {
        max_len = len;
      }

      prev = n;
    }

    std::cout << max_len << std::endl;
    return 0;
  }

}

int main()
{
  int result = sokolova::number4();

  if (result != 0) {
    return result;
  }

  result = sokolova::maxDecreasingLength();

  if (result != 0) {
    return result;
  }

  return 0;
}
