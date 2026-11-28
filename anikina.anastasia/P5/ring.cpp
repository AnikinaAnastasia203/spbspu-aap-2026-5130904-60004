#include "ring.hpp"

#include <cmath>
#include <stdexcept>

namespace anikina
{
  Ring::Ring(const point_t & pos, double outerRadius, double innerRadius):
    pos_(pos),
    outerRadius_(outerRadius),
    innerRadius_(innerRadius)
  {
    if (innerRadius_ <= 0.0 || outerRadius_ <= innerRadius_) {
      throw std::invalid_argument("Ring: radii must satisfy 0 < inner < outer");
    }
  }

  double Ring::getArea() const
  {
    const double pi = std::acos(-1.0);
    return pi * (outerRadius_ * outerRadius_ - innerRadius_ * innerRadius_);
  }

  rectangle_t Ring::getFrameRect() const
  {
    return {2.0 * outerRadius_, 2.0 * outerRadius_, pos_};
  }

  void Ring::move(const point_t & newPos)
  {
    pos_ = newPos;
  }

  void Ring::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Ring::scale(double scaleCoefficient)
  {
    if (scaleCoefficient <= 0.0) {
      throw std::invalid_argument("Ring: scale coefficient must be positive");
    }
    outerRadius_ *= scaleCoefficient;
    innerRadius_ *= scaleCoefficient;
  }
}
