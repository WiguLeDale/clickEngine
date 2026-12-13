#ifndef Vector2d_H
#define Vector2d_H

// stl
#include <string>

namespace engmath{

class Vec2
{
public:
    double x=0.0;
    double y=0.0;

    // Constructors
    Vec2() = default;
    Vec2(double x,double y);
    explicit Vec2(double scalar);

    // Methods
    void normalize();
    Vec2 normalized() const;
    double squaredNorm() const;
    double norm() const;

    Vec2 opposite() const;
    void makeOpposite();

    Vec2 distance(const Vec2& other) const;
    double angle(const Vec2& other) const;

    double dot(const Vec2& other) const;
    double cross(const Vec2& other) const;
    double pseudoCrossProduct(const Vec2& other) const;

    // Operators
    bool operator==(const Vec2& other) const;

    Vec2 operator*(const Vec2& other) const;
    Vec2 operator*(double scalar) const;

    Vec2 operator/(double scalar) const;

    Vec2 operator+(const Vec2& other) const;
    Vec2 operator+(double scalar) const;

    Vec2 operator-(const Vec2& other) const;
    Vec2 operator-(double scalar) const;
    Vec2 operator-() const;

    std::string toStr(size_t spaces=2) const;
};

} // engmath

#endif // Vector2d_H
