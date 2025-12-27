//#include <GL/glut.h>
//#include <vector>
//#include <iostream>
//#include <cmath>
//#include <iomanip>
//#include <algorithm> // 用于 std::sort
//
//using namespace std;
//
//// ==========================================
//// 1. 数学工具箱 (核心策略实现)
//// ==========================================
//
//// 计算多项式的值 f(x) (秦九韶算法)
//double evaluatePoly(const vector<double>& coeffs, double x) {
//    double result = 0.0;
//    for (double c : coeffs) {
//        result = result * x + c;
//    }
//    return result;
//}
//
//// 【核心策略：自动求导】
//// 输入: f(x) 的系数，输出: f'(x) 的系数
//// 原理: x^n 的导数是 n*x^(n-1)
//vector<double> getDerivative(const vector<double>& coeffs) {
//    vector<double> deriv;
//    int n = coeffs.size() - 1; // 最高次幂
//    // 从最高次项开始遍历，常数项(最后一项)导数为0，忽略
//    for (int i = 0; i < n; i++) {
//        deriv.push_back(coeffs[i] * (n - i));
//    }
//    return deriv;
//}
//
//// 【核心策略：牛顿迭代法】
//// 利用导数快速逼近根: x_new = x_old - f(x) / f'(x)
//double solveNewton(const vector<double>& coeffs, const vector<double>& derivCoeffs, double startX) {
//    double x = startX;
//    for (int i = 0; i < 20; i++) { // 迭代20次通常足以达到极高精度
//        double y = evaluatePoly(coeffs, x);
//        double dy = evaluatePoly(derivCoeffs, x);
//
//        // 保护机制：如果导数极小（切线水平），牛顿法失效，直接返回当前值
//        if (abs(dy) < 1e-6) {
//            return x;
//        }
//
//        double nextX = x - y / dy;
//
//        // 收敛判定：如果变化量极小，说明找到根了
//        if (abs(nextX - x) < 1e-7) return nextX;
//
//        x = nextX;
//    }
//    return x;
//}
//
//// ==========================================
//// 2. 求解逻辑 (扫描 + 牛顿法)
//// ==========================================
//
//vector<double> FindRoots(const vector<double>& coeffs, double left, double right) {
//    vector<double> roots;
//    // 1. 获取导数系数 (为牛顿法做准备)
//    vector<double> derivCoeffs = getDerivative(coeffs);
//
//    double step = 0.1; // 扫描步长
//    double curr = left;
//
//    while (curr < right) {
//        // 2. 在每个小区间的中点尝试启动牛顿法
//        // 即使是相切根，牛顿法也能顺着切线找到它
//        double guess = curr + step / 2.0;
//        double root = solveNewton(coeffs, derivCoeffs, guess);
//
//        // 3. 验证根的有效性
//        // (a) 根必须在当前扫描的大致范围内 (防止跳到很远的地方重复记录)
//        // (b) 根带入方程后的值必须足够接近0
//        if (root >= curr - 0.1 && root < curr + step + 0.1) {
//            if (abs(evaluatePoly(coeffs, root)) < 1e-5) {
//
//                // (c) 去重：检查是否已经记录过这个根
//                bool isDuplicate = false;
//                for (double r : roots) {
//                    if (abs(r - root) < 1e-4) {
//                        isDuplicate = true;
//                        break;
//                    }
//                }
//                if (!isDuplicate) {
//                    roots.push_back(root);
//                }
//            }
//        }
//        curr += step;
//    }
//    // 对结果排序，方便查看
//    std::sort(roots.begin(), roots.end());
//    return roots;
//}
//
//// ==========================================
//// 3. OpenGL 可视化
//// ==========================================
//
//// 测试用例：f(x) = x^3 - 3x + 2 = (x-1)^2 * (x+2)
//// 这是一个经典的测试相切根的例子
//vector<double> myCoeffs = { 1.0, 0.0, -3.0, 2.0 };
//vector<double> foundRoots;
//
//void init() {
//    glClearColor(1.0, 1.0, 1.0, 1.0);
//    glMatrixMode(GL_PROJECTION);
//    glLoadIdentity();
//    // 设置视野范围，确保能看到根的位置
//    gluOrtho2D(-4.0, 4.0, -5.0, 10.0);
//}
//
//void display() {
//    glClear(GL_COLOR_BUFFER_BIT);
//
//    // 1. 画坐标轴
//    glColor3f(0, 0, 0);
//    glBegin(GL_LINES);
//    glVertex2f(-10, 0); glVertex2f(10, 0);
//    glVertex2f(0, -10); glVertex2f(0, 10);
//    glEnd();
//
//    // 2. 画原函数曲线 (蓝色)
//    glColor3f(0.0, 0.4, 0.8);
//    glLineWidth(2.0);
//    glBegin(GL_LINE_STRIP);
//    for (double x = -4.0; x <= 4.0; x += 0.05) {
//        glVertex2f(x, evaluatePoly(myCoeffs, x));
//    }
//    glEnd();
//
//    // 3. 画导数曲线 (绿色虚线) - 体现“求导策略”
//    // 在极值点（导数为0的地方），原函数往往发生转折
//    glColor3f(0.0, 0.8, 0.2);
//    glLineWidth(1.0);
//    vector<double> dCoeffs = getDerivative(myCoeffs); // 实时计算导数用于绘图
//    glBegin(GL_LINE_STRIP);
//    for (double x = -4.0; x <= 4.0; x += 0.05) {
//        glVertex2f(x, evaluatePoly(dCoeffs, x));
//    }
//    glEnd();
//
//    // 4. 画找到的根 (红色圆点)
//    glColor3f(1.0, 0.0, 0.0);
//    glPointSize(8.0);
//    glBegin(GL_POINTS);
//    for (double r : foundRoots) {
//        glVertex2f(r, 0);
//    }
//    glEnd();
//
//    glutSwapBuffers();
//}
//
//int main(int argc, char** argv) {
//    // 控制台输出
//    cout << "多项式系数: ";
//    for (double c : myCoeffs) cout << c << " ";
//    cout << endl;
//
//    cout << "正在使用 [自动求导 + 牛顿迭代] 策略求解..." << endl;
//    foundRoots = FindRoots(myCoeffs, -3.0, 3.0);
//
//    cout << "找到 " << foundRoots.size() << " 个根:" << endl;
//    for (double r : foundRoots) {
//        cout << "x = " << setprecision(5) << r << endl;
//    }
//
//    // OpenGL 窗口初始化
//    glutInit(&argc, argv);
//    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
//    glutInitWindowSize(600, 600);
//    glutCreateWindow("Polynomial Root Finder (Auto Derivative)");
//    init();
//    glutDisplayFunc(display);
//    glutMainLoop();
//    return 0;
//}