#ifndef GRMATRIX2D_H
#define GRMATRIX2D_H

// stl
#include <string>

namespace engmath{
class Vec2;
class TMat2;

class RMat2
{
public:
    // Public members
    double xx = 0.0;
    double xy = 0.0;
    double yx = 0.0;
    double yy = 0.0;

    // Constructors
    RMat2() = default;
    RMat2(const double xx,const double xy,
          const double yx,const double yy);
    RMat2(const double angle);

    // Operators
    bool operator==(const RMat2& other) const;

    RMat2 operator*(const RMat2& other) const;
    Vec2 operator*(const Vec2& v) const;
    TMat2 operator*(const TMat2& other) const;
    RMat2 operator*(double scalar) const;

    RMat2 operator/(double scalar) const;

    RMat2 operator+(const RMat2& other) const;
    RMat2 operator+(double scalar) const;

    RMat2 operator-(const RMat2& other) const;
    RMat2 operator-(double scalar) const;
    RMat2 operator-() const;

    // Methods
    RMat2 inverted() const;

    std::string toStr() const;
};

} // engmath

#endif // GRMATRIX2D_H
