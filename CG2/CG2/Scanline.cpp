#include <GL/glut.h>
#include <vector>
#include <algorithm>
#include <iostream>

const int GRID_SIZE = 30;

struct Point {
    int x, y;
};

std::vector<Point> v; // 存储点击的顶点
std::vector<Point> fillPoints; // 存储填充的内部点

// --- 辅助：计算两条点之间的交点 ---
// 给定 y 值，求 (x1,y1) 和 (x2,y2) 连线上的 x 坐标
float getIntersectX(Point p1, Point p2, int y) {
    if (p1.y == p2.y) return -1.0f; // 水平线忽略
    // 线性插值公式：x = x1 + (y - y1) * (x2 - x1) / (y2 - y1)
    return (float)p1.x + (float)(y - p1.y) * (float)(p2.x - p1.x) / (float)(p2.y - p1.y);
}

// --- 核心：扫描线填充算法 ---
void scanlineFill() {
    fillPoints.clear();
    if (v.size() < 3) return;

    // 1. 找到三角形的垂直范围 (minY 到 maxY)
    int minY = v[0].y, maxY = v[0].y;
    for (auto p : v) {
        if (p.y < minY) minY = p.y;
        if (p.y > maxY) maxY = p.y;
    }

    // 2. 逐行扫描
    for (int y = minY; y <= maxY; y++) {
        std::vector<float> intersects;
        
        // 检查三角形的三条边：(v0,v1), (v1,v2), (v2,v0)
        for (int i = 0; i < 3; i++) {
            Point p1 = v[i];
            Point p2 = v[(i + 1) % 3];
            
            // 判断扫描线 y 是否穿过这条边
            if ((y >= p1.y && y < p2.y) || (y >= p2.y && y < p1.y)) {
                float x = getIntersectX(p1, p2, y);
                intersects.push_back(x);
            }
        }

        // 3. 排序并配对填充
        std::sort(intersects.begin(), intersects.end());
        for (size_t i = 0; i + 1 < intersects.size(); i += 2) {
            int xStart = (int)ceil(intersects[i]);
            int xEnd = (int)floor(intersects[i+1]);
            for (int x = xStart; x <= xEnd; x++) {
                fillPoints.push_back({x, y});
            }
        }
    }
}

void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, GRID_SIZE, 0, GRID_SIZE);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // 绘制填充的红色格子
    glColor3f(1.0, 0.5, 0.5);
    glBegin(GL_QUADS);
    for (auto p : fillPoints) {
        glVertex2i(p.x, p.y); glVertex2i(p.x+1, p.y);
        glVertex2i(p.x+1, p.y+1); glVertex2i(p.x, p.y+1);
    }
    glEnd();

    // 绘制三个顶点及连线
    glColor3f(0, 0, 0);
    glPointSize(5.0);
    glBegin(GL_POINTS);
    for (auto p : v) glVertex2f(p.x + 0.5, p.y + 0.5);
    glEnd();

    if (v.size() >= 2) {
        glBegin(GL_LINE_LOOP);
        for (auto p : v) glVertex2f(p.x + 0.5, p.y + 0.5);
        glEnd();
    }

    // 绘制网格
    glColor3f(0.8, 0.8, 0.8);
    glBegin(GL_LINES);
    for (int i = 0; i <= GRID_SIZE; i++) {
        glVertex2f(i, 0); glVertex2f(i, GRID_SIZE);
        glVertex2f(0, i); glVertex2f(GRID_SIZE, i);
    }
    glEnd();

    glutSwapBuffers();
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        int gx = x * GRID_SIZE / glutGet(GLUT_WINDOW_WIDTH);
        int gy = (glutGet(GLUT_WINDOW_HEIGHT) - y) * GRID_SIZE / glutGet(GLUT_WINDOW_HEIGHT);

        if (v.size() >= 3) {
            v.clear();
            fillPoints.clear();
        }
        v.push_back({gx, gy});

        if (v.size() == 3) {
            scanlineFill();
        }
        glutPostRedisplay();
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Scanline Fill Demo");
    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMainLoop();
    return 0;
}