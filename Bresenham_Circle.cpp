#include <GL/glut.h>
#include <cmath>

void CirclePoints(int xc, int yc, int x, int y){
    glVertex2i(xc+x,yc+y);
    glVertex2i(xc-x,yc+y);
    glVertex2i(xc+x,yc-y);
    glVertex2i(xc-x,yc-y);
    glVertex2i(xc+y,yc+x);
    glVertex2i(xc-y,yc+x);
    glVertex2i(xc+y,yc-x);
    glVertex2i(xc-y,yc-x);

}

void bresenham_circle(int xc,int yc, int r){
    int x=0;
    int y = r;
    int p = 3-2*r;
    while(x<=y){
        CirclePoints(xc,yc,x,y);
        if(p<0){
            p = p+4*x+6;
        }
        else{
            p = p+4*(x-y)+10;
            y--;
        }
        x++;
    }
}

void init(){
    glClearColor(1,1,1,1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,500,0,500);
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT);
    glBegin(GL_POINTS);
    glColor3f(0,0,1);
    bresenham_circle(250,250,100);
    bresenham_circle(250,250,90);
    bresenham_circle(250,250,80);
    bresenham_circle(250,250,70);
    bresenham_circle(250,250,60);
    bresenham_circle(250,250,50);
    bresenham_circle(250,250,40);
    bresenham_circle(250,250,30);
    bresenham_circle(250,250,20);
    bresenham_circle(250,250,10);

    glEnd();
    glFlush();
}


int main(int argc, char**argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500,500);
    glutCreateWindow("Bresenham's Circle");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
