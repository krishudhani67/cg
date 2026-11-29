#include <GL/glut.h>

float angle = 0;

int vertex[8][3] = {
    {-1, -1, -1},
    { 1, -1, -1},
    { 1,  1, -1},
    {-1,  1, -1},
    {-1, -1,  1},
    { 1, -1,  1},
    { 1,  1,  1},
    {-1,  1,  1}
};

void face(int a, int b, int c, int d) {
    glBegin(GL_QUADS);
    glVertex3iv(vertex[a]);
    glVertex3iv(vertex[b]);
    glVertex3iv(vertex[c]);
    glVertex3iv(vertex[d]);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glRotatef(angle, 1, 1, 0);

    glColor3f(1, 0, 0);
    face(4, 5, 6, 7);

    glColor3f(0, 1, 0);
    face(1, 0, 3, 2);

    glColor3f(0, 0, 1);
    face(0, 4, 7, 3);

    glColor3f(1, 1, 0);
    face(5, 1, 2, 6);

    glColor3f(1, 0, 1);
    face(7, 6, 2, 3);

    glColor3f(0, 1, 1);
    face(0, 1, 5, 4);

    glutSwapBuffers();
}

void spin(int value) {
    angle += 1;
    if (angle >= 360)
        angle = 0;

    glutPostRedisplay();
    glutTimerFunc(16, spin, 0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Spinning Color Cube");

    glEnable(GL_DEPTH_TEST);
    glClearColor(1, 1, 1, 1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-2, 2, -2, 2, -2, 2);

    glutDisplayFunc(display);
    glutTimerFunc(16, spin, 0);
    glutMainLoop();
    return 0;
}
