#include "bubble.hpp"

#include <cmath>
#include <stdexcept>

namespace anikina
{
  Bubble::Bubble(const point_t & circleCenter, double radius, const point_t & pos):
    circleCenter_(circleCenter),
    radius_(radius),
    pos_(pos)
  {
    if (radius_ <= 0.0) {
      throw std::invalid_argument("Bubble: radius must be positive");
    }
    const double dx = pos_.x - circleCenter_.x;
    const double dy = pos_.y - circleCenter_.y;
    const double distanceSquared = dx * dx + dy * dy;
    if (distanceSquared <= 0.0 || distanceSquared >= radius_ * radius_) {
      throw std::invalid_argument("Bubble: center must be inside the circle and differ from its center");
    }
  }

  double Bubble::getArea() const
  {
    const double pi = std::acos(-1.0);
    return pi * radius_ * radius_;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    return {2.0 * radius_, 2.0 * radius_, circleCenter_};
  }

  void Bubble::move(const point_t & newPos)
  {
    move(newPos.x - pos_.x, newPos.y - pos_.y);
  }

  void Bubble::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
    circleCenter_.x += dx;
    circleCenter_.y += dy;
  }

  void Bubble::scale(double scaleCoefficient)
  {
    if (scaleCoefficient <= 0.0) {
      throw std::invalid_argument("Bubble: scale coefficient must be positive");
    }
    circleCenter_.x = pos_.x + (circleCenter_.x - pos_.x) * scaleCoefficient;
    circleCenter_.y = pos_.y + (circleCenter_.y - pos_.y) * scaleCoefficient;
    radius_ *= scaleCoefficient;
  }
}
