#include <GL/glut.h>

void upperPoints(int xc, int yc, int x, int y) {
    glVertex2i(xc + x, yc + y);
    glVertex2i(xc - x, yc + y);
    glVertex2i(xc + y, yc + x);
    glVertex2i(xc - y, yc + x);
}

void midpoint(int xc, int yc, int r) {
    int x = 0, y = r;
    int p = 1 - r;

    while (x <= y) {
        upperPoints(xc, yc, x, y);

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

void band(int radius) {
    for (int i = 0; i < 10; i++) {
        midpoint(250, 150, radius - i);
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glBegin(GL_POINTS);

    glColor3f(1, 0, 0);
    band(200);

    glColor3f(1, 0.5f, 0);
    band(190);

    glColor3f(1, 1, 0);
    band(180);

    glColor3f(0, 0.7f, 0);
    band(170);

    glColor3f(0, 0, 1);
    band(160);

    glColor3f(0.3f, 0, 0.5f);
    band(150);

    glColor3f(0.6f, 0.2f, 0.8f);
    band(140);

    glEnd();
    glFlush();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Midpoint Rainbow");

    glClearColor(1, 1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);

    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
