#include <iostream>
#include <limits>

namespace korchevskii {
  constexpr int success = 0;
  constexpr int unexpected_input_error = 1;
  constexpr int too_few_elements_error = 2;
  constexpr int counter_overflow_error = 2;

  class SecondLargest {
  public:
    void addElement(int value) noexcept;
    int writeResult(std::ostream& out, std::ostream& err) const;

  private:
    int largest_ = 0;
    int second_largest_ = std::numeric_limits< int >::min();
    bool has_largest_ = false;
    bool has_second_ = false;
  };

  class MinimumCount {
  public:
    void addElement(int value) noexcept;
    int writeResult(std::ostream& out, std::ostream& err) const;

  private:
    int minimum_ = 0;
    unsigned long long count_ = 0;
    bool overflow_ = false;
  };

  int processSequence(std::istream& in, std::ostream& out, std::ostream& err);
}

void korchevskii::SecondLargest::addElement(const int value) noexcept
{
  if (!has_largest_) {
    largest_ = value;
    has_largest_ = true;
    return;
  }

  if (value >= largest_) {
    second_largest_ = largest_;
    largest_ = value;
  } else if (value > second_largest_) {
    second_largest_ = value;
  }
  has_second_ = true;
}

int korchevskii::SecondLargest::writeResult(std::ostream& out, std::ostream& err) const
{
  if (!has_second_) {
    err << "[SUB-MAX] The sequence must contain at least 2 elements\n";
    return too_few_elements_error;
  }
  out << second_largest_ << '\n';
  return success;
}

void korchevskii::MinimumCount::addElement(const int value) noexcept
{
  if (count_ == 0 || value < minimum_) {
    minimum_ = value;
    count_ = 1;
    overflow_ = false;
  } else if (value == minimum_) {
    if (count_ == std::numeric_limits< unsigned long long >::max()) {
      overflow_ = true;
    } else {
      ++count_;
    }
  }
}

int korchevskii::MinimumCount::writeResult(std::ostream& out, std::ostream& err) const
{
  if (overflow_) {
    err << "Counter overflow\n";
    return counter_overflow_error;
  }
  out << count_ << '\n';
  return success;
}

int korchevskii::processSequence(std::istream& in, std::ostream& out, std::ostream& err)
{
  SecondLargest second_largest;
  MinimumCount minimum_count;
  int input = 0;
  while ((in >> input) && (input != 0)) {
    second_largest.addElement(input);
    minimum_count.addElement(input);
  }

  if (in.fail()) {
    err << "Unexpected input\n";
    return unexpected_input_error;
  }

  const int second_status = second_largest.writeResult(out, err);
  const int minimum_status = minimum_count.writeResult(out, err);
  return second_status != success ? second_status : minimum_status;
}

int main()
{
  return korchevskii::processSequence(std::cin, std::cout, std::cerr);
}
