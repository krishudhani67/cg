#include <iostream>
#include <GL/glut.h>

using namespace std;

float angle = 0;

// Draw cube
void cube()
{
    glBegin(GL_QUADS);

    // Front face - Red
    glColor3f(1, 0, 0);

    glVertex3f(-1, -1, 1);
    glVertex3f(1, -1, 1);
    glVertex3f(1, 1, 1);
    glVertex3f(-1, 1, 1);

    // Back face - Green
    glColor3f(0, 1, 0);

    glVertex3f(-1, -1, -1);
    glVertex3f(1, -1, -1);
    glVertex3f(1, 1, -1);
    glVertex3f(-1, 1, -1);

    // Top face - Blue
    glColor3f(0, 0, 1);

    glVertex3f(-1, 1, -1);
    glVertex3f(1, 1, -1);
    glVertex3f(1, 1, 1);
    glVertex3f(-1, 1, 1);

    // Bottom face - Yellow
    glColor3f(1, 1, 0);

    glVertex3f(-1, -1, -1);
    glVertex3f(1, -1, -1);
    glVertex3f(1, -1, 1);
    glVertex3f(-1, -1, 1);

    // Right face - Magenta
    glColor3f(1, 0, 1);

    glVertex3f(1, -1, -1);
    glVertex3f(1, 1, -1);
    glVertex3f(1, 1, 1);
    glVertex3f(1, -1, 1);

    // Left face - Cyan
    glColor3f(0, 1, 1);

    glVertex3f(-1, -1, -1);
    glVertex3f(-1, 1, -1);
    glVertex3f(-1, 1, 1);
    glVertex3f(-1, -1, 1);

    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT);

    glLoadIdentity();

    glTranslatef(0, 0, -6);

    glRotatef(angle, 1, 1, 0);

    cube();

    glutSwapBuffers();
}

// Animation function
void timer(int value)
{
    angle = angle + 1;

    if(angle >= 360)
    {
        angle = 0;
    }

    glutPostRedisplay();

    glutTimerFunc(16, timer, 0);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE |
                        GLUT_RGB |
                        GLUT_DEPTH);

    glutInitWindowSize(500, 500);
    glutCreateWindow("Spinning Colour Cube");

    glClearColor(0, 0, 0, 1);

    glEnable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(45, 1, 1, 100);

    glMatrixMode(GL_MODELVIEW);

    glutDisplayFunc(display);

    glutTimerFunc(0, timer, 0);

    glutMainLoop();

    return 0;
}
