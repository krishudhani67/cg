#include <GL/glut.h>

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

void midpoint(int xc, int yc, int r) {
    int x = 0, y = r;
    int p = 1 - r;

    while (x <= y) {
        circlePoints(xc, yc, x, y);

        if (p < 0) {
            p = p + 2 * x + 3;
        }
        else {
            p = p + 2 * (x - y) + 5;
            y--;
        }
        x++;
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    glPointSize(2);
    glBegin(GL_POINTS);

    glColor3f(0, 0.6f, 0);
    for (int x = 100; x <= 300; x += 50) {
        midpoint(x, 250, 25);
    }

    glColor3f(1, 0.5f, 0);
    midpoint(350, 250, 25);
    glEnd();

    glColor3f(0, 0, 0);
    glPointSize(4);
    glBegin(GL_POINTS);
    glVertex2i(343, 255);
    glVertex2i(357, 255);
    glEnd();

    glBegin(GL_LINES);
    glVertex2i(340, 273);
    glVertex2i(330, 290);
    glVertex2i(360, 273);
    glVertex2i(370, 290);

    for (int x = 100; x <= 300; x += 50) {
        glVertex2i(x, 225);
        glVertex2i(x - 8, 212);
    }
    glEnd();

    glFlush();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Midpoint Caterpillar");

    glClearColor(1, 1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);

    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
