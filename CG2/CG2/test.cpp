#include <GL/glut.h>
#include <stdio.h>

// --- 网格配置 ---
const int GRID_SIZE = 20; // 网格的行列数 (20x20)
int selectedX = -1, selectedY = -1; // 当前选中的格子索引

// --- 初始化 ---
void init() {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // 背景设为白色
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // 设置正交投影，坐标系范围设为 [0, GRID_SIZE]
    gluOrtho2D(0, GRID_SIZE, 0, GRID_SIZE);
}

// --- 绘图逻辑 ---
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // 1. 如果有选中的格子，将其涂红
    if (selectedX >= 0 && selectedY >= 0) {
        glColor3f(1.0f, 0.0f, 0.0f); // 红色
        glBegin(GL_QUADS);
        glVertex2i(selectedX, selectedY);
        glVertex2i(selectedX + 1, selectedY);
        glVertex2i(selectedX + 1, selectedY + 1);
        glVertex2i(selectedX, selectedY + 1);
        glEnd();
    }

    // 2. 画黑色的网格线
    glColor3f(0.0f, 0.0f, 0.0f); // 黑色
    glLineWidth(2.0f); // 设置线条粗细
    glBegin(GL_LINES);
    for (int i = 0; i <= GRID_SIZE; i++) {
        // 竖直线
        glVertex2f((float)i, 0.0f);
        glVertex2f((float)i, (float)GRID_SIZE);
        // 水平线
        glVertex2f(0.0f, (float)i);
        glVertex2f((float)GRID_SIZE, (float)i);
    }
    glEnd();

    glutSwapBuffers();
}

// --- 鼠标点击回调 ---
void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        // 获取窗口宽高
        int width = glutGet(GLUT_WINDOW_WIDTH);
        int height = glutGet(GLUT_WINDOW_HEIGHT);

        // 将屏幕坐标 (x, y) 转换为网格索引 (col, row)
        // 注意：鼠标 y 是从上往下算的，OpenGL 坐标 y 是从下往上算的
        selectedX = x * GRID_SIZE / width;
        selectedY = (height - y) * GRID_SIZE / height;

        printf("点击坐标: (%d, %d) -> 格子索引: [%d, %d]\n", x, y, selectedX, selectedY);
        glutPostRedisplay();
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Pixel Grid Simulator");

    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);

    glutMainLoop();
    return 0;
}