#include <iostream>
#include <fstream>
#include <stdexcept>

namespace stamboliyski
{
  void fillmatrix(int *const matrix, std::ifstream &input, size_t rows, size_t cols)
  {
    for (size_t i = 0; i < rows * cols; i++)
    {
      if (!(input >> matrix[i]))
      {
        throw std::invalid_argument("invalid input into matrix");
      }
    }
  }
  int sedelement(size_t rows, size_t cols, int const *const p)
  {
    int countsedl = 0;
    for (size_t i = 0; i < rows; i++)
    {
      int row_min = p[i * cols];
      for (size_t j = 1; j < cols; j++)
      {
        if (p[i * cols + j] < row_min)
        {
          row_min = p[i * cols + j];
        }
      }
      for (size_t j = 0; j < cols; j++)
      {
        if (p[i * cols + j] == row_min)
        {
          bool is_col_max = true;
          for (size_t k = 0; k < rows; k++)
          {
            if (p[k * cols + j] > row_min)
            {
              is_col_max = false;
              break;
            }
          }
          if (is_col_max)
          {
            countsedl++;
          }
        }
      }
    }
    return countsedl;
  }
  int equalcolumn(const size_t rows, const size_t cols, int const *const p)
  {
    int colnum = 0;
    int max_len = 0;
    for (size_t i = 0; i < cols; i++)
    {
      int contnum = 1;
      for (size_t j = 0; j < rows; j++)
      {
        if (j != 0 && p[j * cols + i] == p[(j - 1) * cols + i])
        {
          contnum++;
        }
        else
        {
          contnum = 1;
        }
        if (contnum > max_len)
        {
          max_len = contnum;
          colnum = i + 1;
        }
      }
    }
    return colnum;
  }
  void outputToFileAndClose(const size_t rows, const size_t cols, int const *const p, std::ofstream &output)
  {
    output << sedelement(rows, cols, p) << "\n";
    output << equalcolumn(rows, cols, p) << "\n";
    output.close();
  }
  void processMatrix(int *const matrix, std::ifstream &input, const char *const outputpath, size_t rows, size_t cols)
  {
    fillmatrix(matrix, input, rows, cols);
    input.close();

    std::ofstream output(outputpath);
    if (!output.is_open())
    {
      throw std::runtime_error("Output did not open");
    }
    outputToFileAndClose(rows, cols, matrix, output);
  }
}

int main(int argc, char **argv)
{
  const int error_ret_zero = 0;
  const int error_ret_one = 1;
  const int error_ret_two = 2;
  const int argc_check_value = 4;
  const char check_char_val_one = '1';
  const char check_char_val_two = '2';
  const size_t matrix_size = 10000;
  if (argc != argc_check_value)
  {
    std::cerr << "Invalid number of arguments\n";
    return error_ret_one;
  }
  size_t rows = 0;
  size_t cols = 0;
  const char *const mode = argv[1];
  try
  {
    if ((mode[0] != check_char_val_one && mode[0] != check_char_val_two) || mode[1] != '\0')
    {
      throw std::invalid_argument("Invalid mode");
    }
  }
  catch (const std::invalid_argument &e)
  {
    std::cerr << "Invalid mode\n";
    return error_ret_one;
  }
  const char *const inputpath = argv[2];
  const char *const outputpath = argv[3];
  std::ifstream input(inputpath);
  if (!input.is_open())
  {
    std::cerr << "Input did not open\n";
    return error_ret_one;
  }
  if (!(input >> rows >> cols))
  {
    std::cerr << "Invalid row/col input\n";
    return error_ret_one;
  }
  if ((rows == 0 && cols > 0) || (rows > 0 && cols == 0))
  {
    std::cerr << "Invalid row/col input\n";
    return error_ret_one;
  }
  if (mode[0] == check_char_val_one)
  {
    if (rows * cols > matrix_size)
    {
      std::cerr << "Invalid input into matrix size or mode\n";
      return error_ret_one;
    }
    int matrix[matrix_size];
    try
    {
      stamboliyski::processMatrix(matrix, input, outputpath, rows, cols);
    }
    catch (const std::invalid_argument &e)
    {
      std::cerr << "Invalid arg" << "\n";
      return error_ret_one;
    }
    catch (const std::runtime_error &e)
    {
      std::cerr << "Error at output" << "\n";
      return error_ret_one;
    }
  }
  else if (mode[0] == check_char_val_two)
  {
    int *matrix = nullptr;
    try
    {
      matrix = new int[rows * cols]();
      stamboliyski::processMatrix(matrix, input, outputpath, rows, cols);
    }
    catch (const std::bad_alloc &e)
    {
      std::cerr << "Bad alloc at matrix creation\n";
      return error_ret_two;
    }
    catch (const std::invalid_argument &e)
    {
      delete[] matrix;
      std::cerr << "Invalid argument" << "\n";
      return error_ret_one;
    }
    catch (const std::runtime_error &e)
    {
      delete[] matrix;
      std::cerr << "Error at output" << "\n";
      return error_ret_one;
    }
    delete[] matrix;
  }
  return error_ret_zero;
}
