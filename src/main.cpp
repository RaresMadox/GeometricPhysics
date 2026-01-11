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
float camera_dz = 1.5f; // Distance from the camera (depth)

// The original 3D "Model" position
// Setting startX to 0.4 defines the radius of the circle
float startX = 0.4f;
float startY = 0.4f;
float startZ = 0.0f;

void rotate_xy(Square *sq, float px, float py, float theta) {
    float x = sq->getX();
    float y = sq->getY();
    float z = sq->getZ();

    float c = cos(theta);
    float s = sin(theta);

    // XY Rotation Formula around pivot (px, py)
    float newX = (x - px) * c - (y - py) * s + px;
    float newY = (x - px) * s + (y - py) * c + py;

    sq->resetPosition(newX, newY, z);
}

void rotate_xz(Square *sq, float px, float pz, float theta) {
    float x = sq->getX();
    float y = sq->getY();
    float z = sq->getZ();

    float c = cos(theta);
    float s = sin(theta);

    // XY Rotation Formula around pivot (px, py)
    float newX = (x - px) * c - (z - pz) * s + px;
    float newY = (x - px) * s + (z - pz) * c + pz;

    sq->resetPosition(newX, y, newY);
}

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
    auto square1 = new Square(0.01, startX, startY, startZ);
    auto square2 = new Square(0.01, -startX, -startY, startZ);
    auto square3 = new Square(0.01, startX, -startY, startZ);
    auto square4 = new Square(0.01, -startX, startY, startZ);


    auto square1_1 = new Square(0.01, startX, startY, 0.8f+startZ);
    auto square2_1 = new Square(0.01, -startX, -startY, 0.8f+startZ);
    auto square3_1 = new Square(0.01, startX, -startY, 0.8f+startZ);
    auto square4_1 = new Square(0.01, -startX, startY, 0.8f+startZ);

    Cube *cube = new Cube(0.9f,0.0f,0.0f,0.0f);
    Cube *cube2 = new Cube(0.2f,0.0f,0.0f,0.0f);
    Geometry *geometry = new Geometry();

    while (!glfwWindowShouldClose(window)) {
        // BACKGROUND #101010
        glClearColor(0.06f, 0.06f, 0.06f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        drawGrid(2);
        float dt = 1.0f / FPS;
        angle += speed * dt;
        // geometry->rotate_xz(cube);
        // geometry->translateZ(cube,camera_dz);
        // geometry->projection(cube);

        geometry->rotate(cube);
        cube->draw();
        geometry->rotate(cube2);
        cube2->draw();
        geometry->connectedCubes(cube,cube2);


        glfwSwapBuffers(window);
        glfwPollEvents();
        std::this_thread::sleep_for(std::chrono::milliseconds((int)(1000 / FPS)));
    }

    delete square1;
    delete square2;
    glfwTerminate();
    return 0;
}