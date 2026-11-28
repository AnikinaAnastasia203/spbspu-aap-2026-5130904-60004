#ifndef RING_HPP
#define RING_HPP

#include "shape.hpp"

namespace anikina
{
  class Ring: public Shape
  {
  private:
    point_t pos_;
    double outerRadius_;
    double innerRadius_;

  public:
    Ring(const point_t & pos, double outerRadius, double innerRadius);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & newPos) override;
    void move(double dx, double dy) override;
    void scale(double scaleCoefficient) override;
  };
}

#endif
