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
}

int main(int argc, char ** argv)
{
  if (argc != 4)
  {
    std::cerr << "Wrong number of arguments\n";
    return 1;
  }

  const char * const num = argv[1];
  if ((num[0] != '1' && num[0] != '2') || num[1] != '\0')
  {
    std::cerr << "First parameter must be 1 or 2\n";
    return 1;
  }

  std::ifstream input(argv[2]);
  long long rows = 0;
  long long cols = 0;
  if (!(input >> rows >> cols) || rows < 0 || cols < 0)
  {
    std::cerr << "Cannot read matrix size\n";
    return 2;
  }

  const long long limit = 100000000;
  if (rows > limit || cols > limit || (cols != 0 && rows > limit / cols))
  {
    std::cerr << "Matrix is too big\n";
    return 2;
  }
  const size_t size = static_cast< size_t >(rows * cols);

  int fixed_source[pozdnov::MAX_SIZE];
  int fixed_result[pozdnov::MAX_SIZE];
  int * source = fixed_source;
  int * result = fixed_result;
  int * dynamic = nullptr;

  if (num[0] == '1')
  {
    if (size > pozdnov::MAX_SIZE)
    {
      std::cerr << "Matrix is too big\n";
      return 2;
    }
  }
  else
  {
    try
    {
      dynamic = new int[2 * size];
    }
    catch (...)
    {
      std::cerr << "Not enough memory\n";
      return 2;
    }
    source = dynamic;
    result = dynamic + size;
  }

  if (!pozdnov::readElements(input, source, size))
  {
    std::cerr << "Cannot read matrix elements\n";
    delete[] dynamic;
    return 2;
  }

  std::ofstream output(argv[3]);
  if (!output)
  {
    std::cerr << "Cannot open output file\n";
    delete[] dynamic;
    return 2;
  }

  pozdnov::copy(source, result, size);
  pozdnov::leftBottomClockwise(result, rows, cols);
  pozdnov::writeMatrix(output, result, rows, cols);

  pozdnov::copy(source, result, size);
  pozdnov::leftTopCounter(result, rows, cols);
  pozdnov::writeMatrix(output, result, rows, cols);

  delete[] dynamic;
}
