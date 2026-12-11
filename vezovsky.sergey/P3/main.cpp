#include <cstddef>
#include <fstream>
#include <iostream>
#include <limits>
#include <new>

namespace vezovsky
{
  constexpr std::size_t limit = 10000;
  constexpr int success = 0;
  constexpr int startup_error = 1;
  constexpr int data_error = 2;
  constexpr int expected_argc = 4;
  constexpr int mode_argument = 1;
  constexpr int input_argument = 2;
  constexpr int output_argument = 3;
  constexpr char fixed_mode = '1';
  constexpr char dynamic_mode = '2';
  constexpr int max_element = std::numeric_limits< int >::max();
  constexpr std::size_t first_increment = 1;

  bool readdimensions(std::istream& in, std::size_t& rows, std::size_t& cols)
  {
    long long int r = 0;
    long long int c = 0;
    if (!(in >> r >> c) || r < 0 || c < 0)
    {
      return false;
    }
    rows = static_cast< std::size_t >(r);
    cols = static_cast< std::size_t >(c);
    return cols == 0 || rows <= std::numeric_limits< std::size_t >::max() / cols;
  }

  std::size_t findcolumnwithlongestrun(const int* m, std::size_t h, std::size_t w)
  {
    if (h == 0 || w == 0)
    {
      return 0;
    }
    std::size_t best = 1;
    std::size_t col = 1;
    for (std::size_t j = 0; j < w; j++)
    {
      std::size_t run = 1;
      for (std::size_t i = 1; i < h; i++)
      {
        run = (m[i * w + j] == m[(i - 1) * w + j]) ? run + 1 : 1;
        if (run > best)
        {
          best = run;
          col = j + 1;
        }
      }
    }
    return col;
  }

  bool addincrement(int& value, std::size_t step)
  {
    const long long remaining = static_cast< long long >(max_element) - value;
    if (step > static_cast< unsigned long long >(remaining))
    {
      return false;
    }
    value = static_cast< int >(value + static_cast< long long >(step));
    return true;
  }

  bool addspiral(int* m, std::size_t rows, std::size_t cols)
  {
    std::size_t top = 0, left = 0, bottom = rows, right = cols;
    std::size_t step = first_increment;
    while (top < bottom && left < right)
    {
      for (std::size_t j = left; j < right; j++)
      {
        if (!addincrement(m[(bottom - 1) * cols + j], step++))
        {
          return false;
        }
      }
      bottom--;
      if (top < bottom)
      {
        for (std::size_t i = bottom; i > top; i--)
        {
          if (!addincrement(m[(i - 1) * cols + (right - 1)], step++))
          {
            return false;
          }
        }
        right--;
      }
      if (top < bottom && left < right)
      {
        for (std::size_t j = right; j > left; j--)
        {
          if (!addincrement(m[top * cols + (j - 1)], step++))
          {
            return false;
          }
        }
        top++;
      }
      if (top < bottom && left < right)
      {
        for (std::size_t i = top; i < bottom; i++)
        {
          if (!addincrement(m[i * cols + left], step++))
          {
            return false;
          }
        }
        left++;
      }
    }
    return true;
  }

  int processmatrix(std::istream& in, std::ostream& out, int* data, std::size_t rows, std::size_t cols)
  {
    for (std::size_t i = 0; i < rows * cols; i++)
    {
      if (!(in >> data[i]))
      {
        std::cerr << "error: invalid matrix data\n";
        return data_error;
      }
    }
    char extra = '\0';
    if (in >> extra)
    {
      std::cerr << "error: extra data after matrix\n";
      return data_error;
    }
    const std::size_t column = findcolumnwithlongestrun(data, rows, cols);
    if (!addspiral(data, rows, cols))
    {
      std::cerr << "error: matrix element overflow\n";
      return data_error;
    }
    out << column << '\n';
    out << rows << ' ' << cols;
    for (std::size_t i = 0; i < rows * cols; i++)
    {
      out << ' ' << data[i];
    }
    out << '\n';
    if (!out)
    {
      std::cerr << "error: cannot write in output file\n";
      return data_error;
    }
    return success;
  }

  int runlab(int argc, char** argv)
  {
    if (argc != expected_argc)
    {
      std::cerr << "error: wrong number of arguments\n";
      return startup_error;
    }
    const char* const mode = argv[mode_argument];
    if ((mode[0] != fixed_mode && mode[0] != dynamic_mode) || mode[1] != '\0')
    {
      std::cerr << "error: first parameter must be 1 or 2\n";
      return startup_error;
    }
    std::ifstream in{argv[input_argument]};
    if (!in)
    {
      std::cerr << "error: cannot open input file\n";
      return startup_error;
    }
    std::ofstream out{argv[output_argument]};
    if (!out)
    {
      std::cerr << "error: cannot open output file\n";
      return startup_error;
    }
    std::size_t rows = 0;
    std::size_t cols = 0;
    if (!readdimensions(in, rows, cols))
    {
      std::cerr << "error: invalid matrix size\n";
      return data_error;
    }
    const std::size_t total = rows * cols;
    if (mode[0] == fixed_mode)
    {
      if (total > limit)
      {
        std::cerr << "error: matrix size is bigger than " << limit << "\n";
        return data_error;
      }
      int data[limit] = {};
      return processmatrix(in, out, data, rows, cols);
    }
    int* data = nullptr;
    try
    {
      data = new int[total];
    }
    catch (const std::bad_alloc&)
    {
      std::cerr << "error: not enough memory\n";
      return data_error;
    }
    const int code = processmatrix(in, out, data, rows, cols);
    delete[] data;
    return code;
  }
}

int main(int argc, char** argv)
{
  return vezovsky::runlab(argc, argv);
}
