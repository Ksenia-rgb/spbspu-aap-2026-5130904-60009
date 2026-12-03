#include <iostream>
#include <limits>
#include <stdexcept>

namespace savkin {

  constexpr int success_code = 0;
  constexpr int invalid_arg_code = 1;
  constexpr int internal_error_code = 2;
  constexpr int evil_magic_crutch_number = 256;
  constexpr int crutch_number_unicode = 512;
  size_t strlength(const char *str)
  {
    size_t count = 0;
    while (str[count] != '\0') {
      count += 1;
    }
    return count;
  }
  void cmnsym(const char *str1, const char *str2)
  {
    const size_t len1 = strlength(str1);
    const size_t len2 = strlength(str2);
    bool *const exists_in_str1 = new bool[crutch_number_unicode];
    for (size_t i = 0; i < crutch_number_unicode; i++) {
      exists_in_str1[i] = false;
    }
    for (size_t i = 0; i < len1; i++) {
      exists_in_str1[static_cast< unsigned char >(str1[i])] = true;
    }
    size_t minimum = len2;
    if (len2 > len1) {
      minimum = len1;
    }
    char *const str3 = new char[minimum + 1];
    if (str3 == nullptr) {
      delete[] str3;
      throw std::bad_alloc();
    }
    size_t counter = 0;

    bool *const exists_in_str2 = new bool[crutch_number_unicode];
    for (size_t i = 0; i < crutch_number_unicode; i++) {
      exists_in_str2[i] = false;
    }
    for (size_t i = 0; i < len2; i++) {
      const unsigned char ch = static_cast< unsigned char >(str2[i]);
      if (exists_in_str1[ch] && !exists_in_str2[ch]) {
        str3[counter] = str2[i];
        exists_in_str2[ch] = true;
        counter += 1;
      }
    }

    str3[minimum] = '\0';
    std::cout << str3 << "\n";
    delete[] str3;
    delete[] exists_in_str2;
    delete[] exists_in_str1;
  }

  void unitwo(const char *str1, const char *str2)
  {
    const size_t len1 = strlength(str1);
    const size_t len2 = strlength(str2);
    char *const str3 = new char[len1 + len2 + 1];
    if (str3 == nullptr) {
      delete[] str3;
      throw std::bad_alloc();
    }
    str3[len1 + len2] = '\0';

    size_t maximum = len1;
    if (len2 > len1) {
      maximum = len2;
    }
    size_t counter = 0;
    for (size_t i = 0; i < maximum; i++) {
      if (i < len1) {
        str3[counter] = str1[i];
        counter += 1;
      }
      if (i < len2) {
        str3[counter] = str2[i];
        counter += 1;
      }
    }
    std::cout << str3 << "\n";
    delete[] str3;
  }
  void readLine(std::istream &input, char *&line)
  {
    size_t capacity = evil_magic_crutch_number;
    size_t length = 0;
    line = new char[capacity];
    if (line == nullptr) {
      delete[] line;
      throw std::bad_alloc();
    }

    char symbol = '\0';
    while (input.get(symbol)) {
      if (symbol == '\n') {
        break;
      }
      if (symbol == '\0') {
        throw std::invalid_argument("Bad input!");
      }
      if (length == capacity - 1) {
        if (capacity > std::numeric_limits< std::size_t >::max() / 2) {
          throw std::bad_alloc();
        }
        const size_t new_capacity = capacity * 2;
        char *const expanded = new char[new_capacity];
        if (expanded == nullptr) {
          throw std::bad_alloc();
        }
        for (std::size_t i = 0; i < length; i++) {
          expanded[i] = line[i];
        }
        delete[] line;
        line = expanded;
        capacity = new_capacity;
      }
      line[length] = symbol;
      length++;
    }

    if (input.bad() || (!input && !input.eof()) || (input.eof() && (length == 0))) {
      delete[] line;
      throw std::invalid_argument("Bad input!");
    }
    line[length] = '\0';
  }
  int labRun()
  {
    try {
      char *str1 = nullptr;
      savkin::readLine(std::cin, str1);
      const char *const str2 = "abc 123 hello";
      savkin::cmnsym(str1, str2);
      savkin::unitwo(str1, str2);
      delete[] str1;
    } catch (const std::invalid_argument &e) {
      std::cerr << e.what();
      return invalid_arg_code;
    } catch (const std::bad_alloc &e) {
      std::cerr << e.what();
      return internal_error_code;
    } catch (...) {
      return internal_error_code;
    }
    return success_code;
  }
}
int main()
{
  return savkin::labRun();
}
