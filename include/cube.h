#pragma once

#include "square.h"
#include <GLFW/glfw3.h>
#include <vector>
class Cube{
public: 
    Cube(float size,float x,float y,float z);
    void setPosition(float x,float y,float z);
    void resize(float size);
    
    void drawLine(Square *a, Square *b);
    void draw();

    float getX() {return m_x;};
    float getY() {return m_y;};
    float getZ() {return m_z;};

    std::vector<Square *>* getEdgePoints() {return points;};

    void resetSize();
private:

    float m_size;
    float m_x;
    float m_y;
    float m_z;

    Square *p1;
    Square *p2;
    Square *p3;
    Square *p4;
    Square *p5;
    Square *p6;
    Square *p7;
    Square *p8;

    std::vector<Square *> *points;


};
