#include "shape.hpp"
#include <ostream>

namespace anokhin
{
  std::ostream & operator<<(std::ostream & os, const Shape & shape)
  {
    return shape.serialize(os);
  }
}
