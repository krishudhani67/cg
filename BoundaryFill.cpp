#include <iostream>
#include <GL/glut.h>
using namespace std;

// Compare two colours
bool sameColor(float c1[], float c2[])
{
    return c1[0] == c2[0] &&
           c1[1] == c2[1] &&
           c1[2] == c2[2];
}

// Colour a pixel
void setPixel(int x, int y, float color[])
{
    glColor3fv(color);

    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

// Boundary Fill Algorithm
void boundaryFill(int x, int y, float boundaryColor[], float fillColor[])
{
    if(x < 0 || x >= 500 || y < 0 || y >= 500)
        return;

    float pixel[3];

    glReadPixels(x, y, 1, 1, GL_RGB, GL_FLOAT, pixel);

    if(!sameColor(pixel, boundaryColor) &&
       !sameColor(pixel, fillColor))
    {
        setPixel(x, y, fillColor);

        boundaryFill(x+1, y, boundaryColor, fillColor);
        boundaryFill(x-1, y, boundaryColor, fillColor);
        boundaryFill(x, y+1, boundaryColor, fillColor);
        boundaryFill(x, y-1, boundaryColor, fillColor);
    }
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glPointSize(1);

    // Draw white polygon boundary
    glColor3f(1, 1, 1);

    glBegin(GL_LINE_LOOP);

    glVertex2i(200, 200);
    glVertex2i(250, 200);
    glVertex2i(250, 240);
    glVertex2i(225, 260);
    glVertex2i(200, 240);

    glEnd();
    glFlush();

    float boundaryColor[] = {1, 1, 1};
    float fillColor[] = {0, 1, 0};

    // Seed point inside polygon
    boundaryFill(225, 225, boundaryColor, fillColor);

    glFlush();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Boundary Fill Polygon");

    glClearColor(0, 0, 0, 1);
    gluOrtho2D(0, 500, 0, 500);

    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
