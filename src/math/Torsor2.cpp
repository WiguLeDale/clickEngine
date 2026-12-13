//--------------------
#include "Torsor2.h"
//--------------------


// namespaces used
using namespace engmath;
using namespace std;


// Constructor ---------------------------------------------------------------//
engmath::Torsor2::Torsor2(const Vec2& _v1, const Vec2& _v2)
    : v1(_v1)
    , v2(_v2)
{}

// Methods -------------------------------------------------------------------//
void engmath::Torsor2::swap()
{
    const Vec2 tmp = v1;
    v2 = v1;
    v1 = tmp;
}

void Torsor2::operator=(const Torsor2& other)
{
    v1 = other.v1;
    v2 = other.v2;
}
