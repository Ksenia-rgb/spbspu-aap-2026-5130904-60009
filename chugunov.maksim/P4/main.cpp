#include <cctype>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <limits>

namespace chugunov {

int has_seq_sym(const char *s) noexcept {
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

int has_rep_dgt(const char *s) noexcept {
  if (s == nullptr) {
    return 0;
  }
  int seen[10]{};
  for (; *s != '\0'; ++s) {
    if (std::isdigit(static_cast<unsigned char>(*s))) {
      int d = *s - '0';
      if (seen[d] != 0) {
        return 1;
      }
      seen[d] = 1;
    }
  }
  return 0;
}

char *read_line(std::istream &in) {
  size_t cap = 16;
  size_t len = 0;
  char *buf = static_cast<char *>(std::malloc(cap));
  if (buf == nullptr) {
    return nullptr;
  }
  char c = 0;
  while (in.get(c) && c != '\n') {
    if (len + 1 >= cap) {
      if (cap > std::numeric_limits<size_t>::max() / 2) {
        std::free(buf);
        return nullptr;
      }
      size_t new_cap = cap * 2;
      char *bigger = static_cast<char *>(std::malloc(new_cap));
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

int main() {
  char *s = chugunov::read_line(std::cin);
  if (s == nullptr) {
    std::cerr << "memory alloc fail\n";
    return 1;
  }
  std::cout << chugunov::has_seq_sym(s) << "\n";
  std::cout << chugunov::has_rep_dgt(s) << "\n";
  std::free(s);
  return 0;
}
