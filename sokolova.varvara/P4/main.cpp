#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <new>

char *cmn_sym(char *dest, const char *s1, const char *s2) noexcept;

constexpr std::size_t LAT_TWO_BUF = 27;

char *lat_two(char *dest, const char *s1, const char *s2) noexcept;

namespace {
  const char *const SECOND_CMN = "abc_ef";
  const char *const SECOND_LAT = "def_ghk";

  char *read_line(std::istream &in)
  {
    std::size_t cap = 16, len = 0;
    char *buf = nullptr;

    try {
      buf = new char[cap];
    } catch (const std::bad_alloc &) {
      return nullptr;
    }

    char c = '\0';

    while (in.get(c) && c != '\n') {
      if (len + 1 == cap) {
        if (cap > SIZE_MAX / 2) {
          delete[] buf;
          return nullptr;
        }

        std::size_t ncap = cap * 2;
        char *nb = nullptr;

        try {
          nb = new char[ncap];
        } catch (const std::bad_alloc &) {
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

    buf[len] = '\0';
    return buf;
  }
}

int main()
{
  const char *const err = "error: not enough memory\n";

  char *line = read_line(std::cin);

  if (!line) {
    std::cerr << err;
    return 1;
  }

  char *cmn = nullptr;
  char *lat = nullptr;

  try {
    cmn = new char[std::strlen(line) + 1];
    lat = new char[LAT_TWO_BUF];
  } catch (const std::bad_alloc &) {
    delete[] cmn;
    delete[] lat;
    delete[] line;
    std::cerr << err;
    return 1;
  }

  cmn_sym(cmn, line, SECOND_CMN);
  lat_two(lat, line, SECOND_LAT);

  std::cout << cmn << "\n";
  std::cout << lat << "\n";

  delete[] cmn;
  delete[] lat;
  delete[] line;

  return 0;
}

char *cmn_sym(char *dest, const char *s1, const char *s2) noexcept
{
  char *out = dest;

  for (const char *i = s1; *i; ++i) {
    if (std::strchr(s2, *i)) {
      *out++ = *i;
    }
  }

  *out = '\0';
  return dest;
}

namespace {
  constexpr std::size_t LAT_COUNT = 26;

  void mark_letters(unsigned char *seen, const char *s) noexcept
  {
    for (const char *i = s; *i; ++i) {
      int c = static_cast< unsigned char >(*i);

      if (std::isalpha(c)) {
        int low = std::tolower(c);

        if (low >= 'a' && low <= 'z') {
          seen[low - 'a'] = 1;
        }
      }
    }
  }
}

char *lat_two(char *dest, const char *s1, const char *s2) noexcept
{
  unsigned char seen[LAT_COUNT] = {};

  mark_letters(seen, s1);
  mark_letters(seen, s2);

  char *out = dest;

  for (std::size_t i = 0; i < LAT_COUNT; ++i) {
    if (seen[i]) {
      *out++ = static_cast< char >('a' + i);
    }
  }

  *out = '\0';
  return dest;
}
