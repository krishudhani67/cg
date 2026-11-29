#include <GL/glut.h>
#include <cmath>
#include <algorithm>
using namespace std;

void DDA(int x1,int  y1, int x2,int y2){
    int dx= x2-x1;
    int dy = y2-y1;
    int steps = max(abs(dx),abs(dy));
    if(steps==0){
        glVertex2i(x1,y1);
        return;
    }
    float  xinc = (float)dx/steps;
    float yinc = (float)dy/steps;
    float x = x1;
    float y = y1;
    for(int i=0;i<=steps;i++){
        glVertex2i(round(x),round(y));
        x = x+xinc;
        y = y+yinc;
    }
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1,0,0);
    glBegin(GL_POINTS);
    DDA(100,100,400,300);
    glEnd();
    glFlush();
}

void init(){
    glClearColor(1,1,1,1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,500,0,500);

}

int main(int argc, char**argv){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500,500);
    glutCreateWindow("DDA");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
