#include <cstddef>
#include <exception>
#include <fstream>
#include <iostream>
#include <limits>

namespace soloviev {
  constexpr std::size_t MAX_SIZE = 10000;
  constexpr char DIGIT_ZERO = '0';
  constexpr char DIGIT_NINE = '9';
  constexpr int FIXED = 1;
  constexpr int DYNAMIC = 2;
  constexpr int MAX_MODE = DYNAMIC;
  constexpr int ARG_ERR = 1;
  constexpr int IN_ERR = 2;
  constexpr int N_ARGS = 4;
  constexpr int BASE = 10;

  int getMode(const char *arg)
  {
    if (!*arg) {
      return 0;
    }

    int mode = 0;
    bool bad = false;
    for (const char *p = arg; *p; ++p) {
      if (*p < DIGIT_ZERO || *p > DIGIT_NINE) {
        return 0;
      }
      if (!bad) {
        mode = mode * BASE + (*p - DIGIT_ZERO);
        if (mode > MAX_MODE) {
          bad = true;
        }
      }
    }
    if (bad || mode < FIXED) {
      return 0;
    }
    return mode;
  }

  bool read(std::istream &in, int *a, std::size_t total)
  {
    for (std::size_t i = 0; i < total; ++i) {
      if (!(in >> a[i])) {
        return false;
      }
    }
    char extra = 0;
    if (in >> extra) {
      return false;
    }
    return !in.bad();
  }

  std::size_t findCol(const int *a, std::size_t rows, std::size_t cols)
  {
    std::size_t ans = 0;
    if (rows > 0 && cols > 0) {
      std::size_t best_len = 0;
      for (std::size_t col = 0; col < cols; ++col) {
        std::size_t cur_len = 1;
        std::size_t max_len = 1;
        for (std::size_t row = 1; row < rows; ++row) {
          const std::size_t IDX_PREV = (row - 1) * cols + col;
          const std::size_t IDX_CUR = row * cols + col;
          if (a[IDX_PREV] == a[IDX_CUR]) {
            ++cur_len;
            if (cur_len > max_len) {
              max_len = cur_len;
            }
          } else {
            cur_len = 1;
          }
        }
        if (max_len > best_len) {
          best_len = max_len;
          ans = col + 1;
        }
      }
    }
    return ans;
  }

  bool spiral(int *a, std::size_t rows, std::size_t cols, std::size_t total)
  {
    if (total == 0) {
      return true;
    }
    const long long STRIDE = static_cast< long long >(cols);
    int top = 0;
    int bottom = static_cast< int >(rows) - 1;
    int left = 0;
    int right = static_cast< int >(cols) - 1;
    std::size_t done = 0;
    std::size_t k = 1;
    int side = 0;
    const int SIDE_COUNT = 4;
    const int MAX_INT = std::numeric_limits< int >::max();
    while (done < total) {
      long long pos = 0;
      int len = 0;
      long long delta = 0;
      switch (side) {
      case 0:
        pos = bottom * STRIDE + left;
        len = right - left + 1;
        delta = 1;
        --bottom;
        break;
      case 1:
        pos = bottom * STRIDE + right;
        len = bottom - top + 1;
        delta = -STRIDE;
        --right;
        break;
      case 2:
        pos = top * STRIDE + right;
        len = right - left + 1;
        delta = -1;
        ++top;
        break;
      default:
        pos = top * STRIDE + left;
        len = bottom - top + 1;
        delta = STRIDE;
        ++left;
        break;
      }
      for (int i = 0; i < len && done < total; ++i, pos += delta) {
        if (k > static_cast< std::size_t >(static_cast< long long >(MAX_INT) - a[pos])) {
          return false;
        }
        a[pos] = static_cast< int >(a[pos] + static_cast< long long >(k++));
        ++done;
      }
      side = (side + 1) % SIDE_COUNT;
    }
    return true;
  }

  int process(std::istream &in, std::ostream &out, int *a, std::size_t rows, std::size_t cols)
  {
    const std::size_t TOTAL = rows * cols;
    if (!read(in, a, TOTAL)) {
      std::cerr << "Invalid matrix\n";
      return IN_ERR;
    }

    const std::size_t ANS = findCol(a, rows, cols);
    if (!spiral(a, rows, cols, TOTAL)) {
      std::cerr << "Matrix element overflow\n";
      return IN_ERR;
    }

    out << ANS << '\n';
    out << rows << ' ' << cols;
    for (std::size_t i = 0; i < TOTAL; ++i) {
      out << ' ' << a[i];
    }
    out << '\n';
    out.flush();
    if (!out) {
      std::cerr << "Output error\n";
      return IN_ERR;
    }
    return 0;
  }
}

int main(int argc, char **argv)
{
  if (argc != soloviev::N_ARGS) {
    std::cerr << "Invalid number of arguments\n";
    return soloviev::ARG_ERR;
  }

  const int MODE = soloviev::getMode(argv[1]);
  if (MODE == 0) {
    std::cerr << "Invalid mode\n";
    return soloviev::ARG_ERR;
  }

  std::ifstream in(argv[2]);
  if (!in) {
    std::cerr << "Cannot open input file\n";
    return soloviev::IN_ERR;
  }

  std::ofstream out(argv[3]);
  if (!out) {
    std::cerr << "Cannot open output file\n";
    return soloviev::IN_ERR;
  }

  int tmp_rows = 0;
  int tmp_cols = 0;
  if (!(in >> tmp_rows >> tmp_cols) || tmp_rows < 0 || tmp_cols < 0) {
    std::cerr << "Invalid matrix\n";
    return soloviev::IN_ERR;
  }

  const std::size_t ROWS = static_cast< std::size_t >(tmp_rows);
  const std::size_t COLS = static_cast< std::size_t >(tmp_cols);
  if (COLS != 0 && ROWS > std::numeric_limits< std::size_t >::max() / COLS) {
    std::cerr << "Matrix is too large\n";
    return soloviev::IN_ERR;
  }
  const std::size_t TOTAL = ROWS * COLS;

  if (MODE == soloviev::FIXED) {
    if (TOTAL > soloviev::MAX_SIZE) {
      std::cerr << "Matrix is too large\n";
      return soloviev::IN_ERR;
    }
    int fixed[soloviev::MAX_SIZE] = {};
    return soloviev::process(in, out, fixed, ROWS, COLS);
  }

  if (TOTAL > std::numeric_limits< std::size_t >::max() / sizeof(int)
      || TOTAL > static_cast< std::size_t >(std::numeric_limits< long long >::max())) {
    std::cerr << "Matrix is too large\n";
    return soloviev::IN_ERR;
  }

  int *a = nullptr;
  try {
    a = new int[TOTAL];
  } catch (const std::exception &) {
    std::cerr << "Memory allocation failed\n";
    return soloviev::IN_ERR;
  }

  const int RES = soloviev::process(in, out, a, ROWS, COLS);
  delete[] a;
  return RES;
}
