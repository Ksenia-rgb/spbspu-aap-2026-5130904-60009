#include <cstddef>
#include <iostream>
#include <new>

namespace aristov {
  std::size_t getLength(const char * str)
  {
    std::size_t length = 0;
    while (str[length] != '\0') {
      ++length;
    }
    return length;
  }

  char * replaceSym(char * dest, const char * src, char from, char to)
  {
    std::size_t i = 0;
    for (; src[i] != '\0'; ++i) {
      dest[i] = (src[i] == from) ? to : src[i];
    }
    dest[i] = '\0';
    return dest;
  }

  char * uniTwo(char * dest, const char * first, const char * second)
  {
    std::size_t i = 0;
    std::size_t j = 0;
    std::size_t k = 0;
    while (first[i] != '\0' && second[j] != '\0') {
      dest[k++] = first[i++];
      dest[k++] = second[j++];
    }
    while (first[i] != '\0') {
      dest[k++] = first[i++];
    }
    while (second[j] != '\0') {
      dest[k++] = second[j++];
    }
    dest[k] = '\0';
    return dest;
  }

  char * readLine(std::istream & in)
  {
    const std::size_t initial_capacity = 16;
    const std::size_t growth_factor = 2;
    std::size_t capacity = initial_capacity;
    std::size_t size = 0;
    char * buf = new (std::nothrow) char[capacity];
    if (!buf) {
      return nullptr;
    }
    char c = '\0';
    in >> std::noskipws;
    while (in >> c && c != '\n') {
      if (size + 1 >= capacity) {
        const std::size_t new_capacity = capacity * growth_factor;
        char * const bigger = new (std::nothrow) char[new_capacity];
        if (!bigger) {
          delete[] buf;
          in >> std::skipws;
          return nullptr;
        }
        for (std::size_t i = 0; i < size; ++i) {
          bigger[i] = buf[i];
        }
        delete[] buf;
        buf = bigger;
        capacity = new_capacity;
      }
      buf[size++] = c;
    }
    in >> std::skipws;
    buf[size] = '\0';
    return buf;
  }
}

int main()
{
  const char * const second_literal = "def ";
  const char from = 'c';
  const char to = 'b';
  const int error_code = 1;
  const char * const memory_error = "Error: not enough memory\n";
  const char * const input_error = "Error: empty input\n";

  char * const input = aristov::readLine(std::cin);
  if (!input) {
    std::cerr << memory_error;
    return error_code;
  }

  const std::size_t len1 = aristov::getLength(input);
  if (len1 == 0 && std::cin.fail()) {
    std::cerr << input_error;
    delete[] input;
    return error_code;
  }
  const std::size_t len2 = aristov::getLength(second_literal);

  char * const result10 = new (std::nothrow) char[len1 + 1];
  char * const result12 = new (std::nothrow) char[len1 + len2 + 1];
  if (!result10 || !result12) {
    std::cerr << memory_error;
    delete[] input;
    delete[] result10;
    delete[] result12;
    return error_code;
  }

  std::cout << aristov::replaceSym(result10, input, from, to) << "\n";
  std::cout << aristov::uniTwo(result12, input, second_literal) << "\n";

  delete[] input;
  delete[] result10;
  delete[] result12;
  return 0;
}
