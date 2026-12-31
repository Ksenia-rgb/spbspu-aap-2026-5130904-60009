#include <cstddef>
#include <fstream>
#include <iostream>
#include <limits>
#include <new>

namespace korchevskii {
  constexpr std::size_t max_fixed_elements = 10000;
  constexpr int fixed_array_mode = 1;
  constexpr int dynamic_array_mode = 2;
  constexpr int expected_args_count = 4;

  namespace exit_code {
    constexpr int success = 0;
    constexpr int argument_error = 1;
    constexpr int processing_error = 2;
  }

  bool parseMode(const char* text, int& mode)
  {
    if ((text[0] == '1') && (text[1] == '\0')) {
      mode = fixed_array_mode;
      return true;
    }
    if ((text[0] == '2') && (text[1] == '\0')) {
      mode = dynamic_array_mode;
      return true;
    }
    return false;
  }

  bool readDimensions(std::istream& input, std::size_t& rows, std::size_t& columns, std::size_t& element_count)
  {
    long long input_rows = 0;
    long long input_columns = 0;
    if (!(input >> input_rows >> input_columns)) {
      return false;
    }
    if ((input_rows < 0) || (input_columns < 0)) {
      return false;
    }
    if ((static_cast< unsigned long long >(input_rows) > std::numeric_limits< std::size_t >::max())
        || (static_cast< unsigned long long >(input_columns) > std::numeric_limits< std::size_t >::max())) {
      return false;
    }
    rows = static_cast< std::size_t >(input_rows);
    columns = static_cast< std::size_t >(input_columns);
    if ((rows == 0) != (columns == 0)) {
      return false;
    }
    if ((columns != 0) && (rows > (std::numeric_limits< std::size_t >::max() / columns))) {
      return false;
    }
    element_count = rows * columns;
    return true;
  }

  bool readElements(std::istream& input, int* values, std::size_t element_count)
  {
    for (std::size_t i = 0; i < element_count; ++i) {
      if (!(input >> values[i])) {
        return false;
      }
    }
    input >> std::ws;
    return input.eof() && !input.bad();
  }

  std::size_t countLocalMax(const int* values, std::size_t rows, std::size_t columns)
  {
    std::size_t count = 0;
    if ((rows < 3) || (columns < 3)) {
      return count;
    }
    for (std::size_t row = 1; row < (rows - 1); ++row) {
      for (std::size_t column = 1; column < (columns - 1); ++column) {
        const int value = values[row * columns + column];
        bool is_local_maximum = true;
        for (std::size_t neighbor_row = row - 1; neighbor_row <= row + 1; ++neighbor_row) {
          for (std::size_t neighbor_column = column - 1; neighbor_column <= column + 1; ++neighbor_column) {
            if ((neighbor_row == row) && (neighbor_column == column)) {
              continue;
            }
            if (value <= values[neighbor_row * columns + neighbor_column]) {
              is_local_maximum = false;
            }
          }
        }
        if (is_local_maximum) {
          ++count;
        }
      }
    }
    return count;
  }

  long long minSumOnMainDiagonals(const int* values, std::size_t rows, std::size_t columns)
  {
    bool has_diagonal = false;
    long long min_sum = 0;
    for (std::size_t start_column = 0; start_column < columns; ++start_column) {
      long long sum = 0;
      std::size_t row = 0;
      std::size_t column = start_column;
      while (row < rows) {
        sum += values[row * columns + column];
        ++row;
        if (column == 0) {
          break;
        }
        --column;
      }
      if ((!has_diagonal) || (sum < min_sum)) {
        min_sum = sum;
        has_diagonal = true;
      }
    }
    for (std::size_t start_row = 1; start_row < rows; ++start_row) {
      long long sum = 0;
      std::size_t row = start_row;
      std::size_t column = columns - 1;
      while (row < rows) {
        sum += values[row * columns + column];
        ++row;
        if (column == 0) {
          break;
        }
        --column;
      }
      if ((!has_diagonal) || (sum < min_sum)) {
        min_sum = sum;
        has_diagonal = true;
      }
    }
    return has_diagonal ? min_sum : 0;
  }

  bool processMatrix(
      std::istream& input, int* values, std::size_t rows, std::size_t columns, std::size_t& count, long long& min_sum)
  {
    if (!readElements(input, values, rows * columns)) {
      std::cerr << "Error: the input file does not contain a valid matrix.\n";
      return false;
    }
    count = countLocalMax(values, rows, columns);
    min_sum = minSumOnMainDiagonals(values, rows, columns);
    return true;
  }

  bool run(std::istream& input, int mode, std::size_t& count, long long& min_sum)
  {
    std::size_t rows = 0;
    std::size_t columns = 0;
    std::size_t element_count = 0;
    if (!readDimensions(input, rows, columns, element_count)) {
      std::cerr << "Error: the input file does not contain valid dimensions.\n";
      return false;
    }
    if (mode == fixed_array_mode) {
      if (element_count > max_fixed_elements) {
        std::cerr << "Error: a fixed array can contain at most " << max_fixed_elements << " elements.\n";
        return false;
      }
      int elements[max_fixed_elements] = {};
      return processMatrix(input, elements, rows, columns, count, min_sum);
    }
    if (element_count > std::numeric_limits< std::size_t >::max() / sizeof(int)) {
      std::cerr << "Error: the matrix is too large.\n";
      return false;
    }
    int* elements = nullptr;
    try {
      elements = new int[element_count];
    } catch (const std::bad_alloc&) {
      std::cerr << "Error: not enough memory to store the matrix.\n";
      return false;
    }
    const bool result = processMatrix(input, elements, rows, columns, count, min_sum);
    delete[] elements;
    return result;
  }
}

int main(int argc, char* argv[])
{
  if (argc != korchevskii::expected_args_count) {
    std::cerr << "Error: expected a mode, an input file, and an output file.\n";
    return korchevskii::exit_code::argument_error;
  }
  const char* const mode_text = argv[1];
  const char* const input_path = argv[2];
  const char* const output_path = argv[3];
  int mode = 0;
  if (!korchevskii::parseMode(mode_text, mode)) {
    std::cerr << "Error: mode must be 1 (fixed array) or 2 (dynamic array).\n";
    return korchevskii::exit_code::argument_error;
  }
  std::ifstream input{input_path};
  if (!input) {
    std::cerr << "Error: cannot open the input file.\n";
    return korchevskii::exit_code::argument_error;
  }
  std::size_t count = 0;
  long long min_sum = 0;
  if (!korchevskii::run(input, mode, count, min_sum)) {
    return korchevskii::exit_code::processing_error;
  }
  input.close();
  std::ofstream output{output_path};
  if (!output) {
    std::cerr << "Error: cannot open the output file.\n";
    return korchevskii::exit_code::argument_error;
  }
  output << count << '\n' << min_sum << '\n';
  output.close();
  if (!output) {
    std::cerr << "Error: cannot write to the output file.\n";
    return korchevskii::exit_code::processing_error;
  }
  return korchevskii::exit_code::success;
}
