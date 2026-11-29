#include <GL/glut.h>
#include <algorithm>
#include <cmath>
using namespace std;

const int SIZE = 50;
int pixel[SIZE][SIZE] = {};  // 0 = white, 1 = black border, 2 = red fill

void DDA(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = max(abs(dx), abs(dy));

    if (steps == 0) {
        pixel[x1][y1] = 1;
        return;
    }

    float x = x1, y = y1;
    float xinc = (float)dx / steps;
    float yinc = (float)dy / steps;

    for (int i = 0; i <= steps; i++) {
        pixel[(int)round(x)][(int)round(y)] = 1;
        x += xinc;
        y += yinc;
    }
}

void floodFill(int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE)
        return;

    if (pixel[x][y] != 0)
        return;

    pixel[x][y] = 2;       // Fill this point before visiting neighbors

    floodFill(x + 1, y);   // Right
    floodFill(x - 1, y);   // Left
    floodFill(x, y + 1);   // Up
    floodFill(x, y - 1);   // Down
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    for (int x = 0; x < SIZE; x++) {
        for (int y = 0; y < SIZE; y++) {
            if (pixel[x][y] == 0)
                continue;

            if (pixel[x][y] == 1)
                glColor3f(0, 0, 0);  // Black border
            else
                glColor3f(1, 0, 0);  // Red fill

            glRecti(x, y, x + 1, y + 1);
        }
    }

    glFlush();
}

void init() {
    glClearColor(1, 1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, SIZE, 0, SIZE);

    // Connect the six corners in order.
    DDA(15, 35, 30, 35);
    DDA(30, 35, 40, 25);
    DDA(40, 25, 30, 15);
    DDA(30, 15, 15, 15);
    DDA(15, 15,  5, 25);
    DDA( 5, 25, 15, 35);

    floodFill(22, 25);  // Start at a white point inside the hexagon
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Hexagon - DDA and Flood Fill");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
