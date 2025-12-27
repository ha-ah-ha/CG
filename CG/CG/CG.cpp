#include <GL/glut.h>
#include <stdio.h>

// 旋转角度
float angleX = 0.0f;
float angleY = 0.0f;

// 鼠标控制相关
int lastX = -1;
int lastY = -1;
bool isDragging = false;

// 显示模式：true为线框(Wireframe)，false为实体(Solid/Smooth)
bool isWireframe = false;

// --- 初始化设置 ---
void init() {
    // 设置背景颜色 (黑色)
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    // 启用深度测试 (让模型有前后遮挡关系)
    glEnable(GL_DEPTH_TEST);

    // --- 简单的光照设置 (为了让实体模式看起有立体感) ---
    glEnable(GL_LIGHTING);  // 启用光照计算
    glEnable(GL_LIGHT0);    // 启用0号光源

    // 设置光源位置
    GLfloat light_pos[] = { 1.0f, 1.0f, 1.0f, 0.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);

    // 设置材质反射属性
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
}

//绘图回调函数
void display() {
    // 清除颜色缓冲和深度缓冲
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // 重置模型视图矩阵
    glLoadIdentity();

    // 稍微把摄像机往后拉一点，能看清物体
    glTranslatef(0.0f, 0.0f, -5.0f);

    // --- 核心功能：根据鼠标拖动应用旋转 ---
    glRotatef(angleX, 1.0f, 0.0f, 0.0f); // 绕X轴旋转
    glRotatef(angleY, 0.0f, 1.0f, 0.0f); // 绕Y轴旋转

    // --- 核心功能：切换显示模式 ---
    if (isWireframe) {
        // 线框模式
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glDisable(GL_LIGHTING); // 线框模式通常关掉光照看线条更清晰
        glColor3f(0.0f, 1.0f, 0.0f); // 线条设为绿色
    }
    else {
        // 实体填充模式
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glEnable(GL_LIGHTING);  // 开启光照
        glColor3f(1.0f, 0.6f, 0.0f); // 物体设为橙色
    }

    // --- 绘制模型 ---
    // 这里使用GLUT自带的茶壶作为测试模型
    // 如果你有自己的模型加载代码(如读取obj文件)，请在这里调用你的 drawModel() 函数
    glutSolidTeapot(1.0);

    // 交换缓冲区 (双缓冲模式)
    glutSwapBuffers();
}

//窗口大小改变回调
void reshape(int w, int h) {
    if (h == 0) h = 1;
    float ratio = (float)w / h;

    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, ratio, 0.1f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
}

// --- 鼠标点击回调 ---
void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            isDragging = true;
            lastX = x;
            lastY = y;
        }
        else {
            isDragging = false;
        }
    }
}

// --- 鼠标移动回调 (实现旋转) ---
void mouseMotion(int x, int y) {
    if (isDragging) {
        // 计算鼠标移动的差值
        int dx = x - lastX;
        int dy = y - lastY;

        // 更新旋转角度
        angleY += dx * 0.5f; // 左右拖动改变Y轴旋转
        angleX += dy * 0.5f; // 上下拖动改变X轴旋转

        lastX = x;
        lastY = y;

        // 请求重绘
        glutPostRedisplay();
    }
}

// --- 键盘回调 (实现模式切换) ---
void keyboard(unsigned char key, int x, int y) {
    switch (key) {
    case ' ':   // 空格键
    case 'w':   // 或 'w' 键
    case 'W':
        isWireframe = !isWireframe; // 切换布尔值
        printf("Mode switched: %s\n", isWireframe ? "Wireframe" : "Solid");
        glutPostRedisplay(); // 必须调用，否则画面不会立即刷新
        break;
    case 27:    // ESC 键退出
        exit(0);
        break;
    }
}

// --- 主函数 ---
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    // 初始化显示模式：双缓冲 | RGB颜色 | 深度缓冲
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("OpenGL Model Viewer - Press Space to Toggle Mode");

    init();

    // 注册回调函数
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);       // 处理点击
    glutMotionFunc(mouseMotion);// 处理拖动
    glutKeyboardFunc(keyboard); // 处理键盘

    glutMainLoop();
    return 0;
}