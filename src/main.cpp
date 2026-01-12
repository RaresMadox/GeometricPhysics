#include <GLFW/glfw3.h>
#include <iostream>
#include "Square.h"
#include <chrono>
#include <thread>
#include <math.h>
#include "geometry.h"
#include "cube.h"

const float FPS = 60;
float angle = 0;
float speed = 2.0f;     // Rotation speed in radians per second
float camera_dz;
bool _pause = false;
bool _spaceWasPressed = false;



void drawGrid(int slices) {
    glBegin(GL_LINES);
    glColor3f(0.3f, 0.3f, 0.3f);
    for (int i = 0; i <= slices; i++) {
        float coord = -1.0f + (float)i * 2.0f / slices;
        glVertex2f(coord, -1.0f); glVertex2f(coord, 1.0f);
        glVertex2f(-1.0f, coord); glVertex2f(1.0f, coord);
    }
    glEnd();
}

void drawLine(Square *a, Square *b) {
    glLineWidth(1.0f); // Set thickness
    glBegin(GL_LINES);
    // Use the coordinates after they have been projected
    glVertex2f(a->getX(), a->getY());
    glVertex2f(b->getX(), b->getY());
    glEnd();
}

void translateZ(Square *sq, float d) {
    sq->resetPosition(sq->getX(), sq->getY(), sq->getZ() + d);
}

void projection(Square *sq) {
    float z = sq->getZ();
    if (z > 0.1f) {
        sq->resetPosition(sq->getX() / z, sq->getY() / z, z);
    }
}

int main() {
    if (!glfwInit()) return -1;
    GLFWwindow* window = glfwCreateWindow(800, 800, "XY Orbit (Z-Axis Rotation)", NULL, NULL);
    glfwMakeContextCurrent(window);

    // Initial square
    

    Cube *cube = new Cube(0.9f,0.0f,0.0f,0.0f);
    Cube *cube2 = new Cube(0.2f,0.0f,0.0f,0.0f);
    Geometry *geometry = new Geometry();
    camera_dz = geometry->getCamera_dz();
    while (!glfwWindowShouldClose(window)) {
        // BACKGROUND #101010
        glClearColor(0.06f, 0.06f, 0.06f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        drawGrid(2);

        glfwSetWindowUserPointer(window, geometry); 

        glfwSetScrollCallback(window, [](GLFWwindow* w, double x, double y) {
    
        Geometry* geom = static_cast<Geometry*>(glfwGetWindowUserPointer(w));
    
            if((geom->getCamera_dz()+(float)y * 0.2f) < 0.7f ) return;
            geom->setCamera_dz(geom->getCamera_dz()+(float)y * 0.2f) ;
            printf("New Camera Z: %f\n", geom->getCamera_dz()); // See if it changes in terminal
        });

        bool _spaceIsDown = (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS);
       
         if (_spaceIsDown && !_spaceWasPressed) {
        _pause = !_pause;
        }

             // 3. Update the tracking variable for the next frame
        _spaceWasPressed = _spaceIsDown;
        if(!_pause)
        {
        float dt = 1.0f / FPS;
        angle += speed * dt;      

        geometry->rotate(cube);
        cube->draw();
        geometry->rotate(cube2);
        cube2->draw();
        geometry->connectedCubes(cube,cube2);
        } else {
        geometry->connectedCubes(cube,cube2);
        geometry->cubeUpdate(cube);
        geometry->cubeUpdate(cube2);
        cube->draw();
        cube2->draw();
        }
        
        glfwSwapBuffers(window);
        glfwPollEvents();
        std::this_thread::sleep_for(std::chrono::milliseconds((int)(1000 / FPS)));
    }


    glfwTerminate();
    return 0;
}