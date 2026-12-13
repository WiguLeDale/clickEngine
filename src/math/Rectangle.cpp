//--------------------
#include "Rectangle.h"
//--------------------

// Engine
#include "Vec2.h"
#include <cmath>

// namesapce used
using namespace engmath;

// Constructor -----------------------------------------------------------------
Rectangle::Rectangle(double x,
                     double y,
                     double halfWidth,
                     double halfHeight)
    : m_x(x)
    , m_y(y)
    , m_halfWidth(halfWidth)
    , m_halfHeight(halfHeight)
{}

Rectangle::Rectangle(Vec2 origin,
                     double halfWidth,
                     double halfHeight)
    : m_x(origin.x)
    , m_y(origin.y)
    , m_halfWidth(halfWidth)
    , m_halfHeight(halfHeight)
{}

// Methods ---------------------------------------------------------------
bool Rectangle::isInside(const Vec2& point) const
{
    // Strict comparisons: a point lying on an edge is not inside.
    return point.x > left() && point.x < right()
        && point.y > bottom() && point.y < top();
}

bool Rectangle::intersects(const Rectangle& other) const
{
    return (fabs(m_x - other.m_x) < (m_halfWidth + other.m_halfWidth))
           && (fabs(m_y - other.m_y) < (m_halfHeight + other.m_halfHeight));


    // return !(right() < other.left()
    //          || left() > other. right()
    //          || top() > other.bottom()
    //          || bottom() < other.top() );
}

bool Rectangle::canContain(const Rectangle& other) const
{
    return (other.left() >= left()
            && other.right() <= right()
            && other.top() <= top()
            && other.bottom() >= bottom() );
}

void Rectangle::combine(const Rectangle& other)
{
    // For this combination, this rectangle is the "reference rectangle" so the
    // center stays at this rectangle's center
    double thisHalfTop = m_y + m_halfHeight;
    double otherHalfTop = other.m_y + other.m_halfHeight;
    double thisHalfRight = m_x + m_halfWidth;
    double otherHalfRight = other.m_x + other.m_halfWidth;
    double thisHalfBottom = m_y - m_halfHeight;
    double otherHalfBottom = other.m_y - other.m_halfHeight;
    double thisHalfLeft = m_x - m_halfWidth;
    double otherHalfLeft = other.m_x - other.m_halfWidth;

    double maxTop = std::max(thisHalfTop,otherHalfTop );
    double maxRight = std::max(thisHalfRight,otherHalfRight);
    double minBottom = std::min(thisHalfBottom,otherHalfBottom);
    double minLeft = std::min(thisHalfLeft,otherHalfLeft);

    m_x = (maxRight + minLeft) * 0.5;
    m_y = (maxTop + minBottom) * 0.5;

    m_halfHeight = (maxTop - minBottom) * 0.5;
    m_halfWidth = (maxRight - minLeft) * 0.5;
}

double Rectangle::left() const
{
    return m_x - m_halfWidth;
}

double Rectangle::right() const
{
    return m_x + m_halfWidth;
}

double Rectangle::top() const
{
    return m_y + m_halfHeight;
}

double Rectangle::bottom() const
{
    return m_y - m_halfHeight;
}

double& Rectangle::centerX()
{
    return m_x;
}

double& Rectangle::centerY()
{
    return m_y;
}

double Rectangle::centerX() const
{
    return m_x;
}

double Rectangle::centerY() const
{
    return m_y;
}

double Rectangle::width() const
{
    return m_halfWidth*2.0;
}

double Rectangle::height() const
{
    return m_halfHeight*2.0;
}

double Rectangle::halfWidth() const
{
    return m_halfWidth;
}

void Rectangle::setHalfWidth(double newHalfWidth)
{
    m_halfWidth = newHalfWidth;
}

double Rectangle::halfHeight() const
{
    return m_halfHeight;
}

void Rectangle::setHalfHeight(double newHalfHeight)
{
    m_halfHeight = newHalfHeight;
}

bool Rectangle::operator==(const Rectangle& other)
{
    return (m_x == other.m_x
            && m_y == other.m_y
            && m_halfWidth == other.m_halfWidth
            && m_halfHeight == other.m_halfHeight);
}

bool Rectangle::operator!=(const Rectangle& other)
{
    return (m_x != other.m_x
            || m_y != other.m_y
            || m_halfWidth != other.m_halfWidth
            || m_halfHeight != other.m_halfHeight);
}
