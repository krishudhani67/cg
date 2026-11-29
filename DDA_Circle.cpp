#include <GL/glut.h>
#include <iostream>
#include <cmath>

using namespace std;

void CirclePoints(int xc,int yc,int x,int y){
    glVertex2i(xc+x,yc+y);
    glVertex2i(xc-x,yc+y);
    glVertex2i(xc+x,yc-y);
    glVertex2i(xc-x,yc-y);
    glVertex2i(xc+y,yc+x);
    glVertex2i(xc-y,yc+x);
    glVertex2i(xc+y,yc-x);
    glVertex2i(xc-y,yc-x);

}

void DDA_Circle(int xc,int yc, int r){

    if(r==0){
        glVertex2i(xc,yc);
        return;
    }
    float x = 0, y = r;
    int power =1;
    while(power <= r){
        power = power*2;
    }
    float e = 1.0/power;
    while(x<=y){
        CirclePoints(xc,yc,std::round(x),std::round(y));
        x = x+e*y;
        y = y-e*x;
    }

}

void display(){
    glClear(GL_COLOR_BUFFER_BIT);
    glBegin(GL_POINTS);
    glColor3f(1,0,0);
    DDA_Circle(250,250,100);


    glEnd();
    glFlush();
}

void init(){
    glClearColor(1,1,1,1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,500,0,500);
}

int main(int argc, char* argv[]){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500,500);
    glutCreateWindow("DDA Circle");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
