#include <cstddef>
#include <fstream>
#include <iostream>
#include <new>

namespace chugunov {
  const size_t FIXED_CAP = 10000;
  const int ARGS_COUNT = 4;
  const char MODE_FIXED = '1';
  const char MODE_DYNAMIC = '2';
  const int ERROR_CODE = 1;
  const int SUCCESSFULL_CODE = 0;

  size_t countNoEqual(const int *data, size_t rows, size_t cols)
  {
    size_t result = 0;
    for (size_t j = 0; j < cols; ++j) {
      bool has_equal = false;
      for (size_t i = 1; i < rows; ++i) {
        if (data[i * cols + j] == data[(i - 1) * cols + j]) {
          has_equal = true;
          break;
        }
      }
      if (!has_equal) {
        ++result;
      }
    }
    return result;
  }

  bool lowTriang(const int *data, size_t rows, size_t cols)
  {
    if (rows != cols || rows == 0) {
      return false;
    }
    for (size_t i = 0; i < rows; ++i) {
      for (size_t j = i + 1; j < cols; ++j) {
        if (data[i * cols + j] != 0) {
          return false;
        }
      }
    }
    return true;
  }

  bool readMatrix(std::istream &input, int *data, size_t count)
  {
    for (size_t i = 0; i < count; ++i) {
      if (!(input >> data[i])) {
        return false;
      }
    }
    return true;
  }

  bool writeRes(std::ostream &output, const int *data, size_t rows, size_t cols)
  {
    size_t const count9 = countNoEqual(data, rows, cols);
    bool const answer19 = lowTriang(data, rows, cols);
    output << count9 << ' ' << (answer19 ? "true" : "false") << '\n';
    return output.good();
  }

  bool processFixed(std::istream &input, std::ostream &output, size_t rows, size_t cols, size_t count)
  {
    if (count > FIXED_CAP) {
      return false;
    }
    int fixed[FIXED_CAP];
    if (!readMatrix(input, fixed, count)) {
      return false;
    }
    return writeRes(output, fixed, rows, cols);
  }

  bool processDynamic(std::istream &input, std::ostream &output, size_t rows, size_t cols, size_t count)
  {
    int *const data = new (std::nothrow) int[count];
    if (data == nullptr) {
      return false;
    }
    bool const ok = readMatrix(input, data, count) && writeRes(output, data, rows, cols);
    delete[] data;
    return ok;
  }

  bool run(std::istream &input, std::ostream &output, bool dynamic)
  {
    size_t rows = 0;
    size_t cols = 0;
    if (!(input >> rows >> cols)) {
      return false;
    }

    const size_t maxCount = static_cast< size_t >(-1) / sizeof(int);
    if (rows != 0 && cols > maxCount / rows) {
      return false;
    }
    const size_t count = rows * cols;

    if (dynamic) {
      return processDynamic(input, output, rows, cols, count);
    }
    return processFixed(input, output, rows, cols, count);
  }
}

int main(int argc, char *const *argv)
{
  if (argc != chugunov::ARGS_COUNT) {
    std::cerr << "Usage: " << argv[0] << " <1|2> <input> <output>\n";
    return chugunov::ERROR_CODE;
  }

  const char *const mode = argv[1];
  if ((mode[0] != chugunov::MODE_FIXED && mode[0] != chugunov::MODE_DYNAMIC) || mode[1] != '\0') {
    std::cerr << "mode only 1/2\n";
    return chugunov::ERROR_CODE;
  }
  bool const dynamic = (mode[0] == chugunov::MODE_DYNAMIC);

  std::ifstream input{argv[2]};
  if (!input) {
    std::cerr << "cant open input file\n";
    return chugunov::ERROR_CODE;
  }
  std::ofstream output{argv[3]};
  if (!output) {
    std::cerr << "cant open output file\n";
    return chugunov::ERROR_CODE;
  }

  if (!chugunov::run(input, output, dynamic)) {
    std::cerr << "invalid in/output\n";
    return chugunov::ERROR_CODE;
  }
  return chugunov::SUCCESSFULL_CODE;
}

