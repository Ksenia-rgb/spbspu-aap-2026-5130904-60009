#include <iostream>
#include <limits>

namespace zakharov
{
  constexpr int SUCCESS = 0;
  constexpr int INPUT_ERROR = 1;
  constexpr int EMPTY_SEQUENCE = 2;

  struct SeqStats
  {
    size_t count = 0;
    size_t max_inc_len = 0;
    size_t loc_max = 0;
  };

  bool readAndProcess(std::istream & in, SeqStats & s)
  {
    int prev_prev = 0, prev = 0, cur = 0;
    size_t cur_inc = 0;
    while (true)
    {
      if (!(in >> cur))
      {
        return false;
      }
      if (cur == 0)
      {
        return true;
      }
      if (s.count == std::numeric_limits< size_t >::max())
      {
        return false;
      }
      ++s.count;

      if (s.count > 1 && cur >= prev)
      {
        ++cur_inc;
      }
      else
      {
        cur_inc = 1;
      }
      if (cur_inc > s.max_inc_len)
      {
        s.max_inc_len = cur_inc;
      }
      if (s.count > 2 && prev > prev_prev && prev > cur)
      {
        ++s.loc_max;
      }

      prev_prev = prev;
      prev = cur;
    }
  }
}

int main()
{
  zakharov::SeqStats s;
  if (!zakharov::readAndProcess(std::cin, s))
  {
    std::cerr << "Error: input is not a sequence of integers\n";
    return zakharov::INPUT_ERROR;
  }

  int code = zakharov::SUCCESS;

  std::cout << s.max_inc_len << '\n';

  if (s.count == 0)
  {
    std::cerr << "Error: LOC-MAX cannot be calculated for an empty sequence\n";
    code = zakharov::EMPTY_SEQUENCE;
  }
  else
  {
    std::cout << s.loc_max << '\n';
  }

  return code;
}
