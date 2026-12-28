#include <cstddef>
#include <iostream>
#include <limits>

namespace aristov
{
  constexpr int INVALID_INPUT = 1;
  constexpr int CALCULATION_ERROR = 2;

  int run()
  {
    int x = 0;

    bool invalid_input = false;
    bool counter_overflow = false;

    if (!(std::cin >> x))
    {
      invalid_input = true;
    }

    int max = 0;
    int second = 0;
    int prev = 0;
    std::size_t sign_changes = 0;

    bool has_value = false;
    bool has_second = false;

    while (x != 0 && !invalid_input)
    {
      if (!has_value)
      {
        max = x;
        prev = x;
        has_value = true;
      }
      else
      {
        if ((prev > 0 && x < 0) || (prev < 0 && x > 0))
        {
          if (sign_changes == std::numeric_limits< std::size_t >::max())
          {
            counter_overflow = true;
          }
          else if (!counter_overflow)
          {
            ++sign_changes;
          }
        }

        if (x > max)
        {
          second = max;
          max = x;
          has_second = true;
        }
        else if (!has_second || x > second)
        {
          second = x;
          has_second = true;
        }

        prev = x;
      }

      if (!(std::cin >> x))
      {
        invalid_input = true;
      }
    }

    if (invalid_input)
    {
      std::cerr << "Invalid input\n";
      return INVALID_INPUT;
    }

    if (has_second)
    {
      std::cout << second << '\n';
    }

    if (!counter_overflow)
    {
      std::cout << sign_changes << '\n';
    }

    if (!has_second)
    {
      std::cerr << "Cannot calculate SUB-MAX\n";
    }

    if (counter_overflow)
    {
      std::cerr << "Counter overflow\n";
    }

    if (!has_second || counter_overflow)
    {
      return CALCULATION_ERROR;
    }

    return 0;
  }
}

int main()
{
  return aristov::run();
}
