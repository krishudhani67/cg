#include <GL/glut.h>
#include <cmath>
#include <algorithm>
using namespace std;

void bresenham(int x1, int y1, int x2, int y2)
{
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx, sy;

    if (x2 > x1)
        sx = 1;
    else
        sx = -1;

    if (y2 > y1)
        sy = 1;
    else
        sy = -1;

    int x = x1, y = y1;

    if (dx >= dy)
    {
        int p = 2 * dy - dx;

        for (int i = 0; i <= dx; i++)
        {
            glVertex2i(x, y);

            if (p >= 0)
            {
                y += sy;
                p -= 2 * dx;
            }

            x += sx;
            p += 2 * dy;
        }
    }
    else
    {
        int p = 2 * dx - dy;

        for (int i = 0; i <= dy; i++)
        {
            glVertex2i(x, y);

            if (p >= 0)
            {
                x += sx;
                p -= 2 * dy;
            }

            y += sy;
            p += 2 * dx;
        }
    }
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1, 0, 0);

    glBegin(GL_POINTS);
        bresenham(100, 100, 400, 100);
    glEnd();

    glFlush();
}

void init()
{
    glClearColor(1, 1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Bresenham Line");

    init();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
