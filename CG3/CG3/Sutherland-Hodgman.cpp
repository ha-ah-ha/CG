#include <GL/glut.h>
#include <vector>
#include <iostream>

struct Point { float x, y; };

// 裁剪窗口范围（保持在网格中心）
const float xMin = 10.0, xMax = 20.0, yMin = 10.0, yMax = 20.0;

std::vector<Point> poly; // 存储用户点击的原始顶点

// 【改进】更稳定的交点计算函数
Point getIntersect(Point v1, Point v2, int edge) {
    float x1 = v1.x, y1 = v1.y, x2 = v2.x, y2 = v2.y;
    float dx = x2 - x1;
    float dy = y2 - y1;

    if (edge == 0) return { xMin, y1 + dy * (xMin - x1) / dx }; // 左边界
    if (edge == 1) return { xMax, y1 + dy * (xMax - x1) / dx }; // 右边界
    if (edge == 2) return { x1 + dx * (yMin - y1) / dy, yMin }; // 下边界
    return { x1 + dx * (yMax - y1) / dy, yMax };                // 上边界
}

bool isInside(Point p, int edge) {
    if (edge == 0) return p.x >= xMin;
    if (edge == 1) return p.x <= xMax;
    if (edge == 2) return p.y >= yMin;
    return p.y <= yMax;
}

std::vector<Point> clipPolygon(std::vector<Point> inPoly) {
    std::vector<Point> outPoly = inPoly;
    for (int edge = 0; edge < 4; edge++) {
        std::vector<Point> nextPoly;
        if (outPoly.empty()) break;

        for (size_t i = 0; i < outPoly.size(); i++) {
            Point v1 = outPoly[(i + outPoly.size() - 1) % outPoly.size()];
            Point v2 = outPoly[i];

            if (isInside(v2, edge)) {
                if (!isInside(v1, edge)) nextPoly.push_back(getIntersect(v1, v2, edge));
                nextPoly.push_back(v2);
            } else if (isInside(v1, edge)) {
                nextPoly.push_back(getIntersect(v1, v2, edge));
            }
        }
        outPoly = nextPoly;
    }
    return outPoly;
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // 1. 画裁剪窗口（蓝色矩形）
    glColor3f(0.0, 0.4, 1.0);
    glLineWidth(2.0);
    glBegin(GL_LINE_LOOP);
        glVertex2f(xMin, yMin); glVertex2f(xMax, yMin);
        glVertex2f(xMax, yMax); glVertex2f(xMin, yMax);
    glEnd();

    // 2. 画原始多边形轮廓（虚线效果感）
    glColor3f(0.5, 0.5, 0.5);
    glLineWidth(1.0);
    if (poly.size() > 1) {
        glBegin(GL_LINE_LOOP);
        for(auto p : poly) glVertex2f(p.x, p.y);
        glEnd();
    }

    // 3. 执行裁剪并画出红色填充结果
    if (poly.size() >= 3) {
        std::vector<Point> clipped = clipPolygon(poly);
        if (!clipped.empty()) {
            glColor4f(1.0, 0.0, 0.0, 0.6); // 半透明红色
            glBegin(GL_POLYGON);
                for(auto p : clipped) glVertex2f(p.x, p.y);
            glEnd();
        }
    }

    // 绘制点击的点，方便确认位置
    glPointSize(5.0);
    glBegin(GL_POINTS);
    glColor3f(0, 0, 0);
    for(auto p : poly) glVertex2f(p.x, p.y);
    glEnd();

    glutSwapBuffers();
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        // 坐标转换到 0-30 范围
        float gx = (float)x * 30.0 / glutGet(GLUT_WINDOW_WIDTH);
        float gy = (float)(glutGet(GLUT_WINDOW_HEIGHT) - y) * 30.0 / glutGet(GLUT_WINDOW_HEIGHT);
        
        poly.push_back({gx, gy});
        printf("添加顶点: (%.1f, %.1f). 当前总数: %d\n", gx, gy, (int)poly.size());
        glutPostRedisplay();
    }
    // 右键清空，方便重新测试
    if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        poly.clear();
        printf("清空多边形\n");
        glutPostRedisplay();
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Sutherland-Hodgman: Click 4 corners in order!");
    gluOrtho2D(0, 30, 0, 30);
    glClearColor(1, 1, 1, 1);
    
    printf("--- 操作说明 ---\n");
    printf("1. 左键点击：添加顶点（请按顺时针顺序点击）\n");
    printf("2. 右键点击：清空并重画\n");
    printf("3. 目标：在蓝框内外点击四个点形成矩形\n");

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMainLoop();
    return 0;
}