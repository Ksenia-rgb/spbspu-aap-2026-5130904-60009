#include <cctype>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <limits>

namespace chugunov {

  const size_t INITIAL_CAP = 16;
  const int ERROR_CODE = 1;
  const int SUCCESS_CODE = 0;
  const char *const EMPTY_INPUT_MSG = "empty input\n";
  const char *const ALLOC_FAIL_MSG = "memory alloc fail\n";

  int hasSeqSym(const char *const s) noexcept
  {
    if (s == nullptr) {
      return 0;
    }
    for (size_t i = 0; s[i] != '\0' && s[i + 1] != '\0'; ++i) {
      if (s[i] == s[i + 1]) {
        return 1;
      }
    }
    return 0;
  }

  int hasRepDgt(const char *s) noexcept
  {
    if (s == nullptr) {
      return 0;
    }
    int seen[10]{};
    for (; *s != '\0'; ++s) {
      if (std::isdigit(static_cast< unsigned char >(*s))) {
        const int d = *s - '0';
        if (seen[d] != 0) {
          return 1;
        }
        seen[d] = 1;
      }
    }
    return 0;
  }

  char *readLine(std::istream &in)
  {
    size_t cap = INITIAL_CAP;
    size_t len = 0;
    char *buf = static_cast< char * >(std::malloc(cap));
    if (buf == nullptr) {
      return nullptr;
    }
    char c = 0;
    while (in.get(c) && c != '\n') {
      if (len + 1 >= cap) {
        if (cap > std::numeric_limits< std::size_t >::max() / 2) {
          std::free(buf);
          return nullptr;
        }
        const size_t new_cap = cap * 2;
        char *const bigger = static_cast< char * >(std::malloc(new_cap));
        if (bigger == nullptr) {
          std::free(buf);
          return nullptr;
        }
        for (size_t i = 0; i < len; ++i) {
          bigger[i] = buf[i];
        }
        std::free(buf);
        buf = bigger;
        cap = new_cap;
      }
      buf[len++] = c;
    }
    buf[len] = '\0';
    return buf;
  }

}

int main()
{
  if (std::cin.peek() == std::istream::traits_type::eof()) {
    std::cerr << chugunov::EMPTY_INPUT_MSG;
    return chugunov::ERROR_CODE;
  }
  char *const s = chugunov::readLine(std::cin);
  if (s == nullptr) {
    std::cerr << chugunov::ALLOC_FAIL_MSG;
    return chugunov::ERROR_CODE;
  }
  std::cout << chugunov::hasSeqSym(s) << "\n";
  std::cout << chugunov::hasRepDgt(s) << "\n";
  std::free(s);
  return chugunov::SUCCESS_CODE;
}
