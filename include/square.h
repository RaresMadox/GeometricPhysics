#pragma once
#include <GLFW/glfw3.h>

class Square{
public:
    Square(float size,float x,float y,float z);
    void draw();
    void setPosition(float x,float y,float z);
    //void rotatePoint(int theta);
    void resetPosition(float x,float y,float z);
   
    float getX() {return m_x;};
    float getY() {return m_y;};
    float getZ() {return m_z;};
private:
    float m_size;
    float m_x;
    float m_y;
    float m_z;
};