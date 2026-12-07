#include <iostream>
#include <limits>

namespace sokolova {

  int processSequence()
  {
    int x = 0;

    if (!(std::cin >> x)) {
      std::cerr << "Input error\n";
      return 1;
    }

    if (x == 0) {
      std::cout << 0 << std::endl;
      std::cout << 0 << std::endl;
      return 0;
    }

    int prev = x;

    size_t eql_len = 1;
    size_t eql_max_len = 1;

    size_t dec_len = 1;
    size_t dec_max_len = 1;

    bool eql_ok = true;
    bool dec_ok = true;

    while (true) {
      if (!(std::cin >> x)) {
        std::cerr << "Input error\n";
        return 1;
      }

      if (x == 0) {
        break;
      }

      if (eql_ok) {
        if (x == prev) {
          if (eql_len == std::numeric_limits< size_t >::max()) {
            eql_ok = false;
          } else {
            eql_len++;
          }
        } else {
          eql_len = 1;
        }

        if (eql_ok && eql_len > eql_max_len) {
          eql_max_len = eql_len;
        }
      }

      if (dec_ok) {
        if (x <= prev) {
          if (dec_len == std::numeric_limits< size_t >::max()) {
            dec_ok = false;
          } else {
            dec_len++;
          }
        } else {
          dec_len = 1;
        }

        if (dec_ok && dec_len > dec_max_len) {
          dec_max_len = dec_len;
        }
      }

      prev = x;
    }

    if (eql_ok) {
      std::cout << eql_max_len << std::endl;
    } else {
      std::cerr << "Overflow error in EQL-SEQ\n";
    }

    if (dec_ok) {
      std::cout << dec_max_len << std::endl;
    } else {
      std::cerr << "Overflow error in MON-DEC\n";
    }

    if (!eql_ok || !dec_ok) {
      return 2;
    }

    return 0;
  }

}

int main()
{
  return sokolova::processSequence();
}
