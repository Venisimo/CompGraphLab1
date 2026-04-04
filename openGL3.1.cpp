#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h> 
#include <random>
#include <iostream>
#include <algorithm>

const int VIEWPORT_SIZE = 400;
const int VIEWPORT_OFFSET = 400;

const int w = 800;
const int h = 800;

std::mt19937 gen(time(0));


struct Point {
    int x, y;
};

void resize(int width, int height)
{
    glViewport(0, 0, width, height);
}

void drawFract(int x1, int y1, int x2, int y2, double R, int prevH, int i, std::vector<Point> *points)
{
    if (i < 0) return;
    
    int l = x2 - x1;
    std::uniform_int_distribution<int> dist(-R * l, R * l);
    int rand = dist(gen);

    int midX = (x1 + x2) / 2;
    int midY = (y1 + y2) / 2 + rand;

    //glColor3d(1, 0, 1);
    //glBegin(GL_LINES);
    //glVertex2d(x1, y1);
    //glVertex2d(midX, midY);
    //glVertex2d(midX, midY);
    //glVertex2d(x2, y2);
    //glPointSize(4);
    //glBegin(GL_POINTS);
    //glVertex2d(midX, midY);
    glEnd();

    points->push_back({ midX, midY });

    drawFract(x1, y1, midX, midY, R, h, i - 1, points);

    drawFract(midX, midY, x2, y2, R, h, i - 1, points);
}

void drawScene(void)
{
    double R = 0.5;
    int x1 = 20, x2 = 80;
    int y1 = 0, y2 = 0;
    int l = x2 - x1;

    glColor3d(1, 1, 0);

    int i = 5;

    std::vector<Point> points;

    drawFract(x1, y1, x2, y2, R, h, i, &points);

    std::sort(points.begin(), points.end(), [](const Point& a, const Point& b) {
        return a.x < b.x;
        });

    glBegin(GL_LINES);
    glVertex2d(x1, y1);
    glVertex2d(points[0].x, points[0].y);

    for (size_t i = 0; i < points.size() - 1; i++) {

        glVertex2d(points[i].x, points[i].y);
        glVertex2d(points[i + 1].x, points[i + 1].y);
    }

    glVertex2d(points[points.size() - 1].x, points[points.size() - 1].y);
    glVertex2d(x2, y2);

    glEnd();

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