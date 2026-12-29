#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
namespace savkin
{
  constexpr int success_code = 0;
  constexpr int invalid_arg_code = 1;
  constexpr int internal_error_code = 2;
  constexpr int evil_magic_crutch_number = 10000;
  constexpr int arg_count = 4;
  constexpr char type_one = '1';
  constexpr char type_two = '2';
  bool fillMatrix(int *a, size_t sized, std::istream &input);
  int solve(int *a, size_t n, size_t m, std::istream &input, std::ostream &output);
  long int maxSumSdg(const int *a, size_t n, size_t m);
  long int minSumSdg(const int *a, size_t n, size_t m);
  int labrun(int argc, char *argv[]);
  int labrun(int argc, char *argv[])
  {
    try
    {
      if (argc < arg_count)
      {
        throw std::invalid_argument("Not enough arguments\n");
      }
      if (argc > arg_count)
      {
        throw std::invalid_argument("Too many arguments\n");
      }
      const char *const mem_type = argv[1];
      const char *const input_name = argv[2];
      const char *const output_name = argv[3];
      std::ifstream input{input_name};
      std::ofstream output{output_name};
      if (!input)
      {
        throw std::invalid_argument("Bad input file argument\n");
      }
      if (!output)
      {
        throw std::invalid_argument("Bad output file argument\n");
      }
      size_t n = 0;
      size_t m = 0;
      input >> n >> m;
      if (!input || n == 0 || m == 0 || m > (std::numeric_limits< std::size_t >::max() / n))
      {
        if (n == 0 && m == 0 && input)
        {
          return success_code;
        }
        std::cerr << "Wrong matrix size input\n";
        return internal_error_code;
      }
      if (mem_type[1] != '\0')
      {
        throw std::invalid_argument("First parameter is not a number\n");
      }
      if (mem_type[0] != type_one && mem_type[0] != type_two)
      {
        throw std::invalid_argument("First parameter is out of range\n");
      }
      if (mem_type[0] == type_one)
      {
        int matrixed[evil_magic_crutch_number] = {};
        return solve(matrixed, n, m, input, output);
      }
      else
      {
        if (n > std::numeric_limits< size_t >::max() / m)
        {
          std::cerr << "Matrix size input is too large\n";
          return internal_error_code;
        }
        const size_t sized = n * m;
        int *const matrixed = new int[sized];
        const int ret_val = solve(matrixed, n, m, input, output);
        delete[] matrixed;
        return ret_val;
      }
    }
    catch (const std::invalid_argument &e)
    {
      std::cerr << e.what();
      return invalid_arg_code;
    }
    catch (const std::bad_alloc &e)
    {
      std::cerr << e.what();
      return internal_error_code;
    }
    catch (...)
    {
      return internal_error_code;
    }
    return success_code;
  }

  int solve(int *a, size_t n, size_t m, std::istream &input, std::ostream &output)
  {
    if (!fillMatrix(a, n * m, input))
    {
      std::cerr << "Wrong matrix value input\n";
      return internal_error_code;
    }

    output << maxSumSdg(a, n, m) << "\n" << minSumSdg(a, n, m) << "\n";
    if (!output)
    {
      std::cerr << "Issue with saving output\n";
      return internal_error_code;
    }

    return success_code;
  }

  bool fillMatrix(int *a, size_t sized, std::istream &input)
  {
    for (size_t i = 0; i < sized; i++)
    {
      if (!(input >> a[i]))
      {
        return false;
      }
    }
    return true;
  }

  long int maxSumSdg(const int *a, size_t n, size_t m)
  {
    long int max = std::numeric_limits< long int >::min();
    size_t square_side = n;
    if (square_side > m)
    {
      square_side = m;
    }
    for (size_t i = 0; i < square_side; i++)
    {
      long int summed = 0;
      for (size_t j = 0; j < square_side; j++)
      {
        summed += a[j * m + (i + j) % square_side];
      }
      if (max < summed)
      {
        max = summed;
      }
    }
    return max;
  }

  long int minSumSdg(const int *a, size_t n, size_t m)
  {
    long int min = std::numeric_limits< long int >::max();
    size_t square_side = n;
    if (square_side > m)
    {
      square_side = m;
    }
    for (size_t i = 0; i < square_side; i++)
    {
      long int summed = 0;
      for (size_t j = 0; j < square_side; j++)
      {
        summed += a[j * m + (i + j) % square_side];
      }
      if (min > summed)
      {
        min = summed;
      }
    }
    return min;
  }
}
int main(int argc, char *argv[])
{
  return savkin::labrun(argc, argv);
}
