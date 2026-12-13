#ifndef RECTANGLE_H
#define RECTANGLE_H

// Engine
#include "Vec2.h"

namespace engmath{

class Rectangle
{
public:
    // Constructor
    Rectangle(double x=0.0,
              double y=0.0,
              double halfWidth=0.0,
              double halfHeight=0.0);
    Rectangle(Vec2 origin,
              double halfWidth=0.0,
              double halfHeight=0.0);

    Rectangle(const Rectangle& other) = default;
    Rectangle(Rectangle&& other) = default;
    Rectangle& operator=(const Rectangle& other) = default;
    Rectangle& operator=(Rectangle&& other) = default;

    // Methods
    bool isInside(const Vec2& point) const;
    bool intersects(const Rectangle& other) const;
    bool canContain(const Rectangle& other) const;
    void combine(const Rectangle& other);

    double left() const;
    double right() const;
    double top() const;
    double bottom() const;

    double& centerX();
    double& centerY();
    double centerX() const;
    double centerY() const;

    double width() const;
    double height() const;

    double halfWidth() const;
    void setHalfWidth(double newHalfWidth);

    double halfHeight() const;
    void setHalfHeight(double newHalfHeight);

    // operators
    bool operator==(const Rectangle& other);
    bool operator!=(const Rectangle& other);

private:
    double m_x = 0.0;
    double m_y = 0.0;
    double m_halfWidth = 0.0;
    double m_halfHeight = 0.0;
};

} // engmath

#endif // RECTANGLE_H
