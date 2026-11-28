#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace anikina
{
  class Rectangle: public Shape
  {
  private:
    double width_;
    double height_;
    point_t pos_;

  public:
    Rectangle(double width, double height, const point_t & pos);
    Rectangle(const point_t & leftBottom, const point_t & rightTop);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & newPos) override;
    void move(double dx, double dy) override;
    void scale(double scaleCoefficient) override;
  };
}

#endif
