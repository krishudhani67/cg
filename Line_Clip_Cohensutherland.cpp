#include <GL/glut.h>

const float xmin = -0.5f, xmax = 0.5f;
const float ymin = -0.5f, ymax = 0.5f;

int regionCode(float x, float y) {
    int code = 0;

    if (x < xmin) code = code + 1;
    if (x > xmax) code = code + 2;
    if (y < ymin) code = code + 4;
    if (y > ymax) code = code + 8;

    return code;
}

void drawLine(float x1, float y1, float x2, float y2) {
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
}

void clipLine(float x1, float y1, float x2, float y2) {
    while (true) {
        int code1 = regionCode(x1, y1);
        int code2 = regionCode(x2, y2);

        if (code1 == 0 && code2 == 0) {
            drawLine(x1, y1, x2, y2);
            return;
        }

        if (x1 < xmin && x2 < xmin) return;
        if (x1 > xmax && x2 > xmax) return;
        if (y1 < ymin && y2 < ymin) return;
        if (y1 > ymax && y2 > ymax) return;

        float x = x1;
        float y = y1;

        if (code1 == 0) {
            x = x2;
            y = y2;
        }

        float dx = x2 - x1;
        float dy = y2 - y1;

        if (y > ymax) {
            y = ymax;
            x = x1 + dx * (y - y1) / dy;
        }
        else if (y < ymin) {
            y = ymin;
            x = x1 + dx * (y - y1) / dy;
        }
        else if (x > xmax) {
            x = xmax;
            y = y1 + dy * (x - x1) / dx;
        }
        else {
            x = xmin;
            y = y1 + dy * (x - x1) / dx;
        }

        if (code1 != 0) {
            x1 = x;
            y1 = y;
        }
        else {
            x2 = x;
            y2 = y;
        }
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(0, 0, 0);
    glBegin(GL_LINE_LOOP);
    glVertex2f(xmin, ymin);
    glVertex2f(xmax, ymin);
    glVertex2f(xmax, ymax);
    glVertex2f(xmin, ymax);
    glEnd();

    float x1 = -0.8f, y1 = -0.9f;
    float x2 =  0.9f, y2 =  0.4f;

    glColor3f(0.6f, 0.6f, 0.6f);
    drawLine(x1, y1, x2, y2);

    glColor3f(1, 0, 0);
    clipLine(x1, y1, x2, y2);

    glFlush();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Cohen-Sutherland Line Clipping");

    glClearColor(1, 1, 1, 1);
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
