#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <stdexcept>
#include <new>

namespace zybtsev {
  constexpr int exit_ok = 0;
  constexpr int exit_invalid_input = 1;
  constexpr int exit_overflow = 2;
  constexpr int exit_overexc = 3;

  constexpr int alphabetSize = 26;
  constexpr size_t initialCapacity = 16;
  constexpr size_t outputCapacity = alphabetSize + 1;

  size_t shrSym(const char* src, char* dst) noexcept
  {
    char present[alphabetSize] = {0};
    for (size_t i = 0; src[i] != '\0'; ++i) {
      const unsigned char c = static_cast< unsigned char >(src[i]);
      if (std::isalpha(c)) {
        const int index = std::tolower(c) - 'a';
        if (index >= 0 && index < alphabetSize) {
          present[index] = 1;
        }
      }
    }
    size_t n = 0;
    for (int k = 0; k < alphabetSize; ++k) {
      if (!present[k]) {
        dst[n++] = static_cast< char >('a' + k);
      }
    }
    dst[n] = '\0';
    return n;
  }

  int repDgt(const char* src) noexcept
  {
    int seen[10] = {0};
    for (size_t i = 0; src[i] != '\0'; ++i) {
      const unsigned char c = static_cast< unsigned char >(src[i]);
      if (std::isdigit(c)) {
        if (seen[c - '0']) {
          return 1;
        }
        seen[c - '0'] = 1;
      }
    }
    return 0;
  }
}

int main()
{
  char* in = nullptr;
  char* out = nullptr;

  try {
    size_t cap = zybtsev::initialCapacity, len = 0;
    in = static_cast< char* >(std::malloc(cap));
    if (!in) {
      throw std::bad_alloc();
    }

    int c = 0;
    while ((c = std::getchar()) != '\n' && c != EOF) {
      if (len + 1 >= cap) {
        char* const tmp = static_cast< char* >(std::realloc(in, cap * 2));
        if (!tmp) {
          throw std::bad_alloc();
        }
        in = tmp;
        cap *= 2;
      }
      in[len++] = static_cast< char >(c);
    }

    if (len == 0 && c == EOF) {
      throw std::runtime_error("empty input");
    }

    in[len] = '\0';

    out = static_cast< char* >(std::malloc(zybtsev::outputCapacity));
    if (!out) {
      throw std::bad_alloc();
    }

    zybtsev::shrSym(in, out);
    std::printf("%s\n", out);
    std::printf("%d\n", zybtsev::repDgt(in));
  } catch (const std::bad_alloc&) {
    std::fprintf(stderr, "Error: cannot allocate memory\n");
    std::free(out);
    std::free(in);
    return zybtsev::exit_overflow;
  } catch (const std::exception& e) {
    std::fprintf(stderr, "Error: %s\n", e.what());
    std::free(out);
    std::free(in);
    return zybtsev::exit_invalid_input;
  }

  std::free(out);
  std::free(in);
  return zybtsev::exit_ok;
}
