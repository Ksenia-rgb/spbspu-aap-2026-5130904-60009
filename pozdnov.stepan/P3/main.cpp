#include <cstddef>
#include <fstream>
#include <iostream>

namespace pozdnov
{
  const size_t MAX_SIZE = 10000;

  void leftBottomClockwise(int * a, size_t rows, size_t cols)
  {
    int top = 0;
    int bottom = static_cast< int >(rows) - 1;
    int left = 0;
    int right = static_cast< int >(cols) - 1;
    const int width = static_cast< int >(cols);
    const int total = static_cast< int >(rows * cols);
    int step = 1;
    while (step <= total)
    {
      for (int i = bottom; i >= top && step <= total; --i)
      {
        a[i * width + left] -= step++;
      }
      ++left;
      for (int j = left; j <= right && step <= total; ++j)
      {
        a[top * width + j] -= step++;
      }
      ++top;
      for (int i = top; i <= bottom && step <= total; ++i)
      {
        a[i * width + right] -= step++;
      }
      --right;
      for (int j = right; j >= left && step <= total; --j)
      {
        a[bottom * width + j] -= step++;
      }
      --bottom;
    }
  }

  void leftTopCounter(int * a, size_t rows, size_t cols)
  {
    int top = 0;
    int bottom = static_cast< int >(rows) - 1;
    int left = 0;
    int right = static_cast< int >(cols) - 1;
    const int width = static_cast< int >(cols);
    const int total = static_cast< int >(rows * cols);
    int step = 1;
    while (step <= total)
    {
      for (int i = top; i <= bottom && step <= total; ++i)
      {
        a[i * width + left] += step++;
      }
      ++left;
      for (int j = left; j <= right && step <= total; ++j)
      {
        a[bottom * width + j] += step++;
      }
      --bottom;
      for (int i = bottom; i >= top && step <= total; --i)
      {
        a[i * width + right] += step++;
      }
      --right;
      for (int j = right; j >= left && step <= total; --j)
      {
        a[top * width + j] += step++;
      }
      ++top;
    }
  }

  bool readElements(std::istream & in, int * a, size_t size)
  {
    for (size_t i = 0; i < size; ++i)
    {
      if (!(in >> a[i]))
      {
        return false;
      }
    }
    char extra = 0;
    return !(in >> extra);
  }

  void writeMatrix(std::ostream & out, const int * a, size_t rows, size_t cols)
  {
    out << rows << ' ' << cols;
    for (size_t i = 0; i < rows * cols; ++i)
    {
      out << ' ' << a[i];
    }
    out << '\n';
  }

  void copy(const int * from, int * to, size_t size)
  {
    for (size_t i = 0; i < size; ++i)
    {
      to[i] = from[i];
    }
  }

  const int SUCCESS_CODE = 0;
  const int ARGUMENTS_ERROR_CODE = 1;
  const int DATA_ERROR_CODE = 2;
  const int ARGUMENTS_COUNT = 4;
  const char FIXED_MODE = '1';
  const char DYNAMIC_MODE = '2';
  const long long MAX_ELEMENTS = 100000000;

  int process(std::istream & input, const char * output_name, int * source, int * result, size_t rows, size_t cols)
  {
    const size_t size = rows * cols;
    if (!readElements(input, source, size))
    {
      std::cerr << "Cannot read matrix elements\n";
      return DATA_ERROR_CODE;
    }

    std::ofstream output(output_name);
    if (!output)
    {
      std::cerr << "Cannot open output file\n";
      return DATA_ERROR_CODE;
    }

    copy(source, result, size);
    leftBottomClockwise(result, rows, cols);
    writeMatrix(output, result, rows, cols);

    copy(source, result, size);
    leftTopCounter(result, rows, cols);
    writeMatrix(output, result, rows, cols);

    return SUCCESS_CODE;
  }
}

int main(int argc, char ** argv)
{
  if (argc != pozdnov::ARGUMENTS_COUNT)
  {
    std::cerr << "Wrong number of arguments\n";
    return pozdnov::ARGUMENTS_ERROR_CODE;
  }

  const char * const num = argv[1];
  const bool is_known_mode = num[0] == pozdnov::FIXED_MODE || num[0] == pozdnov::DYNAMIC_MODE;
  if (!is_known_mode || num[1] != '\0')
  {
    std::cerr << "First parameter must be 1 or 2\n";
    return pozdnov::ARGUMENTS_ERROR_CODE;
  }

  std::ifstream input(argv[2]);
  long long rows = 0;
  long long cols = 0;
  if (!(input >> rows >> cols) || rows < 0 || cols < 0)
  {
    std::cerr << "Cannot read matrix size\n";
    return pozdnov::DATA_ERROR_CODE;
  }

  const long long limit = pozdnov::MAX_ELEMENTS;
  if (rows > limit || cols > limit || (cols != 0 && rows > limit / cols))
  {
    std::cerr << "Matrix is too big\n";
    return pozdnov::DATA_ERROR_CODE;
  }
  const size_t size = static_cast< size_t >(rows * cols);

  if (num[0] == pozdnov::FIXED_MODE)
  {
    if (size > pozdnov::MAX_SIZE)
    {
      std::cerr << "Matrix is too big\n";
      return pozdnov::DATA_ERROR_CODE;
    }
    int source[pozdnov::MAX_SIZE];
    int result[pozdnov::MAX_SIZE];
    return pozdnov::process(input, argv[3], source, result, rows, cols);
  }

  int * dynamic = nullptr;
  try
  {
    dynamic = new int[2 * size];
  }
  catch (...)
  {
    std::cerr << "Not enough memory\n";
    return pozdnov::DATA_ERROR_CODE;
  }
  const int code = pozdnov::process(input, argv[3], dynamic, dynamic + size, rows, cols);
  delete[] dynamic;
  return code;
}
