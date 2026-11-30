#include <GL/glut.h>
#include <algorithm>
#include <cmath>

void floodfill(int x,int y){
    if(x<0 || x>=500 || y<0 || y>=500){
        return;
    }
    float pixel[3];
    glReadPixels(x,y,1,1,GL_RGB,GL_FLOAT,pixel);
    if(pixel[0]!=1 || pixel[1]!=1 || pixel[2]!=1){
        return;
    }
    glColor3f(1,1,0);
    glBegin(GL_POINTS);
    glVertex2f(x+0.5f, y+0.5f);
    glEnd();

    floodfill(x+1,y);
    floodfill(x-1,y);
    floodfill(x,y+1);
    floodfill(x,y-1);


}

void DDA(int x1,int y1,int x2,int y2){
    int dx = x2-x1;
    int dy = y2-y1;
    float steps = std::max(abs(dx),abs(dy));
    float xinc = (float)dx/steps;
    float yinc = (float)dy/steps;
    float x = x1, y = y1;
    for(int i=0;i<=steps;i++){
        glVertex2i(round(x),round(y));
        x += xinc;
        y += yinc;
    }

}

void bresenham(int x1,int y1,int x2,int y2){
    int dx = abs(x2-x1);
    int dy = abs(y2-y1);
    float sx, sy;
    if(x2>x1){
        sx=1;
    }
    else{
        sx = -1;
    }
    if(y2>y1){
        sy = 1;
    }
    else{
        sy=-1;
    }
    int x = x1;
    int y = y1;
    if(dx>=dy){
        int p = 2*dy-dx;
        for(int i=0;i<=dx;i++){
            glVertex2i(x,y);
            if(p>=0){
                y = y+sy;
                p = p-2*dx;
            }
            x=x+sx;
            p = p+2*dy;
        }

    }
    else{

        int p =2*dx-dy;
        for(int i=0;i<=dy;i++){
            glVertex2i(x,y);
            if(p>=0){
                x+=sx;
                p-=2*dy;
            }
            y+=sy;
            p+=2*dx;
        }

    }
}

void CirclePoints(int xc, int yc, int x,int y){
    glVertex2i(xc+x,yc+y);
    glVertex2i(xc-x,yc+y);
    glVertex2i(xc+x,yc-y);
    glVertex2i(xc-x,yc-y);
    glVertex2i(xc+y,yc+x);
    glVertex2i(xc-y,yc+x);
    glVertex2i(xc+y,yc-x);
    glVertex2i(xc-y,yc-x);
}

void DDA_Circle(int xc,int yc,int r){
    float x = 0;
    float y = r;
    int power = 1;
    while(power<=r){
        power = power*2;
    }
    float e = 1.0/power;
    while(x<=y){
        CirclePoints(xc,yc,x,y);
        x = x+e*y;
        y = y-e*x;
    }
}

void bresenham_circle(int xc,int yc,int r){
    float x = 0;
    float y = r;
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

void display(){
    glClear(GL_COLOR_BUFFER_BIT);

    glBegin(GL_POINTS);
    glColor3f(0,0,1);
    bresenham(100,100,200,100);
    bresenham(200,100,200,250);
    bresenham(200,250,100,250);
    bresenham(100,250,100,100);

    bresenham(150,150,250,150);
    bresenham(250,150,250,300);
    bresenham(250,300,150,300);
    bresenham(150,300,150,150);

    bresenham(250,300,200,250);
    bresenham(100,100,150,150);
    bresenham(250,150,200,100);
    bresenham(150,300,100,250);

    DDA_Circle(175,200,20);
    bresenham_circle(175,200,40);
    glEnd();
    floodfill(175,200);
    glFlush();

}

int main(int argc,char**argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500,500);
    glutCreateWindow("Cube");

    glClearColor(1,1,1,1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,500,0,500);

    glutDisplayFunc(display);
    glutMainLoop();
}
