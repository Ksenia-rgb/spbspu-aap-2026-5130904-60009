#include <cctype>
#include <cstddef>
#include <exception>
#include <iostream>
#include <limits>

namespace sokolova {
  char *cmnSym(char *dest, const char *s1, const char *s2) noexcept;
  char *latTwo(char *dest, const char *s1, const char *s2) noexcept;

  constexpr int success = 0;
  constexpr int failure = 1;
  constexpr std::size_t LAT_TWO_BUF = 27;
  constexpr std::size_t INITIAL_CAPACITY = 16;
  constexpr std::size_t DOUBLE_CAPACITY = 2;
  const char *const SECOND_CMN = "abc_ef";
  const char *const SECOND_LAT = "def_ghk";

  static std::size_t stringLength(const char *s) noexcept
  {
    std::size_t len = 0;

    while (s[len] != '\0') {
      ++len;
    }

    return len;
  }

  static bool containsChar(const char *s, char c) noexcept
  {
    for (const char *i = s; *i; ++i) {
      if (*i == c) {
        return true;
      }
    }

    return false;
  }

  static char *readLine(std::istream &in)
  {
    std::size_t cap = INITIAL_CAPACITY;
    std::size_t len = 0;
    char *buf = nullptr;

    try {
      buf = new char[cap];
    } catch (const std::exception &) {
      return nullptr;
    }

    char c = '\0';

    while (in.get(c) && c != '\n') {
      if (len + 1 == cap) {
        if (cap > std::numeric_limits< std::size_t >::max() / DOUBLE_CAPACITY) {
          delete[] buf;
          return nullptr;
        }

        const std::size_t ncap = cap * DOUBLE_CAPACITY;
        char *nb = nullptr;

        try {
          nb = new char[ncap];
        } catch (const std::exception &) {
          delete[] buf;
          return nullptr;
        }

        for (std::size_t i = 0; i < len; ++i) {
          nb[i] = buf[i];
        }

        delete[] buf;
        buf = nb;
        cap = ncap;
      }

      buf[len++] = c;
    }

    if (in.bad() || (in.fail() && !in.eof()) || (len == 0 && in.eof())) {
      delete[] buf;
      return nullptr;
    }

    buf[len] = '\0';
    return buf;
  }
}

int main()
{
  const char *const err = "error: not enough memory\n";

  char *const line = sokolova::readLine(std::cin);

  if (!line) {
    if (!std::cin) {
      std::cerr << "error: cannot read input\n";
    } else {
      std::cerr << err;
    }
    return sokolova::failure;
  }

  char *cmn = nullptr;
  char *lat = nullptr;

  try {
    cmn = new char[sokolova::stringLength(line) + 1];
    lat = new char[sokolova::LAT_TWO_BUF];
  } catch (const std::exception &) {
    delete[] cmn;
    delete[] lat;
    delete[] line;
    std::cerr << err;
    return sokolova::failure;
  }

  sokolova::cmnSym(cmn, line, sokolova::SECOND_CMN);
  sokolova::latTwo(lat, line, sokolova::SECOND_LAT);

  std::cout << cmn << '\n';
  std::cout << lat << '\n';
  std::cout.flush();

  delete[] cmn;
  delete[] lat;
  delete[] line;

  if (!std::cout) {
    std::cerr << "error: cannot write output\n";
    return sokolova::failure;
  }
  return sokolova::success;
}

char *sokolova::cmnSym(char *dest, const char *s1, const char *s2) noexcept
{
  char *out = dest;

  for (const char *i = s1; *i; ++i) {
    if (containsChar(s2, *i)) {
      *out++ = *i;
    }
  }

  *out = '\0';
  return dest;
}

namespace sokolova {
  constexpr std::size_t LAT_COUNT = 26;

  static void markLetters(unsigned char *seen, const char *s) noexcept
  {
    for (const char *i = s; *i; ++i) {
      const int c = static_cast< unsigned char >(*i);

      if (std::isalpha(c)) {
        const int low = std::tolower(c);

        if (low >= 'a' && low <= 'z') {
          seen[low - 'a'] = 1;
        }
      }
    }
  }
}

char *sokolova::latTwo(char *dest, const char *s1, const char *s2) noexcept
{
  unsigned char seen[LAT_COUNT] = {};

  markLetters(seen, s1);
  markLetters(seen, s2);

  char *out = dest;

  for (std::size_t i = 0; i < LAT_COUNT; ++i) {
    if (seen[i]) {
      *out++ = static_cast< char >('a' + i);
    }
  }

  *out = '\0';
  return dest;
}
