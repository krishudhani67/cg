
#include <GL/glut.h>
#include <cmath>

const float PI = 3.14159265f;
float posX = -100;          // x of the rear wheel centre
float angle = 0;            // wheel rotation (radians)
const int R = 45;           // wheel radius
const int GROUND = 120;     // y of wheel centres

void ddaLine(float xa, float ya, float xb, float yb)
{
    float dx = xb - xa, dy = yb - ya;
    int steps = (fabs(dx) > fabs(dy)) ? fabs(dx) : fabs(dy);
    if (steps == 0) steps = 1;
    float xInc = dx / steps, yInc = dy / steps, x = xa, y = ya;
    glBegin(GL_POINTS);
    for (int i = 0; i <= steps; i++) {
        glVertex2i(round(x), round(y));
        x += xInc;  y += yInc;
    }
    glEnd();
}

void midpointCircle(int xc, int yc, int r)
{
    int x = 0, y = r, p = 1 - r;
    glBegin(GL_POINTS);
    while (x <= y) {
        glVertex2i(xc + x, yc + y);  glVertex2i(xc - x, yc + y);
        glVertex2i(xc + x, yc - y);  glVertex2i(xc - x, yc - y);
        glVertex2i(xc + y, yc + x);  glVertex2i(xc - y, yc + x);
        glVertex2i(xc + y, yc - x);  glVertex2i(xc - y, yc - x);
        if (p < 0) p += 2 * x + 3;
        else { p += 2 * (x - y) + 5; y--; }
        x++;
    }
    glEnd();
}

void wheel(float cx, float cy)
{
    glColor3f(0.1, 0.1, 0.1);
    midpointCircle(cx, cy, R);              // tyre (2 rings = thicker)
    midpointCircle(cx, cy, R - 2);
    glColor3f(0.5, 0.5, 0.5);
    for (int i = 0; i < 6; i++) {           // 6 rotating spokes
        float t = angle + i * PI / 3;
        ddaLine(cx, cy, cx + (R - 3) * cos(t), cy + (R - 3) * sin(t));
    }
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(0.3, 0.6, 0.2);               // road line
    ddaLine(0, GROUND - R - 1, 600, GROUND - R - 1);

    float x = posX, y = GROUND;             // rear wheel centre = cycle origin
    wheel(x, y);
    wheel(x + 160, y);

    glColor3f(0.8, 0.1, 0.1);               // frame (relative to rear wheel)
    ddaLine(x, y, x + 70, y);               // chain stay
    ddaLine(x, y, x + 60, y + 60);          // seat stay
    ddaLine(x + 70, y, x + 55, y + 75);     // seat tube
    ddaLine(x + 60, y + 60, x + 140, y + 60);   // top tube
    ddaLine(x + 70, y, x + 140, y + 60);    // down tube
    ddaLine(x + 140, y + 60, x + 160, y);   // fork
    ddaLine(x + 140, y + 60, x + 135, y + 85);  // handle stem

    glColor3f(0, 0, 0);
    ddaLine(x + 122, y + 85, x + 150, y + 90);  // handle bar
    ddaLine(x + 40, y + 78, x + 70, y + 78);    // seat
    ddaLine(x + 40, y + 79, x + 70, y + 79);

    // pedals rotate with the wheels
    float px = 18 * cos(angle), py = 18 * sin(angle);
    ddaLine(x + 70 - px, y - py, x + 70 + px, y + py);

    glutSwapBuffers();
}

void timer(int)
{
    posX += 2;                              // translate the cycle
    angle -= 2.0f / R;                      // rolling: angle = distance / radius
    if (posX > 650) posX = -220;            // wrap around the screen
    glutPostRedisplay();
    glutTimerFunc(30, timer, 0);
}

void init()
{
    glClearColor(0.85, 0.95, 1.0, 1);
    glPointSize(2.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 600, 0, 300);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);      // double buffer = no flicker
    glutInitWindowSize(600, 300);
    glutCreateWindow("Moving Cycle");
    init();
    glutDisplayFunc(display);
    glutTimerFunc(30, timer, 0);
    glutMainLoop();
    return 0;
}
