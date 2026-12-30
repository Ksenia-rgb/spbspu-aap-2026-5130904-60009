#include <iostream>
#include <stdexcept>
#include <cstddef>
#include <limits>

namespace zybtsev
{
  constexpr int EXIT_OK = 0;
  constexpr int EXIT_INVALID_INPUT = 1;
  constexpr int EXIT_OVERFLOW = 2;
  constexpr int EXIT_OVEREXC = 3;

  bool isPythagorian(int a, int b, int c)
  {
    if (a <= 0 || b <= 0 || c <= 0)
    {
      return false;
    }

    const long long lhs = static_cast< long long >(a) * a + static_cast< long long >(b) * b;

    const long long rhs = static_cast< long long >(c) * c;

    return lhs == rhs;
  }
}

int main()
{
  try
  {
    size_t triples = 0;
    int range = 0;
    int b_num = 0;
    int num = 0;
    int bb_num = 0;

    bool overflow = false;

    while (std::cin >> num)
    {
      if (num == 0)
      {
        break;
      }

      if ((num > 0 && b_num < 0) || (num < 0 && b_num > 0))
      {
        if (range == std::numeric_limits< int >::max())
        {
          overflow = true;
        }
        else
        {
          range++;
        }
      }

      if (zybtsev::isPythagorian(bb_num, b_num, num))
      {
        if (triples == std::numeric_limits< size_t >::max())
        {
          overflow = true;
        }
        else
        {
          triples++;
        }
      }

      bb_num = b_num;
      b_num = num;
    }

    if (std::cin.fail() && !std::cin.eof())
    {
      throw std::invalid_argument("invalid input");
    }

    std::cout << range << " " << triples << std::endl;

    if (overflow)
    {
      return zybtsev::EXIT_OVERFLOW;
    }

    return zybtsev::EXIT_OK;
  }
  catch (const std::invalid_argument &)
  {
    return zybtsev::EXIT_INVALID_INPUT;
  }
  catch (...)
  {
    return zybtsev::EXIT_OVEREXC;
  }
}
