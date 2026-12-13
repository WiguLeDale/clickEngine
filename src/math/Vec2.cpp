//--------------------
#include "Vec2.h"
//--------------------

// stl
#include <math.h>
#include <iostream>

// lib
#include "MathConstants.h"

// namesapces used
using namespace engmath;

// Constructors --------------------------------------------------------------//
Vec2::Vec2(double _x, double _y)
    : x(_x)
    , y(_y)
{}

Vec2::Vec2(double scalar)
    : x(scalar)
    , y(scalar)
{}


// Methods -------------------------------------------------------------------//
void Vec2::normalize()
{
    x/=this->norm();
    y/=this->norm();
}

Vec2 Vec2::normalized() const
{
    return Vec2(x/norm(),y/norm());
}

double Vec2::squaredNorm() const
{
    return x*x + y*y;
}

double Vec2::norm() const
{
    return sqrt(squaredNorm());
}

Vec2 Vec2::opposite() const
{
    return Vec2(-x,-y);
}

void Vec2::makeOpposite()
{
    x = -x;
    y = -y;
}

double Vec2::dot(const Vec2 &other) const
{
    return x*other.x + y*other.y;
}

double Vec2::cross(const Vec2& other) const
{
    return x * other.y - y * other.x;
}

double Vec2::angle(const Vec2 &other) const
{
    // TODO : dans le cas ou les deux vecteurs sont opposés il faut implémenter
    // qqch pour dire qu'on tourne toujours dan sle sens horaire.
    double angle = atan2(other.y,other.x) - atan2(y,x);

    if(angle > PI)
        return angle - 2*PI;
    else if(angle < -PI)
        return angle + 2*PI;

    return angle;
}

double Vec2::pseudoCrossProduct(const Vec2 &other) const
{
    return (x*other.y) - (y*other.x);
}

bool Vec2::operator==(const Vec2& other) const
{
    return x == other.x
           && y == other.y;
}

Vec2 Vec2::distance(const Vec2& other) const
{
    return Vec2(other.x-x,other.y-y);
}

// Operators -----------------------------------------------------------------//
Vec2 Vec2::operator*(const Vec2 &other) const
{
    return Vec2(x*other.x,y*other.y);
}

Vec2 Vec2::operator*(double scalar) const
{
    return Vec2(x*scalar,y*scalar);
}

Vec2 Vec2::operator/(double scalar) const
{
    return Vec2(x/scalar,y/scalar);
}

Vec2 Vec2::operator+(const Vec2 &other) const
{
    return Vec2(x+other.x,y+other.y);
}

Vec2 Vec2::operator+(double scalar) const
{
    return Vec2(x+scalar,y+scalar);
}

Vec2 Vec2::operator-(const Vec2 &other) const
{
    return Vec2(x-other.x,y-other.y);
}

Vec2 Vec2::operator-(double scalar) const
{
    return Vec2(x-scalar,y-scalar);
}

Vec2 Vec2::operator-() const
{
    return Vec2(-x,-y);
}

std::string Vec2::toStr(size_t spaces)
{
    std::string str;
    str += "(";
    str += std::to_string(x);
    str += ", ";
    str += std::to_string(y);

    return str;
}
