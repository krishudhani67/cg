#include <GL/glut.h>

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    glBegin(GL_TRIANGLES);

    glColor3f(1.0f, 0.5f, 0.0f);
    glVertex2i(250, 250);
    glVertex2i(120, 360);
    glVertex2i(140, 250);

    glVertex2i(250, 250);
    glVertex2i(380, 360);
    glVertex2i(360, 250);

    glColor3f(1.0f, 0.7f, 0.2f);
    glVertex2i(250, 250);
    glVertex2i(155, 235);
    glVertex2i(185, 155);

    glVertex2i(250, 250);
    glVertex2i(345, 235);
    glVertex2i(315, 155);

    glEnd();

    glColor3f(0, 0, 0);
    glRecti(244, 190, 256, 310);

    glBegin(GL_LINES);
    glVertex2i(250, 310);
    glVertex2i(230, 340);

    glVertex2i(250, 310);
    glVertex2i(270, 340);
    glEnd();

    glFlush();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Butterfly");

    glClearColor(1, 1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);

    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
