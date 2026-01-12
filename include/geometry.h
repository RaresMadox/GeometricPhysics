#pragma once



#include "Cube.h"

class Geometry{

public:

    void  rotate_xy(Cube *c);
    void  rotate_xz(Cube *c,bool _run);    
    void  translateZ(Cube *c,float d);
    void  projection(Cube *c);
    void  connectedCubes(Cube *cubeA, Cube *cubeB);
    void  rotate(Cube *c);

    float getCamera_dz() { return camera_dz;};
    void  setCamera_dz(float value){camera_dz = value;};

    void cubeUpdate(Cube *cube);
private:
    float angle = 0;
    float speed = 0.5f; 
    float camera_dz = 1.5f;
    float dt = 0.016666666f;
};