#include "geometry.h"
#include <math.h>
#include <ranges>
void Geometry::translateZ(Cube *c,float d)
{
    for(auto pt : *c->getEdgePoints())
        pt->resetPosition(pt->getX(), pt->getY(), pt->getZ() + d);
}


void Geometry::rotate_xy(Cube *cube)
{
    angle += speed * dt;
    for(auto pt : *cube->getEdgePoints())
    {
        float x = pt->getX();
    float y = pt->getY();
    float z = pt->getZ();

    float c = cos(angle);
    float s = sin(angle);

    // XY Rotation Formula around pivot (px, py)
    float newX = (x - cube->getX()) * c - ( y - cube->getY()) * s + cube->getX();
    float newY = (x - cube->getX()) * s + ( y - cube->getY()) * c + cube->getY();

    pt->resetPosition(newX, newY, z);
    }

}


void Geometry::rotate_xz(Cube *cube,bool _run)
{   
    if(_run)
        angle += speed * dt;
    else
        angle += 0;
    for(auto pt : *cube->getEdgePoints())
    {
    

    float x = pt->getX();
    float y = pt->getY();
    float z = pt->getZ();

    float c = cos(angle);
    float s = sin(angle);

    // XY Rotation Formula around pivot (px, py)
    float newX = (x - cube->getX()) * c - (z - cube->getZ()) * s + cube->getX();
    float newZ = (x - cube->getX()) * s + (z - cube->getZ()) * c + cube->getZ();

    pt->resetPosition(newX, y, newZ);
    }

}

void Geometry::projection(Cube *c)
{
    for(auto pt: *c->getEdgePoints())
    {
        float z = pt->getZ();
        if (z > 0.1f) {
        pt->resetPosition(pt->getX() / z, pt->getY() / z, z);
    }
    }
}

void Geometry::rotate(Cube *c)
{   
    c->resetSize();
    rotate_xz(c,true);
    translateZ(c,camera_dz);
    projection(c);
}


void Geometry::connectedCubes(Cube *cubeA, Cube *cubeB)
{

    for(auto const& [pt1,pt2]:std::views::zip(*cubeA->getEdgePoints(),*cubeB->getEdgePoints()))
    {

        cubeA->drawLine(pt1,pt2);

    }


}

void Geometry::cubeUpdate(Cube *cube)
{   
    cube->resetSize();
    rotate_xz(cube,false);
    translateZ(cube,camera_dz);
    projection(cube);
}
