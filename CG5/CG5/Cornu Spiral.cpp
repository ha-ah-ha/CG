#include <GL/glut.h>
#include <cmath>
#include <vector>

// 结构体存储点坐标
struct Point {
    double x, y;
};

// 绘制螺旋线的函数
void drawCornuSpiral() {
    double ds = 0.01;      // 弧长步长 
    double maxS = 15.0;    // 最大弧长，决定螺旋转多少圈

    // 从(0,0)点开始，向s正方向绘制
    glBegin(GL_LINE_STRIP);
    glColor3f(0.0, 0.0, 1.0); // 蓝色
    double x = 0, y = 0, theta = 0;
    glVertex2d(x, y);

    for (double s = 0; s <= maxS; s += ds) {
        // 根据知识点3：kappa = s, dTheta = s * ds 
        theta += s * ds;
        x += cos(theta) * ds;
        y += sin(theta) * ds;
        glVertex2d(x, y);
    }
    glEnd();

    // 从(0,0)点开始，向s负方向绘制（羊角螺旋是关于原点中心对称的）
    glBegin(GL_LINE_STRIP);
    glColor3f(1.0, 0.0, 0.0); // 红色
    x = 0; y = 0; theta = 0;
    glVertex2d(x, y);

    for (double s = 0; s <= maxS; s += ds) {
        theta += s * ds;
        x += cos(theta) * ds;
        y += sin(theta) * ds;
        glVertex2d(-x, -y);
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // 画坐标轴辅助观察
    glColor3f(0.8, 0.8, 0.8);
    glBegin(GL_LINES);
    glVertex2f(-2.0, 0); glVertex2f(2.0, 0);
    glVertex2f(0, -2.0); glVertex2f(0, 2.0);
    glEnd();

    drawCornuSpiral();
    glutSwapBuffers();
}

// 窗口大小改变时的回调函数
void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // 保持纵横比，避免图形被拉伸变形
    // 如果窗口宽 > 高
    if (w <= h)
        gluOrtho2D(-2.0, 2.0, -2.0 * (GLfloat)h / (GLfloat)w, 2.0 * (GLfloat)h / (GLfloat)w);
    else
        gluOrtho2D(-2.0 * (GLfloat)w / (GLfloat)h, 2.0 * (GLfloat)w / (GLfloat)h, -2.0, 2.0);

    glMatrixMode(GL_MODELVIEW);
}

void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // 羊角螺旋最终会收敛在约 (0.6, 0.6) 附近，设置合适的视口范围
    gluOrtho2D(-2.0, 2.0, -2.0, 2.0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 800);
    glutCreateWindow("Cornu Spiral Drawing - k(s)=s");
    init();
    glutReshapeFunc(reshape);
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}