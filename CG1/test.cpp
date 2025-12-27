#include <GL/glut.h>
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>

// --- 数据结构 ---
struct Vertex { float x, y, z; };
struct Face { std::vector<int> vIndices; };

std::vector<Vertex> vertices;
std::vector<Face> faces;
bool fileLoaded = false;

// 交互变量
float angleX = 0, angleY = 0;
int lastX, lastY;
bool isDragging = false;
bool isWireframe = false;

// --- 自动缩放模型 ---
void normalizeModel() {
    if (vertices.empty()) return;
    float minX, minY, minZ, maxX, maxY, maxZ;
    minX = maxX = vertices[0].x;
    minY = maxY = vertices[0].y;
    minZ = maxZ = vertices[0].z;

    for (const auto& v : vertices) {
        minX = std::min(minX, v.x); maxX = std::max(maxX, v.x);
        minY = std::min(minY, v.y); maxY = std::max(maxY, v.y);
        minZ = std::min(minZ, v.z); maxZ = std::max(maxZ, v.z);
    }

    float maxDim = std::max({ maxX - minX, maxY - minY, maxZ - minZ });
    float centerX = (maxX + minX) / 2.0f;
    float centerY = (maxY + minY) / 2.0f;
    float centerZ = (maxZ + minZ) / 2.0f;

    for (auto& v : vertices) {
        v.x = (v.x - centerX) / maxDim * 2.0f; // 缩放到 -1 ~ 1 范围
        v.y = (v.y - centerY) / maxDim * 2.0f;
        v.z = (v.z - centerZ) / maxDim * 2.0f;
    }
}

void loadOBJ(const char* path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        printf("错误: 无法打开文件 %s，将显示默认茶壶。\n", path);
        fileLoaded = false;
        return;
    }
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string prefix;
        ss >> prefix;
        if (prefix == "v") {
            Vertex v; ss >> v.x >> v.y >> v.z;
            vertices.push_back(v);
        }
        else if (prefix == "f") {
            Face f; std::string vStr;
            while (ss >> vStr) {
                int idx = std::stoi(vStr.substr(0, vStr.find('/')));
                f.vIndices.push_back(idx - 1);
            }
            faces.push_back(f);
        }
    }
    normalizeModel();
    fileLoaded = true;
    printf("成功加载模型: %d 顶点\n", (int)vertices.size());
}

void init() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glShadeModel(GL_SMOOTH);
    GLfloat lightPos[] = { 5.0f, 5.0f, 5.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glEnable(GL_COLOR_MATERIAL);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    glTranslatef(0, 0, -4);

    glRotatef(angleX, 1, 0, 0);
    glRotatef(angleY, 0, 1, 0);

    if (isWireframe) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glDisable(GL_LIGHTING);
        glColor3f(0.0, 1.0, 0.0);
    }
    else {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glEnable(GL_LIGHTING);
        glColor3f(0.8, 0.4, 0.1);
    }

    if (fileLoaded) {
        for (auto& face : faces) {
            glBegin(GL_POLYGON);
            glNormal3f(0, 0, 1); // 暂时给个固定法线，保证有光感
            for (int idx : face.vIndices)
                glVertex3f(vertices[idx].x, vertices[idx].y, vertices[idx].z);
            glEnd();
        }
    }
    else {
        glutSolidTeapot(1.0); // 没加载成功就画茶壶
    }
    glutSwapBuffers();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)w / h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        isDragging = true; lastX = x; lastY = y;
    }
    else isDragging = false;
}

void motion(int x, int y) {
    if (isDragging) {
        angleY += (x - lastX) * 0.5f; // 左右转
        angleX += (y - lastY) * 0.5f; // 上下转
        lastX = x; lastY = y;
        glutPostRedisplay();
    }
}

void keyboard(unsigned char key, int x, int y) {
    if (key == ' ') isWireframe = !isWireframe;
    if (key == 27) exit(0);
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("OBJ Viewer - Press Space to Toggle");
    init();
    loadOBJ("test.obj"); // 把你的模型改名为 test.obj
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}