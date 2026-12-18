#include <iostream>
#include <limits>

namespace mishchenko
{
  constexpr int success = 0;
  constexpr int invalid_input_error = 1;
  constexpr int impossible_calculation_error = 2;

  class LocMinCounter
  {
  public:
    void add(int value) noexcept;
    bool print(std::ostream& output, std::ostream& error) const;

  private:
    int previous_ = 0;
    int current_ = 0;
    unsigned int count_ = 0;
    bool has_previous_ = false;
    bool has_current_ = false;
    bool overflow_ = false;
  };

  class LocMaxCounter
  {
  public:
    void add(int value) noexcept;
    bool print(std::ostream& output, std::ostream& error) const;

  private:
    int previous_ = 0;
    int current_ = 0;
    unsigned int count_ = 0;
    bool has_previous_ = false;
    bool has_current_ = false;
    bool overflow_ = false;
  };

  int process(std::istream& input, std::ostream& output, std::ostream& error);
}

void mishchenko::LocMinCounter::add(int value) noexcept
{
  if (!has_previous_)
  {
    previous_ = value;
    has_previous_ = true;
    return;
  }
  if (!has_current_)
  {
    current_ = value;
    has_current_ = true;
    return;
  }
  if ((previous_ > current_) && (current_ < value) && !overflow_)
  {
    if (count_ == std::numeric_limits< unsigned int >::max())
    {
      overflow_ = true;
    }
    else
    {
      count_++;
    }
  }
  previous_ = current_;
  current_ = value;
}

bool mishchenko::LocMinCounter::print(std::ostream& output, std::ostream& error) const
{
  if (!has_previous_)
  {
    error << "Error: empty sequence for LOC-MIN\n";
    return false;
  }
  if (overflow_)
  {
    error << "Error: overflow in LOC-MIN count\n";
    return false;
  }
  output << count_ << '\n';
  return true;
}

void mishchenko::LocMaxCounter::add(int value) noexcept
{
  if (!has_previous_)
  {
    previous_ = value;
    has_previous_ = true;
    return;
  }
  if (!has_current_)
  {
    current_ = value;
    has_current_ = true;
    return;
  }
  if ((previous_ < current_) && (current_ > value) && !overflow_)
  {
    if (count_ == std::numeric_limits< unsigned int >::max())
    {
      overflow_ = true;
    }
    else
    {
      count_++;
    }
  }
  previous_ = current_;
  current_ = value;
}

bool mishchenko::LocMaxCounter::print(std::ostream& output, std::ostream& error) const
{
  if (!has_previous_)
  {
    error << "Error: empty sequence for LOC-MAX\n";
    return false;
  }
  if (overflow_)
  {
    error << "Error: overflow in LOC-MAX count\n";
    return false;
  }
  output << count_ << '\n';
  return true;
}

int mishchenko::process(std::istream& input, std::ostream& output, std::ostream& error)
{
  LocMinCounter loc_min;
  LocMaxCounter loc_max;
  int value = 0;
  bool terminated = false;
  while (input >> value)
  {
    if (value == 0)
    {
      terminated = true;
      break;
    }
    loc_min.add(value);
    loc_max.add(value);
  }

  if (!terminated)
  {
    error << "Error: invalid input\n";
    return invalid_input_error;
  }

  char extra = '\0';
  if ((input >> extra) || !input.eof() || input.bad())
  {
    error << "Error: extra data after \"0\"\n";
    return invalid_input_error;
  }

  const bool loc_min_success = loc_min.print(output, error);
  const bool loc_max_success = loc_max.print(output, error);
  if (!loc_min_success || !loc_max_success)
  {
    return impossible_calculation_error;
  }
  return success;
}

int main()
{
  return mishchenko::process(std::cin, std::cout, std::cerr);
}

