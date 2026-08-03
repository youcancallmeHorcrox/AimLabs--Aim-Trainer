
#include <GL/freeglut.h>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <string>
#include <cmath>

using namespace std;

struct Target {
    float x, y;
    float radius;
    float speedX, speedY;
};

vector<Target> targets;

int score = 0;
int misses = 0;
int gameTime = 60;
bool gameOver = false;

int windowWidth = 1000;
int windowHeight = 700;

void drawText(float x, float y, string text) {
    glRasterPos2f(x, y);
    for(char c : text)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
}

void drawCircle(float cx, float cy, float r) {
    glBegin(GL_TRIANGLE_FAN);

    for(int i = 0; i <= 100; i++) {
        float angle = 2.0f * 3.1416f * i / 100;
        float x = r * cos(angle);
        float y = r * sin(angle);

        glVertex2f(cx + x, cy + y);
    }

    glEnd();
}

void spawnTarget() {
    Target t;

    t.x = rand() % 900 + 50;
    t.y = rand() % 600 + 50;

    t.radius = 30;

    t.speedX = (rand() % 5 + 1) * 0.5f;
    t.speedY = (rand() % 5 + 1) * 0.5f;

    if(rand() % 2)
        t.speedX *= -1;

    if(rand() % 2)
        t.speedY *= -1;

    targets.push_back(t);
}

void display() {

    glClear(GL_COLOR_BUFFER_BIT);

    if(!gameOver) {

        for(auto &t : targets) {

            glColor3f(1.0f, 0.0f, 0.0f);
            drawCircle(t.x, t.y, t.radius);

            glColor3f(1.0f, 1.0f, 1.0f);
            drawCircle(t.x, t.y, t.radius * 0.6f);

            glColor3f(1.0f, 0.0f, 0.0f);
            drawCircle(t.x, t.y, t.radius * 0.3f);
        }

        glColor3f(1,1,1);

        drawText(20, 660, "Score: " + to_string(score));
        drawText(20, 630, "Misses: " + to_string(misses));
        drawText(20, 600, "Time: " + to_string(gameTime));
    }
    else {

        glColor3f(1,1,1);

        drawText(420, 400, "GAME OVER");
        drawText(420, 350, "Final Score: " + to_string(score));
        drawText(420, 300, "Misses: " + to_string(misses));
        drawText(350, 220, "Press R to Restart or ESC to Exit");
    }

    glutSwapBuffers();
}

void update(int value) {

    if(!gameOver) {

        for(auto &t : targets) {

            t.x += t.speedX;
            t.y += t.speedY;

            if(t.x - t.radius < 0 || t.x + t.radius > windowWidth)
                t.speedX *= -1;

            if(t.y - t.radius < 0 || t.y + t.radius > windowHeight)
                t.speedY *= -1;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void timer(int value) {

    if(!gameOver) {

        gameTime--;

        if(gameTime <= 0)
            gameOver = true;

        glutTimerFunc(1000, timer, 0);
    }
}

void mouseClick(int button, int state, int x, int y) {

    if(gameOver)
        return;

    if(button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {

        y = windowHeight - y;

        bool hit = false;

        for(auto &t : targets) {

            float dx = x - t.x;
            float dy = y - t.y;

            float distance = sqrt(dx * dx + dy * dy);

            if(distance <= t.radius) {

                score++;

                t.x = rand() % 900 + 50;
                t.y = rand() % 600 + 50;

                hit = true;
                break;
            }
        }

        if(!hit)
            misses++;
    }
}

void keyboard(unsigned char key, int x, int y) {

    if(key == 27)
        exit(0);

    if(key == 'r' || key == 'R') {

        score = 0;
        misses = 0;
        gameTime = 60;
        gameOver = false;

        targets.clear();

        for(int i = 0; i < 5; i++)
            spawnTarget();

        glutTimerFunc(1000, timer, 0);
    }
}

void init() {

    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0, windowWidth, 0, windowHeight);

    for(int i = 0; i < 5; i++)
        spawnTarget();
}

int main(int argc, char** argv) {

    srand(time(0));

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(windowWidth, windowHeight);

    glutCreateWindow("AimLabs Style Aim Trainer");

    init();

    glutDisplayFunc(display);
    glutMouseFunc(mouseClick);
    glutKeyboardFunc(keyboard);

    glutTimerFunc(16, update, 0);
    glutTimerFunc(1000, timer, 0);

    glutMainLoop();

    return 0;
}
