#include <iostream>
#include <new>
#include <cctype>
#include <cstddef>

namespace mishenko {
  constexpr int success = 0;
  constexpr int memoryError = 1;
  constexpr char nullChar = '\0';

  int readLine(std::istream& input, char*& buffer) noexcept {
    std::size_t capacity = 64;
    std::size_t length = 0;
    try {
      buffer = new char[capacity];
    } catch (...) {
      buffer = nullptr;
      return memoryError;
    }
    char c = nullChar;
    bool hasAnyInput = false;
    while (input.get(c)) {
      hasAnyInput = true;
      if (c == '\n') {
        break;
      }
      if (length + 1 >= capacity) {
        std::size_t newCapacity = capacity * 2;
        try {
          char* newBuffer = new char[newCapacity];
          for (std::size_t i = 0; i < length; ++i) {
            newBuffer[i] = buffer[i];
          }
          delete[] buffer;
          buffer = newBuffer;
          capacity = newCapacity;
        } catch (...) {
          delete[] buffer;
          buffer = nullptr;
          return memoryError;
        }
      }
      buffer[length++] = c;
    }
    if ((!input && !input.eof()) || !hasAnyInput) {
      delete[] buffer;
      buffer = nullptr;
      return memoryError;
    }
    buffer[length] = nullChar;
    return success;
  }

  // Вариант 5 [UNC-SYM]: символы двух строк, не являющиеся общими
  char* uncSym(const char* str1, const char* str2, char* result) noexcept {
    bool present1[256] = {false};
    bool present2[256] = {false};
    for (std::size_t i = 0; str1[i] != nullChar; ++i) {
      unsigned char uc = static_cast<unsigned char>(str1[i]);
      present1[uc] = true;
    }
    for (std::size_t i = 0; str2[i] != nullChar; ++i) {
      unsigned char uc = static_cast<unsigned char>(str2[i]);
      present2[uc] = true;
    }
    char* out = result;
    for (std::size_t i = 0; str2[i] != nullChar; ++i) {
      unsigned char uc = static_cast<unsigned char>(str2[i]);
      if (present2[uc] && !present1[uc]) {
        *out = str2[i];
        ++out;
      }
    }
    for (std::size_t i = 0; str1[i] != nullChar; ++i) {
      unsigned char uc = static_cast<unsigned char>(str1[i]);
      if (present1[uc] && !present2[uc]) {
        *out = str1[i];
        ++out;
      }
    }
    *out = nullChar;
    return result;
  }

  // Вариант 16 [DGT-SND]: добавить в первую строку все цифры из второй
  char* dgtSnd(const char* str1, const char* str2, char* result) noexcept {
    std::size_t i = 0;
    for (; str1[i] != nullChar; ++i) {
      result[i] = str1[i];
    }
    for (std::size_t j = 0; str2[j] != nullChar; ++j) {
      unsigned char uc = static_cast<unsigned char>(str2[j]);
      if (std::isdigit(uc)) {
        result[i++] = str2[j];
      }
    }
    result[i] = nullChar;
    return result;
  }

  int lab() {
    char* input = nullptr;
    const int status = readLine(std::cin, input);
    if (status != success || input == nullptr) {
      std::cerr << "Error: cannot read or allocate input line\n";
      delete[] input;
      return 1;
    }

    constexpr char second5[] = "abc ef";
    constexpr char second16[] = "g1h2k";

    std::size_t len1 = 0;
    while (input[len1] != nullChar) {
      ++len1;
    }
    std::size_t len2_5 = 0;
    while (second5[len2_5] != nullChar) {
      ++len2_5;
    }
    std::size_t len2_16 = 0;
    while (second16[len2_16] != nullChar) {
      ++len2_16;
    }

    char* result5 = nullptr;
    char* result16 = nullptr;
    try {
      result5 = new char[len1 + len2_5 + 1];
      result16 = new char[len1 + len2_16 + 1];
    } catch (...) {
      std::cerr << "Error: cannot allocate output buffer\n";
      delete[] input;
      delete[] result5;
      delete[] result16;
      return 1;
    }

    uncSym(input, second5, result5);
    dgtSnd(input, second16, result16);

    std::cout << result5 << "\n" << result16 << "\n";

    delete[] input;
    delete[] result5;
    delete[] result16;

    if (!std::cout) {
      std::cerr << "Error: cannot write output\n";
      return 1;
    }
    return 0;
  }
}

int main() {
  return mishenko::lab();
}
