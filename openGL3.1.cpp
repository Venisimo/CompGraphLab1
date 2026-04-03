#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h> 
#include <random>

const int VIEWPORT_SIZE = 400;
const int VIEWPORT_OFFSET = 400;

const int w = 800;
const int h = 800;

std::mt19937 gen(time(0));


class Point
{
private:
    int X;
    int Y;
public:
    Point(int x, int y)
    {
        X = x;
        Y = y;
    }
};

void resize(int width, int height)
{
    glViewport(0, 0, width, height);
}

void drawFract(int x1, int y1, int x2, int y2, double R, int prevH, int i)
{
    if (i < 0) return;
    
    int l = x2 - x1;
    std::uniform_int_distribution<int> dist(-R * l, R * l);
    int rand = dist(gen);

    int midX = (x1 + x2) / 2;
    int midY = (y1 + y2) / 2 + rand;

    glColor3d(1, 0, 1);
    glBegin(GL_LINES);
    glVertex2d(x1, y1);
    glVertex2d(midX, midY);
    glVertex2d(midX, midY);
    glVertex2d(x2, y2);

    glEnd();
    
    drawFract(x1, y1, midX, midY, R, h, i - 1);

    drawFract(midX, midY, x2, y2, R, h, i - 1);
}

void drawScene(void)
{
    double R = 0.2;
    int x1 = 20, x2 = 80;
    int y1 = 0, y2 = 0;
    int l = x2 - x1;

    glColor3d(1, 1, 0);
    glBegin(GL_LINES);
    glVertex2d(x1, y1);
    glVertex2d(x2, y2);
    glEnd();
    int i = 4;

    drawFract(x1, y1, x2, y2, R, h, i);

}


void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawScene();

    glFlush();
}

void init(void)
{
    glDisable(GL_LIGHTING);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, 100.0, -50.0, 50.0, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowPosition(50, 10);
    glutInitWindowSize(w, h);
    glutCreateWindow("RGZ");

    glutReshapeFunc(resize);
    glutDisplayFunc(display);

    init();
    glutMainLoop();
    return 0;
}