#include "Square.h"
#include <chrono>
#include <thread>
Square::Square(float size,float x,float y,float z)
:m_size(size),m_x(x),m_y(y),m_z(z){};

void Square::draw() {
    glBegin(GL_QUADS);
        glColor3f(1.0f, 0.5f, 0.2f); // Orange
        glVertex2f(m_x - m_size, m_y - m_size);
        glVertex2f(m_x + m_size, m_y - m_size);
        glVertex2f(m_x + m_size, m_y + m_size);
        glVertex2f(m_x - m_size, m_y + m_size);
    glEnd();
}

void Square::setPosition(float x,float y,float z)
{   

    if(y < 0.01 )
         m_y = 0;
    if(x < 0.01 )
         m_x = 0;
    m_x = x/z;
    m_y = y/z;
    
    
}

void Square::resetPosition(float x,float y,float z)
{
    m_x = x;
    m_y = y;
    m_z = z;
}

