#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include "shape.hpp"

namespace anikina
{
  class Bubble: public Shape
  {
  private:
    point_t circleCenter_;
    double radius_;
    point_t pos_;

  public:
    Bubble(const point_t & circleCenter, double radius, const point_t & pos);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & newPos) override;
    void move(double dx, double dy) override;
    void scale(double scaleCoefficient) override;
  };
}

#endif
