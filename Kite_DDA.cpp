#include <GL/glut.h>
#include <algorithm>
#include <cmath>
using namespace std;

void DDA(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = max(abs(dx), abs(dy));

    if (steps == 0) {
        glVertex2i(x1, y1);
        return;
    }

    float x = x1, y = y1;
    float xinc = (float)dx / steps;
    float yinc = (float)dy / steps;

    for (int i = 0; i <= steps; i++) {
        glVertex2i(round(x), round(y));
        x += xinc;
        y += yinc;
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glBegin(GL_POINTS);

    glColor3f(1, 0, 0);
    DDA(250, 400, 350, 300);
    DDA(350, 300, 250, 150);
    DDA(250, 150, 150, 300);
    DDA(150, 300, 250, 400);

    glColor3f(0, 0, 0);
    DDA(250, 400, 250, 150);
    DDA(150, 300, 350, 300);
    DDA(250, 150, 200, 50);

    glEnd();
    glFlush();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("DDA Kite");

    glClearColor(1, 1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);

    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
