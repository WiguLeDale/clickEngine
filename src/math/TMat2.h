#ifndef GTMATRIX2D_H
#define GTMATRIX2D_H

#include "Vec2.h"
#include "RMat2.h"

namespace engmath{
class Torsor2;

class TMat2
{
public:
    RMat2 r;
    Vec2 t;

    // Constructors
    TMat2() = default;
    explicit TMat2(const Vec2& tr);
    explicit TMat2(const RMat2& rm);
    explicit TMat2(const RMat2& mat, const Vec2& t);

    // Operators
    TMat2 operator*(const TMat2& other) const;
    Vec2 operator*(const Vec2& v) const;
    Torsor2 operator*(const Torsor2& torsor) const;

    bool operator==(const TMat2& other) const;

    // Methods
    TMat2 inverted() const;
};

} // engmath

#endif // GTMATRIX2D_H
