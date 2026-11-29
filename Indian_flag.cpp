#include <GL/glut.h>
#include <cmath>

void circlePoints(int xc, int yc, int x, int y) {
    glVertex2i(xc + x, yc + y);
    glVertex2i(xc - x, yc + y);
    glVertex2i(xc + x, yc - y);
    glVertex2i(xc - x, yc - y);

    glVertex2i(xc + y, yc + x);
    glVertex2i(xc - y, yc + x);
    glVertex2i(xc + y, yc - x);
    glVertex2i(xc - y, yc - x);
}

void midpointCircle(int xc, int yc, int r) {
    int x = 0;
    int y = r;
    int p = 1 - r;

    glBegin(GL_POINTS);
    while (x <= y) {
        circlePoints(xc, yc, x, y);
        x++;

        if (p < 0) {
            p = p + 2 * x + 1;
        }
        else {
            y--;
            p = p + 2 * (x - y) + 1;
        }
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(1.0f, 0.6f, 0.2f);
    glRecti(75, 250, 525, 350);

    glColor3f(1, 1, 1);
    glRecti(75, 150, 525, 250);

    glColor3f(0.07f, 0.53f, 0.03f);
    glRecti(75, 50, 525, 150);

    int xc = 300, yc = 200, r = 45;
    glColor3f(0, 0, 0.5f);
    midpointCircle(xc, yc, r);

    glBegin(GL_LINES);
    for (int degree = 0; degree < 360; degree += 15) {
        float angle = degree * 3.14159f / 180;
        glVertex2i(xc, yc);
        glVertex2f(xc + r * std::cos(angle), yc + r * std::sin(angle));
    }
    glEnd();

    glFlush();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(600, 400);
    glutCreateWindow("Indian Flag");

    glClearColor(0.85f, 0.85f, 0.85f, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 600, 0, 400);

    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
