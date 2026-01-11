#include "cube.h"

Cube::Cube(float size,float x,float y,float z)
: m_size(size),m_x(x),m_y(y),m_z(z)
{   
    points = new std::vector<Square *>();
    p1 = new Square(0.02,m_x + m_size/2,m_y + m_size/2,m_z+m_size/2 );
    p2 = new Square(0.02,m_x - m_size/2,m_y + m_size/2,m_z+m_size/2 );
    p3 = new Square(0.02,m_x + m_size/2,m_y - m_size/2,m_z+m_size/2 );
    p4 = new Square(0.02,m_x - m_size/2,m_y - m_size/2,m_z+m_size/2 );

    p5 = new Square(0.02,m_x + m_size/2,m_y + m_size/2,m_z-m_size/2 );
    p6 = new Square(0.02,m_x - m_size/2,m_y + m_size/2,m_z-m_size/2 );
    p7 = new Square(0.02,m_x + m_size/2,m_y - m_size/2,m_z-m_size/2 );
    p8 = new Square(0.02,m_x - m_size/2,m_y - m_size/2,m_z-m_size/2 );

     points->push_back(p1);
      points->push_back(p2);
       points->push_back(p3);
        points->push_back(p4);
         points->push_back(p5);
          points->push_back(p6);
           points->push_back(p7);
            points->push_back(p8);

}

void Cube::resetSize()
{
    p1 ->resetPosition(m_x + m_size/2,m_y + m_size/2,m_z+m_size/2 );
    p2 ->resetPosition(m_x - m_size/2,m_y + m_size/2,m_z+m_size/2 );
    p3 ->resetPosition(m_x + m_size/2,m_y - m_size/2,m_z+m_size/2 );
    p4 ->resetPosition(m_x - m_size/2,m_y - m_size/2,m_z+m_size/2 );

    p5 ->resetPosition(m_x + m_size/2,m_y + m_size/2,m_z-m_size/2 );
    p6 ->resetPosition(m_x - m_size/2,m_y + m_size/2,m_z-m_size/2 );
    p7 ->resetPosition(m_x + m_size/2,m_y - m_size/2,m_z-m_size/2 );
    p8 ->resetPosition(m_x - m_size/2,m_y - m_size/2,m_z-m_size/2 );
}

void Cube::drawLine(Square *a, Square *b) {
    glLineWidth(1.0f); // Set thickness
    glBegin(GL_LINES);
    // Use the coordinates after they have been projected
    glVertex2f(a->getX(), a->getY());
    glVertex2f(b->getX(), b->getY());
    glEnd();
}

void Cube::draw()
{   

    drawLine(p1,p2);
    drawLine(p1,p3);
    drawLine(p4,p2);
    drawLine(p4,p3);

    drawLine(p1,p5);
    drawLine(p2,p6);
    drawLine(p3,p7);
    drawLine(p4,p8);

    drawLine(p5,p6);
    drawLine(p5,p7);
    drawLine(p8,p6);
    drawLine(p8,p7);

    p1->draw();
    p2->draw();
    p3->draw();
    p4->draw();
    p5->draw();
    p6->draw();
    p7->draw();
    p8->draw();
    
}

void Cube::setPosition(float x,float y,float z)
{
    m_x = x;
    m_y = y;
    m_z = z;
}

void Cube::resize(float size)
{
    m_size = size;
}