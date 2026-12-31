#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <shape.hpp>
#include <cstddef>

namespace zybtsev
{
  class CompositeShape : public Shape
  {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    ~CompositeShape() override;

    void add(Shape* shape);
    void append(Shape* shape);
    void preappend(Shape* shape);

    Shape* first();
    const Shape* first() const;

    Shape* last();
    const Shape* last() const;

    Shape* at(std::size_t index);
    const Shape* at(std::size_t index) const;

    Shape* get(std::size_t index);
    const Shape* get(std::size_t index) const;

    void remove(std::size_t index);
    void remove(Shape* shape);

    void dropFirst();
    void dropLast();
    void clear();

    std::size_t size() const noexcept;
    bool empty() const noexcept;

    double getArea() const override;
    rectangle_t getFrameRect() const override;

    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

    Shape* clone() const override;

  private:
    Shape** shapes_;
    std::size_t size_;

    void checkShape(Shape* shape) const;
  };
}

#endif
