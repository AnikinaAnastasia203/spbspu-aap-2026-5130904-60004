#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>

#include "base-types.hpp"
#include "bubble.hpp"
#include "rectangle.hpp"
#include "ring.hpp"
#include "shape.hpp"

namespace anikina
{
  void scaleRelativeTo(Shape & shape, const point_t & scalePoint, double scaleCoefficient)
  {
    const point_t centerBefore = shape.getFrameRect().pos;
    shape.move(scalePoint);
    const point_t centerAfter = shape.getFrameRect().pos;
    const double dx = centerBefore.x - centerAfter.x;
    const double dy = centerBefore.y - centerAfter.y;
    shape.scale(scaleCoefficient);
    shape.move(dx * scaleCoefficient, dy * scaleCoefficient);
  }

  void scaleAll(Shape ** shapes, std::size_t count, const point_t & scalePoint, double scaleCoefficient)
  {
    for (std::size_t i = 0; i < count; ++i) {
      scaleRelativeTo(*shapes[i], scalePoint, scaleCoefficient);
    }
  }

  void deleteShapes(Shape ** shapes, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i) {
      delete shapes[i];
    }
  }

  void printFrame(const rectangle_t & frame)
  {
    std::cout << "center (" << frame.pos.x << ", " << frame.pos.y << "), ";
    std::cout << "width " << frame.width << ", height " << frame.height;
  }

  rectangle_t getTotalFrame(Shape ** shapes, std::size_t count)
  {
    rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width / 2.0;
    double right = first.pos.x + first.width / 2.0;
    double bottom = first.pos.y - first.height / 2.0;
    double top = first.pos.y + first.height / 2.0;
    for (std::size_t i = 1; i < count; ++i) {
      rectangle_t frame = shapes[i]->getFrameRect();
      double frameLeft = frame.pos.x - frame.width / 2.0;
      double frameRight = frame.pos.x + frame.width / 2.0;
      double frameBottom = frame.pos.y - frame.height / 2.0;
      double frameTop = frame.pos.y + frame.height / 2.0;
      if (frameLeft < left) {
        left = frameLeft;
      }
      if (frameRight > right) {
        right = frameRight;
      }
      if (frameBottom < bottom) {
        bottom = frameBottom;
      }
      if (frameTop > top) {
        top = frameTop;
      }
    }
    return {right - left, top - bottom, {(left + right) / 2.0, (bottom + top) / 2.0}};
  }

  void printInfo(Shape ** shapes, std::size_t count)
  {
    double totalArea = 0.0;
    for (std::size_t i = 0; i < count; ++i) {
      double area = shapes[i]->getArea();
      totalArea += area;
      std::cout << "Shape " << i + 1 << ": area " << area << "; frame: ";
      printFrame(shapes[i]->getFrameRect());
      std::cout << "\n";
    }
    std::cout << "Total area: " << totalArea << "\n";
    std::cout << "Total frame: ";
    printFrame(getTotalFrame(shapes, count));
    std::cout << "\n";
  }
}

int main()
{
  using namespace anikina;

  const std::size_t count = 4;
  Shape * shapes[count] = {};

  try {
    shapes[0] = new Rectangle(4.0, 2.0, point_t{1.0, 1.0});
    shapes[1] = new Rectangle(point_t{-3.0, -2.0}, point_t{-1.0, 1.0});
    shapes[2] = new Bubble(point_t{5.0, 5.0}, 2.0, point_t{5.5, 4.5});
    shapes[3] = new Ring(point_t{-4.0, 4.0}, 3.0, 1.0);

    std::cout << "Before scaling:\n";
    printInfo(shapes, count);

    point_t scalePoint{0.0, 0.0};
    double scaleCoefficient = 0.0;
    std::cout << "Enter scaling point (x y) and scale coefficient:\n";
    if (!(std::cin >> scalePoint.x >> scalePoint.y >> scaleCoefficient)) {
      throw std::invalid_argument("invalid input");
    }

    scaleAll(shapes, count, scalePoint, scaleCoefficient);

    std::cout << "After scaling:\n";
    printInfo(shapes, count);
  } catch (const std::exception & e) {
    std::cerr << "Error: " << e.what() << "\n";
    deleteShapes(shapes, count);
    return 1;
  }

  deleteShapes(shapes, count);
  return 0;
}
