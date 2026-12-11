#include <iostream>
#include <stdexcept>
#include <cstddef>
#include <limits>

constexpr int EXIT_OK = 0;
constexpr int EXIT_INVALID_INPUT = 1;
constexpr int EXIT_OVERFLOW = 2;
constexpr int EXIT_OVEREXC = 3;

bool isPythagorian(int a, int b, int c)
{
  if (a <= 0 || b <= 0 || c <= 0)
  {
    return 0;
  }
  const int lhs = a * a + b * b;
  const int rhs = c * c;
  return lhs == rhs;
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
          throw std::overflow_error("range counter overflow");
        }
        range = range + 1;
      }
      if (isPythagorian(bb_num, b_num, num))
      {
        triples++;
      }
      bb_num = b_num;
      b_num = num;
    }
    if (std::cin.fail())
    {
      throw std::invalid_argument("invalid input");
    }
    std::cout << range << " " << triples << std::endl;
    return EXIT_OK;
  }
  catch (const std::invalid_argument &)
  {
    return EXIT_INVALID_INPUT;
  }
  catch (const std::overflow_error &)
  {
    return EXIT_OVERFLOW;
  }
  catch (...)
  {
    return EXIT_OVEREXC;
  }
}
