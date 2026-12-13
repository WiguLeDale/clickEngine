//---------------------
#include "TMat2.h"
//---------------------

// engine
#include "Torsor2.h"

// namespaces used
using namespace engmath;

// Constructors --------------------------------------------------------------//
TMat2::TMat2(const RMat2& mat, const Vec2& tr)
    : r(mat)
    , t(tr)
{}

TMat2::TMat2(const Vec2& tr)
    : t(tr)
{}

TMat2::TMat2(const RMat2& rm)
    : r(rm)
{}


// Methods -------------------------------------------------------------------//
TMat2 TMat2::operator*(const TMat2& other) const
{
    return TMat2(r*other.r, r*other.t+t);
}

bool TMat2::operator==(const TMat2& other) const
{
    // TODO : FIX FLOATING POINT EQUALITY
    return r == other.r
            && t == other.t;
}

Vec2 TMat2::operator*(const Vec2& v) const
{
    return Vec2(r*v + t);
}

Torsor2 TMat2::operator*(const Torsor2& torsor) const
{
    // TODO : WRONG
    return Torsor2(r * torsor.v1,
                     r * torsor.v2);
}

TMat2 TMat2::inverted() const
{
    return TMat2(r.inverted(),-r.inverted()*t);
}
