// MINI DOOM (Educational Starter Engine)
// Debian + OpenGL (GLUT)
// Raycasting FPS base + collision + minimap + improved init

#include <GL/glut.h>
#include <cmath>
#include <vector>
#include <iostream>

// ---------------- WORLD MAP ----------------
int mapW = 10;
int mapH = 10;

int worldMap[10][10] = {
    {1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,1},
    {1,0,1,0,1,0,1,0,0,1},
    {1,0,1,0,0,0,1,0,0,1},
    {1,0,0,0,1,0,0,0,0,1},
    {1,0,1,0,1,0,1,0,0,1},
    {1,0,0,0,0,0,0,0,0,1},
    {1,0,1,1,1,1,0,1,0,1},
    {1,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1}
};

// ---------------- PLAYER ----------------
float px = 2.5f, py = 2.5f;
float pa = 0.0f;

float fov = 3.14159f / 3.0f;
float depth = 16.0f;

bool keys[256];

// ---------------- COLLISION ----------------
bool isWall(float x, float y) {
    if (x < 0 || x >= mapW || y < 0 || y >= mapH)
        return true;
    return worldMap[(int)y][(int)x] == 1;
}

// ---------------- INIT ----------------
void init() {
    glClearColor(0.05f, 0.05f, 0.08f, 1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, 800.0 / 600.0, 0.1, 1000.0);

    glMatrixMode(GL_MODELVIEW);

    std::cout << "Mini Doom initialized\n";
}

// ---------------- MINIMAP ----------------
void drawMap() {
    for (int y = 0; y < mapH; y++) {
        for (int x = 0; x < mapW; x++) {
            if (worldMap[y][x] == 1)
                glColor3f(1, 1, 1);
            else
                glColor3f(0.2f, 0.2f, 0.2f);

            glBegin(GL_QUADS);
            glVertex2f(x * 10, y * 10);
            glVertex2f(x * 10 + 10, y * 10);
            glVertex2f(x * 10 + 10, y * 10 + 10);
            glVertex2f(x * 10, y * 10 + 10);
            glEnd();
        }
    }

    glColor3f(1, 0, 0);
    glPointSize(5);
    glBegin(GL_POINTS);
    glVertex2f(px * 10, py * 10);
    glEnd();
}

// ---------------- RAYCAST ----------------
void draw3D() {
    for (int x = 0; x < 800; x++) {
        float rayAngle = (pa - fov / 2.0f) + ((float)x / 800.0f) * fov;

        float dist = 0;
        bool hit = false;

        float eyeX = sinf(rayAngle);
        float eyeY = cosf(rayAngle);

        while (!hit && dist < depth) {
            dist += 0.05f;

            float testX = px + eyeX * dist;
            float testY = py + eyeY * dist;

            if (isWall(testX, testY)) {
                hit = true;
            }
        }

        int ceiling = (int)(300 - 300 / dist);
        int floor = 600 - ceiling;

        float shade = 1.0f / (dist * 0.2f);
        if (shade > 1) shade = 1;

        glColor3f(shade, shade * 0.4f, 0);

        glBegin(GL_LINES);
        glVertex2i(x, ceiling);
        glVertex2i(x, floor);
        glEnd();
    }
}

// ---------------- UPDATE ----------------
void update(int) {
    float moveSpeed = 0.08f;
    float rotSpeed = 0.04f;

    if (keys['a']) pa -= rotSpeed;
    if (keys['d']) pa += rotSpeed;

    if (keys['w']) {
        float nx = px + sinf(pa) * moveSpeed;
        float ny = py + cosf(pa) * moveSpeed;
        if (!isWall(nx, ny)) {
            px = nx;
            py = ny;
        }
    }

    if (keys['s']) {
        float nx = px - sinf(pa) * moveSpeed;
        float ny = py - cosf(pa) * moveSpeed;
        if (!isWall(nx, ny)) {
            px = nx;
            py = ny;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

// ---------------- DISPLAY ----------------
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    draw3D();

    // minimap overlay
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 800, 0, 600);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    drawMap();

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glutSwapBuffers();
}

// ---------------- INPUT ----------------
void keyDown(unsigned char key, int, int) {
    keys[key] = true;
}

void keyUp(unsigned char key, int, int) {
    keys[key] = false;
}

// ---------------- MAIN ----------------
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Mini Doom Extended");

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyDown);
    glutKeyboardUpFunc(keyUp);
    glutTimerFunc(16, update, 0);

    glutMainLoop();
}
