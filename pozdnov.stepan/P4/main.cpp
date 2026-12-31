#include <climits>
#include <cstddef>
#include <cstdlib>
#include <iostream>

namespace pozdnov
{
  const int ERROR_CODE = 1;
  const std::size_t INITIAL_CAPACITY = 16;
  const std::size_t CAPACITY_GROWTH = 2;

  char * readLine(std::istream & in, std::size_t & size)
  {
    std::size_t capacity = INITIAL_CAPACITY;
    char * data = static_cast< char * >(std::malloc(capacity));
    if (!data)
    {
      return nullptr;
    }

    const bool is_skip_ws = in.flags() & std::ios_base::skipws;
    in >> std::noskipws;

    size = 0;
    char symbol = '\0';
    while ((in >> symbol) && symbol != '\n')
    {
      if (size + 1 == capacity)
      {
        capacity *= CAPACITY_GROWTH;
        char * const bigger = static_cast< char * >(std::realloc(data, capacity));
        if (!bigger)
        {
          std::free(data);
          data = nullptr;
          break;
        }
        data = bigger;
      }
      data[size++] = symbol;
    }

    if (is_skip_ws)
    {
      in >> std::skipws;
    }
    if (data)
    {
      data[size] = '\0';
    }
    return data;
  }

  int hasSequentialSymbols(const char * str) noexcept
  {
    for (std::size_t i = 0; str[i] != '\0' && str[i + 1] != '\0'; ++i)
    {
      if (str[i] == str[i + 1])
      {
        return 1;
      }
    }
    return 0;
  }

  int hasRepeatedSymbols(const char * str) noexcept
  {
    bool seen[UCHAR_MAX + 1] = {};
    for (std::size_t i = 0; str[i] != '\0'; ++i)
    {
      const unsigned char code = static_cast< unsigned char >(str[i]);
      if (seen[code])
      {
        return 1;
      }
      seen[code] = true;
    }
    return 0;
  }
}

int main()
{
  std::size_t size = 0;
  char * const line = pozdnov::readLine(std::cin, size);
  if (!line)
  {
    std::cerr << "Not enough memory\n";
    return pozdnov::ERROR_CODE;
  }
  if (!std::cin && size == 0)
  {
    std::cerr << "Cannot read a line\n";
    std::free(line);
    return pozdnov::ERROR_CODE;
  }

  std::cout << pozdnov::hasSequentialSymbols(line) << '\n';
  std::cout << pozdnov::hasRepeatedSymbols(line) << '\n';

  std::free(line);
}
