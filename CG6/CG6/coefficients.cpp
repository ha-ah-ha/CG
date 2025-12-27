#include <GL/glut.h>
#include <vector>
#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;


double evaluatePoly(const vector<double>& coeffs, double x) {
    double result = 0.0;
    for (double c : coeffs) {
        result = result * x + c;
    }
    return result;
}
double solveBisection(const vector<double>& coeffs, double low, double high) {
    double mid = low;
    for (int i = 0; i < 100; i++) {
        mid = (low + high) / 2.0;
        double yMid = evaluatePoly(coeffs, mid);
        double yLow = evaluatePoly(coeffs, low);

        if (abs(yMid) < 1e-7) return mid;

        // 如果左端点和中点符号相反，说明根在左半边
        if (yLow * yMid < 0) {
            high = mid;
        }
        else {
            low = mid;
        }
    }
    return mid;
}
vector<double> FindRoots(const vector<double>& coefficients, double left, double right) {
    vector<double> roots;
    double step = 0.05;//扫描步长，越小越不容易漏根

    double curr = left;
    while (curr < right) {
        double next = curr + step;
        if (next > right) next = right;

        double y1 = evaluatePoly(coefficients, curr);
        double y2 = evaluatePoly(coefficients, next);

        //1. 检查区间端点是否直接就是根
        if (abs(y1) < 1e-7) {
            //防止重复添加（如果上一个区间的右端点已经是根）
            if (roots.empty() || abs(roots.back() - curr) > 1e-5)
                roots.push_back(curr);
        }

        //2. 检查符号是否改变 (零点定理)
        else if (y1 * y2 < 0) {
            // 区间内有根，用二分法精确求解
            double r = solveBisection(coefficients, curr, next);
            roots.push_back(r);
        }

        curr = next;
    }
    return roots;
}
//OpenGL 可视化部分
//定义我们想解的多项式：x^3 - 3x^2 - 2x + 5
//系数向量：{1, -3, -2, 5}
vector<double> myCoeffs = { 1.0, -3.0, -2.0, 5.0 };
vector<double> foundRoots;
void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    //设置视野范围：X[-5, 5], Y[-10, 10]
    gluOrtho2D(-5.0, 5.0, -10.0, 10.0);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    //1. 画坐标轴 (黑色)
    glColor3f(0, 0, 0);
    glBegin(GL_LINES);
    glVertex2f(-5.0, 0); glVertex2f(5.0, 0);//X轴
    glVertex2f(0, -10.0); glVertex2f(0, 10.0);//Y轴
    glEnd();

    //2. 画多项式曲线 (蓝色)
    glColor3f(0.0, 0.5, 1.0);
    glBegin(GL_LINE_STRIP);
    for (double x = -5.0; x <= 5.0; x += 0.05) {
        double y = evaluatePoly(myCoeffs, x);
        glVertex2f(x, y);
    }
    glEnd();

    //3. 画找到的根 (红色大圆点)
    glColor3f(1.0, 0.0, 0.0);
    glPointSize(8.0);
    glBegin(GL_POINTS);
    for (double r : foundRoots) {
        //根在图上就是 (r, 0)
        glVertex2f(r, 0);
    }
    glEnd();

    glutSwapBuffers();
}

int main(int argc, char** argv) {
    //先在控制台计算根
    cout << "正在计算区间 [-4, 4] 的根..." << endl;
    foundRoots = FindRoots(myCoeffs, -4.0, 4.0);

    cout << "找到 " << foundRoots.size() << " 个根:" << endl;
    for (double r : foundRoots) {
        cout << "x = " << r << endl;
    }

    //启动 OpenGL 显示结果
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Polynomial Root Finder");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}