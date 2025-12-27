#include <GL/glut.h>
#include <vector>
#include <iostream>

// 网格大小
const int GRID_SIZE = 30;

struct Point {
    int x, y;
};

// 存储点击的两个端点
std::vector<Point> clickPoints;
// 存储计算出来的直线路径上的所有点
std::vector<Point> linePoints;

// --- 核心：Bresenham 算法实现 ---
void calculateBresenham(int x0, int y0, int x1, int y1) {
    linePoints.clear();

    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1; // X的步进方向
    int sy = (y0 < y1) ? 1 : -1; // Y的步进方向
    int err = dx - dy; // 误差变量

    while (true) {
        linePoints.push_back({ x0, y0 }); // 激活当前像素

        if (x0 == x1 && y0 == y1) break;

        int e2 = 2 * err;
        // 判断是否需要在 X 方向走一步
        if (e2 > -dy) {
            err -= dy;
            x0 += sx;
        }
        // 判断是否需要在 Y 方向走一步
        if (e2 < dx) {
            err += dx;
            y0 += sy;
        }
    }
}

void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0); // 白色背景
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, GRID_SIZE, 0, GRID_SIZE);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // 1. 绘制计算出的直线路径（红色格子）
    glColor3f(1.0, 0.2, 0.2);
    glBegin(GL_QUADS);
    for (auto p : linePoints) {
        glVertex2i(p.x, p.y);
        glVertex2i(p.x + 1, p.y);
        glVertex2i(p.x + 1, p.y + 1);
        glVertex2i(p.x, p.y + 1);
    }
    glEnd();

    // 2. 绘制端点（蓝色格子，突出显示起点终点）
    glColor3f(0.2, 0.2, 1.0);
    glBegin(GL_QUADS);
    for (auto p : clickPoints) {
        glVertex2i(p.x, p.y);
        glVertex2i(p.x + 1, p.y);
        glVertex2i(p.x + 1, p.y + 1);
        glVertex2i(p.x, p.y + 1);
    }
    glEnd();

    // 3. 绘制黑色的网格线
    glColor3f(0.0, 0.0, 0.0);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    for (int i = 0; i <= GRID_SIZE; i++) {
        glVertex2f((float)i, 0); glVertex2f((float)i, GRID_SIZE); // 竖线
        glVertex2f(0, (float)i); glVertex2f(GRID_SIZE, (float)i); // 横线
    }
    glEnd();

    glutSwapBuffers();
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        int w = glutGet(GLUT_WINDOW_WIDTH);
        int h = glutGet(GLUT_WINDOW_HEIGHT);

        // 转换坐标
        int gx = x * GRID_SIZE / w;
        int gy = (h - y) * GRID_SIZE / h;

        if (clickPoints.size() >= 2) {
            clickPoints.clear();
            linePoints.clear();
        }

        clickPoints.push_back({ gx, gy });

        // 如果有两个点了，开始计算
        if (clickPoints.size() == 2) {
            calculateBresenham(clickPoints[0].x, clickPoints[0].y,
                clickPoints[1].x, clickPoints[1].y);
        }

        glutPostRedisplay();
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Bresenham Line Drawing Demo");
    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMainLoop();
    return 0;
}