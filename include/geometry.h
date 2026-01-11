#pragma once



#include "Cube.h"

class Geometry{

public:

    void  rotate_xy(Cube *c);
    void  rotate_xz(Cube *c);    
    void  translateZ(Cube *c,float d);
    void  projection(Cube *c);
    void  connectedCubes(Cube *cubeA, Cube *cubeB);

    void  rotate(Cube *c);
private:
    float angle = 0;
    float speed = 0.5f; 
    const float camera_dz = 1.5f;
    float dt = 0.016666666f;
};