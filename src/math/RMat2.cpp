//---------------------
#include "RMat2.h"
//---------------------

//stl
#include <cmath>

// engmath
#include "Vec2.h"
#include "TMat2.h"

// namespaces used
using namespace engmath;
using namespace std;

// Constructors --------------------------------------------------------------//
RMat2::RMat2(double _xx, double _xy, double _yx, double _yy)
    : xx(_xx)
    , xy(_xy)
    , yx(_yx)
    , yy(_yy)
{}

RMat2::RMat2(const double angle)
    : xx(cos(angle))
    , xy(-sin(angle))
    , yx(sin(angle))
    , yy(cos(angle))
{}

// Methods -------------------------------------------------------------------//

// Operators -----------------------------------------------------------------//
bool RMat2::operator==(const RMat2& other) const
{
    return xx == other.xx
            && xy == other.yx
            && yx == other.yx
            && yy == other.yy;
}

RMat2 RMat2::operator*(const RMat2& other) const
{
    return RMat2(xx*other.xx + xy*other.yx, xx*other.xy + xy*other.yy,
                      yx*other.xx + yy*other.yx, yx*other.xy + yy*other.yy);
}

Vec2 RMat2::operator*(const Vec2& v) const
{
    return Vec2(xx*v.x + xy*v.y,
                     yx*v.x + yy*v.y);
}

TMat2 RMat2::operator*(const TMat2& other) const
{
    return TMat2(operator*(other.r),
                      operator*(other.t));
}


RMat2 RMat2::operator*(double scalar) const
{
    return RMat2(xx*scalar,xy*scalar,
                      yx*scalar,yy*scalar);
}

RMat2 RMat2::operator/(double scalar) const
{
    return RMat2(xx/scalar,xy/scalar,
                      yx/scalar,yy/scalar);
}

RMat2 RMat2::operator+(const RMat2 &other) const
{
    return RMat2(xx+other.xx,xy+other.xy,
                      yx+other.yx,yy+other.yy);
}

RMat2 RMat2::operator+(double scalar) const
{
    return RMat2(xx+scalar,xy+scalar,
                      yx+scalar,yy+scalar);
}

RMat2 RMat2::operator-(const RMat2 &other) const
{
    return RMat2(xx-other.xx,xy-other.xy,
                      yx-other.yx,yy-other.yy);
}

RMat2 RMat2::inverted() const
{
    return RMat2(xx,yx,xy,yy);
}

RMat2 RMat2::operator-(double scalar) const
{
    return RMat2(xx-scalar,xy-scalar,
                      yx-scalar,yy-scalar);
}

RMat2 RMat2::operator-() const
{
    return RMat2(-xx,-xy,-yx,-yy);
}

string RMat2::toStr() const
{
    const string str = "[" + to_string(xx) + "," + to_string(xy) + "]\n"
                     + "[" + to_string(yx) + "," + to_string(yy) + "]\n";
    return str;
}
