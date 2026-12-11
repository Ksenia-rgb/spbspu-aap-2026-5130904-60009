#include <cstddef>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>

namespace sokolova {
  constexpr int success = 0;
  constexpr int argument_error = 1;
  constexpr int data_error = 2;
  constexpr int expected_argc = 4;
  constexpr int mode_arg = 1;
  constexpr int input_arg = 2;
  constexpr int output_arg = 3;
  constexpr char fixed_mode = '1';
  constexpr char dynamic_mode = '2';
  constexpr std::size_t fixed_capacity = 10000;
  constexpr std::size_t max_size = std::numeric_limits< std::size_t >::max();
  constexpr int max_element = std::numeric_limits< int >::max();
  constexpr std::size_t neighborhood_size = 3;
  constexpr std::size_t neighborhood_center = neighborhood_size / 2;
  constexpr std::size_t first_increment = 1;

  std::size_t countLocalMax(const int * m, std::size_t rows, std::size_t cols)
  {
    if (rows < neighborhood_size || cols < neighborhood_size) {
      return 0;
    }
    std::size_t count = 0;
    for (std::size_t i = neighborhood_center; i + neighborhood_center < rows; ++i) {
      for (std::size_t j = neighborhood_center; j + neighborhood_center < cols; ++j) {
        const int value = m[i * cols + j];
        bool is_max = true;
        for (std::size_t di = 0; di < neighborhood_size && is_max; ++di) {
          for (std::size_t dj = 0; dj < neighborhood_size; ++dj) {
            if (di == neighborhood_center && dj == neighborhood_center) {
              continue;
            }
            if (m[(i - neighborhood_center + di) * cols + j - neighborhood_center + dj] >= value) {
              is_max = false;
              break;
            }
          }
        }
        if (is_max) {
          ++count;
        }
      }
    }
    return count;
  }

  bool addIncrement(int & element, std::size_t step)
  {
    const long long remaining = static_cast< long long >(max_element) - element;
    if (step > static_cast< unsigned long long >(remaining)) {
      return false;
    }
    element = static_cast< int >(element + static_cast< long long >(step));
    return true;
  }

  bool spiralInc(int * m, std::size_t rows, std::size_t cols)
  {
    std::size_t top = 0;
    std::size_t bottom = rows;
    std::size_t left = 0;
    std::size_t right = cols;
    std::size_t step = first_increment;

    while (top < bottom && left < right) {
      --bottom;
      for (std::size_t j = left; j < right; ++j) {
        if (!addIncrement(m[bottom * cols + j], step++)) {
          return false;
        }
      }

      --right;
      for (std::size_t i = bottom; i > top; --i) {
        if (!addIncrement(m[(i - 1) * cols + right], step++)) {
          return false;
        }
      }

      if (top < bottom) {
        for (std::size_t j = right; j > left; --j) {
          if (!addIncrement(m[top * cols + (j - 1)], step++)) {
            return false;
          }
        }
        ++top;
      }

      if (left < right) {
        for (std::size_t i = top; i < bottom; ++i) {
          if (!addIncrement(m[i * cols + left], step++)) {
            return false;
          }
        }
        ++left;
      }
    }
    return true;
  }

  bool readElements(std::istream & in, int * data, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i) {
      if (!(in >> data[i])) {
        return false;
      }
    }

    in >> std::ws;
    return in.eof() && !in.bad();
  }

  bool process(std::istream & in, const char * output_path, int * data, std::size_t rows, std::size_t cols)
  {
    const std::size_t count = rows * cols;
    if (!readElements(in, data, count)) {
      std::cerr << "Error: invalid matrix data\n";
      return false;
    }

    const std::size_t local_max_count = countLocalMax(data, rows, cols);
    if (!spiralInc(data, rows, cols)) {
      std::cerr << "Error: matrix element overflow\n";
      return false;
    }

    std::ofstream out(output_path);
    if (!out) {
      std::cerr << "Error: cannot open output file\n";
      return false;
    }

    out << local_max_count << '\n';
    out << rows << ' ' << cols;
    for (std::size_t i = 0; i < count; ++i) {
      out << ' ' << data[i];
    }
    out << '\n';

    out.close();
    if (!out) {
      std::cerr << "Error: cannot write output file\n";
      return false;
    }
    return true;
  }

  bool runFixed(std::istream & in, const char * output_path, std::size_t rows, std::size_t cols)
  {
    if (rows * cols > fixed_capacity) {
      std::cerr << "Error: matrix is too large for fixed array\n";
      return false;
    }

    int data[fixed_capacity] = {};
    return process(in, output_path, data, rows, cols);
  }

  bool runDynamic(std::istream & in, const char * output_path, std::size_t rows, std::size_t cols)
  {
    const std::size_t count = rows * cols;
    if (count > max_size / sizeof(int)) {
      std::cerr << "Error: matrix is too large for dynamic array\n";
      return false;
    }
    if (count == 0) {
      return process(in, output_path, nullptr, rows, cols);
    }

    int * const data = static_cast< int * >(std::malloc(count * sizeof(int)));
    if (data == nullptr) {
      std::cerr << "Error: cannot allocate matrix\n";
      return false;
    }

    bool ok = false;
    try {
      ok = process(in, output_path, data, rows, cols);
    } catch (...) {
      std::free(data);
      throw;
    }
    std::free(data);
    return ok;
  }
}

int main(int argc, char ** argv)
{
  if (argc != sokolova::expected_argc) {
    std::cerr << "Error: expected 3 arguments: num input output\n";
    return sokolova::argument_error;
  }

  const char * const mode = argv[sokolova::mode_arg];
  if ((mode[0] != sokolova::fixed_mode && mode[0] != sokolova::dynamic_mode) || mode[1] != '\0') {
    std::cerr << "Error: first parameter must be 1 or 2\n";
    return sokolova::argument_error;
  }

  std::ifstream input(argv[sokolova::input_arg]);
  if (!input) {
    std::cerr << "Error: cannot open input file\n";
    return sokolova::data_error;
  }

  long long r = 0;
  long long c = 0;
  if (!(input >> r >> c) || r < 0 || c < 0 || static_cast< unsigned long long >(r) > sokolova::max_size
      || static_cast< unsigned long long >(c) > sokolova::max_size) {
    std::cerr << "Error: invalid matrix size\n";
    return sokolova::data_error;
  }

  const std::size_t rows = static_cast< std::size_t >(r);
  const std::size_t cols = static_cast< std::size_t >(c);
  if (cols != 0 && rows > sokolova::max_size / cols) {
    std::cerr << "Error: matrix is too large\n";
    return sokolova::data_error;
  }

  const char * const output_path = argv[sokolova::output_arg];
  const bool ok = (mode[0] == sokolova::fixed_mode) ? sokolova::runFixed(input, output_path, rows, cols)
                                                    : sokolova::runDynamic(input, output_path, rows, cols);
  return ok ? sokolova::success : sokolova::data_error;
}
