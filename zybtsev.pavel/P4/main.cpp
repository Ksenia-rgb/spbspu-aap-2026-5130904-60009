#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <stdexcept>

size_t shr_sym(const char* src, char* dst) noexcept
{
  char present[26] = {0};
  for (size_t i = 0; src[i] != '\0'; ++i) {
    unsigned char c = static_cast< unsigned char >(src[i]);
    if (std::isalpha(c)) {
      const int index = std::tolower(c) - 'a';
      if (index >= 0 && index < 26) {
        present[index] = 1;
      }
    }
  }
  size_t n = 0;
  for (int k = 0; k < 26; ++k) {
    if (!present[k]) {
      dst[n++] = static_cast< char >('a' + k);
    }
  }
  dst[n] = '\0';
  return n;
}

int rep_dgt(const char* src) noexcept
{
  int seen[10] = {0};
  for (size_t i = 0; src[i] != '\0'; ++i) {
    unsigned char c = static_cast< unsigned char >(src[i]);
    if (std::isdigit(c)) {
      if (seen[c - '0']) {
        return 1;
      }
      seen[c - '0'] = 1;
    }
  }
  return 0;
}

int main()
{
  char* in = nullptr;
  char* out = nullptr;

  try {
    size_t cap = 16, len = 0;
    in = static_cast< char* >(std::malloc(cap));
    if (!in) {
      throw std::runtime_error("cannot allocate memory");
    }

    int c;
    while ((c = std::getchar()) != '\n' && c != EOF) {
      if (len + 1 >= cap) {
        char* tmp = static_cast< char* >(std::realloc(in, cap * 2));
        if (!tmp) {
          throw std::runtime_error("cannot allocate memory");
        }
        in = tmp;
        cap *= 2;
      }
      in[len++] = static_cast< char >(c);
    }
    in[len] = '\0';

    out = static_cast< char* >(std::malloc(27));
    if (!out) {
      throw std::runtime_error("cannot allocate memory");
    }

    shr_sym(in, out);
  } catch (const std::exception& e) {
    std::fprintf(stderr, "Error: %s\n", e.what());
    std::free(out);
    std::free(in);
    return 1;
  }

  std::free(out);
  std::free(in);
  return 0;
}
