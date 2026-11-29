#include <GL/glut.h>
#include <algorithm>
#include <cmath>
#include <iostream>
using namespace std;


void floodfill(int x,int y){

    if(x<0 || x>=500 || y<0 || y>=500){
        return;
    }


    float pixel[3];
    glReadPixels(x,y,1,1,GL_RGB,GL_FLOAT,pixel);
    if(pixel[0]!=1 || pixel[1]!=1 || pixel[2]!=1){
        return;
    }

    glColor3f(1,0,0);
    glBegin(GL_POINTS);
    glVertex2f(x+0.5f,y+0.5f);
    glEnd();

    floodfill(x+1,y);
    floodfill(x-1,y);
    floodfill(x,y+1);
    floodfill(x,y-1);


}

void boundaryfilling(int x,int y){

    if(x<0 || x>=500 || y<0 || y>=500){
        return;
    }


    float pixel[3];
    glReadPixels(x,y,1,1,GL_RGB,GL_FLOAT,pixel);

    if((pixel[0]==1 && pixel[1]==0 && pixel[2]==0)||
        (pixel[0]==0 && pixel[1]==0 && pixel[2]==0)){
        return;
    }

    glColor3f(0,0,0);
    glBegin(GL_POINTS);
    glVertex2f(x+0.5f,y+0.5f);
    glEnd();

    boundaryfilling(x+1,y);
    boundaryfilling(x-1,y);
    boundaryfilling(x,y+1);
    boundaryfilling(x,y-1);


}

void DDA(int x1,int y1, int x2, int y2){

    int dx = x2-x1;
    int dy = y2-y1;
    int steps = max(abs(dx),abs(dy));
    if(steps == 0){
        glVertex2i(x1,y1);
        return;

    }
    float xinc = (float)dx/steps;
    float yinc = (float)dy/steps;
    float x = x1;
    float y = y1;
    for(int i=0;i<=steps;i++){
        glVertex2i(round(x),round(y));
        x = x+xinc;
        y = y+yinc;
    }
}

void CirclePoints(int xc,int yc, int x,int y){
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
    float x = 0;
    float y = r;
    int power =1;
    while(power<=r){
        power = power*2;
    }
    float e = 1.0/power;
    while(x<=y){
        CirclePoints(xc,yc,round(x),round(y));
        x = x+e*y;
        y = y-e*x;
    }
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1,0,0);
    glBegin(GL_POINTS);
    //body
    DDA(150,300,450,300);
    DDA(150,300,150,350);
    DDA(450,300,450,350);
    DDA(150,350,250,450);
    DDA(450,350,350,450);
    DDA(250,450,350,450);
    glEnd();
    //wheels
    glBegin(GL_POINTS);
    glColor3f(1,0,0);
    DDA_Circle(220,280,20);
    DDA_Circle(350,280,20);
    glEnd();
    floodfill(300, 350);
    boundaryfilling(220,280);
    boundaryfilling(350,280);
    glFlush();

}

void init(){
    glClearColor(1,1,1,1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,500,0,500);
}

int main(int argc,char** argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500,500);
    glutCreateWindow("Darshan's Car");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
