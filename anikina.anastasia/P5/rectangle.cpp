#include "rectangle.hpp"

#include <stdexcept>

namespace anikina
{
  Rectangle::Rectangle(double width, double height, const point_t & pos):
    width_(width),
    height_(height),
    pos_(pos)
  {
    if (width_ <= 0.0 || height_ <= 0.0) {
      throw std::invalid_argument("Rectangle: width and height must be positive");
    }
  }

  Rectangle::Rectangle(const point_t & leftBottom, const point_t & rightTop):
    width_(rightTop.x - leftBottom.x),
    height_(rightTop.y - leftBottom.y),
    pos_{(leftBottom.x + rightTop.x) / 2.0, (leftBottom.y + rightTop.y) / 2.0}
  {
    if (width_ <= 0.0 || height_ <= 0.0) {
      throw std::invalid_argument("Rectangle: corners do not form a valid rectangle");
    }
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, pos_};
  }

  void Rectangle::move(const point_t & newPos)
  {
    pos_ = newPos;
  }

  void Rectangle::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Rectangle::scale(double scaleCoefficient)
  {
    if (scaleCoefficient <= 0.0) {
      throw std::invalid_argument("Rectangle: scale coefficient must be positive");
    }
    width_ *= scaleCoefficient;
    height_ *= scaleCoefficient;
  }
}

