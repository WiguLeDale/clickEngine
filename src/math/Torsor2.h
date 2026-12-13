#ifndef GTORSOR2D_H
#define GTORSOR2D_H

#include "Vec2.h"

namespace engmath{

class Torsor2 {
public:
    Vec2 v1;
    Vec2 v2;

    // Constructor
    Torsor2(const Vec2& _v1=Vec2(),const Vec2& _v2=Vec2());


    // Methods
    void swap();

    // operators
    void operator=(const Torsor2& other);
};

}   // engmath

#endif // GTORSOR2D_H
