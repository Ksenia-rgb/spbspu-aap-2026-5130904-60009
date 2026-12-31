#include <cstddef>
#include <fstream>
#include <iostream>
#include <new>

namespace zakharov
{
  const size_t MAX_FIXED = 10000;
  constexpr int SUCCESS = 0;
  constexpr int ARGUMENT_ERROR = 1;
  constexpr int FILE_ERROR = 2;
  constexpr int EXPECTED_ARGC = 4;
  constexpr char FIXED_MODE = '1';
  constexpr char DYNAMIC_MODE = '2';
  constexpr size_t MIN_NEIGHBORHOOD_SIZE = 3;

  bool readSize(std::istream &in, size_t &rows, size_t &cols)
  {
    int r = 0, c = 0;
    if (!(in >> r >> c) || r < 0 || c < 0)
    {
      return false;
    }
    rows = static_cast< size_t >(r);
    cols = static_cast< size_t >(c);
    return true;
  }

  bool readElements(std::istream &in, int *data, size_t count)
  {
    for (size_t i = 0; i < count; ++i)
    {
      if (!(in >> data[i]))
      {
        return false;
      }
    }
    return true;
  }

  size_t countLocalMax(const int *a, size_t rows, size_t cols)
  {
    size_t count = 0;
    if (rows < MIN_NEIGHBORHOOD_SIZE || cols < MIN_NEIGHBORHOOD_SIZE)
    {
      return 0;
    }
    for (size_t i = 1; i + 1 < rows; ++i)
    {
      for (size_t j = 1; j + 1 < cols; ++j)
      {
        const int v = a[i * cols + j];
        bool is_max = true;
        for (size_t di = i - 1; di <= i + 1 && is_max; ++di)
        {
          for (size_t dj = j - 1; dj <= j + 1; ++dj)
          {
            if ((di != i || dj != j) && a[di * cols + dj] >= v)
            {
              is_max = false;
              break;
            }
          }
        }
        if (is_max)
        {
          ++count;
        }
      }
    }
    return count;
  }

  bool isLowerTriangular(const int *a, size_t rows, size_t cols)
  {
    const size_t n = (rows < cols) ? rows : cols;
    if (n == 0)
    {
      return false;
    }
    for (size_t i = 0; i < n; ++i)
    {
      for (size_t j = i + 1; j < n; ++j)
      {
        if (a[i * cols + j] != 0)
        {
          return false;
        }
      }
    }
    return true;
  }

  void process(const int *a, size_t rows, size_t cols, std::ostream &out)
  {
    out << countLocalMax(a, rows, cols) << '\n';
    out << std::boolalpha << isLowerTriangular(a, rows, cols) << '\n';
  }
}

int main(int argc, char **argv)
{
  if (argc != zakharov::EXPECTED_ARGC)
  {
    std::cerr << "Error: expected 3 arguments: num input output\n";
    return zakharov::ARGUMENT_ERROR;
  }
  if (argv[1][0] == '\0' || argv[1][1] != '\0'
      || (argv[1][0] != zakharov::FIXED_MODE && argv[1][0] != zakharov::DYNAMIC_MODE))
  {
    std::cerr << "Error: first parameter must be 1 or 2\n";
    return zakharov::ARGUMENT_ERROR;
  }
  const char mode = argv[1][0];

  std::ifstream in(argv[2]);
  if (!in)
  {
    std::cerr << "Error: cannot open input file\n";
    return zakharov::FILE_ERROR;
  }

  size_t rows = 0, cols = 0;
  if (!zakharov::readSize(in, rows, cols))
  {
    std::cerr << "Error: input is not a matrix\n";
    return zakharov::FILE_ERROR;
  }
  const size_t count = rows * cols;

  std::ofstream out(argv[3]);
  if (!out)
  {
    std::cerr << "Error: cannot open output file\n";
    return zakharov::FILE_ERROR;
  }

  int buffer[zakharov::MAX_FIXED] = {};
  int *dynamic_data = nullptr;
  int *data = buffer;
  if (mode == zakharov::FIXED_MODE)
  {
    if (count > zakharov::MAX_FIXED)
    {
      std::cerr << "Error: matrix is too big for a fixed-size array\n";
      return zakharov::FILE_ERROR;
    }
  }
  else
  {
    try
    {
      dynamic_data = new int[count];
      data = dynamic_data;
    }
    catch (const std::bad_alloc &)
    {
      std::cerr << "Error: not enough memory\n";
      return zakharov::FILE_ERROR;
    }
  }
  const bool valid = zakharov::readElements(in, data, count);
  if (valid)
  {
    zakharov::process(data, rows, cols, out);
  }
  delete[] dynamic_data;
  if (!valid)
  {
    std::cerr << "Error: input is not a matrix\n";
    return zakharov::FILE_ERROR;
  }
  return zakharov::SUCCESS;
}
