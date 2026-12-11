#include <iostream>
#include <limits>

namespace sokolova {

  int processSequence()
  {
    constexpr int success = 0;
    constexpr int error = 1;
    constexpr int impossible_calculate = 2;
    int x = 0;

    if (!(std::cin >> x)) {
      std::cerr << "Input error\n";
      return error;
    }

    if (x == 0) {
      std::cout << 0 << std::endl;
      std::cout << 0 << std::endl;
      return success;
    }

    int prev = x;

    size_t eql_len = 1;
    size_t eql_max_len = 1;

    size_t dec_len = 1;
    size_t dec_max_len = 1;

    bool eql_ok = true;
    bool dec_ok = true;

    while ((std::cin >> x) && (x != 0)) {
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
    
    if (!std::cin) {
      std::cerr << "Input error\n";
      return error;
    }

    if (eql_ok) {
      std::cout << eql_max_len << '\n';
    } else {
      std::cerr << "Overflow error in EQL-SEQ\n";
    }

    if (dec_ok) {
      std::cout << dec_max_len << '\n';
    } else {
      std::cerr << "Overflow error in MON-DE\n";
    }

    if (!eql_ok || !dec_ok) {
      return impossible_calculate;
    }

    return success;
  }
}

int main()
{
  return sokolova::processSequence();
}
