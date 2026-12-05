
#include <GL/glut.h>

float moveLight = 0.0;

// Building border dimensions
float left = -0.4;
float right = 0.4;
float bottom = -0.6;
float top = 0.5;

// Total perimeter = 3.8
float perimeter = 3.8;
int neonColor = 0;

// Find position on building border
void getPosition(float distance, float &x, float &y)
{
    while(distance >= perimeter)
        distance -= perimeter;

    // Bottom side
    if(distance <= 0.8)
    {
        x = left + distance;
        y = bottom;
    }
    // Right side
    else if(distance <= 1.9)
    {
        x = right;
        y = bottom + (distance - 0.8);
    }
    // Top side
    else if(distance <= 2.7)
    {
        x = right - (distance - 1.9);
        y = top;
    }
    // Left side
    else
    {
        x = left;
        y = top - (distance - 2.7);
    }
}

// Draw building
void drawBuilding()
{
    // Building body
    glColor3f(0.12, 0.12, 0.18);

    glBegin(GL_QUADS);
        glVertex2f(left, bottom);
        glVertex2f(right, bottom);
        glVertex2f(right, top);
        glVertex2f(left, top);
    glEnd();

    // Windows
    glColor3f(1.0, 0.75, 0.2);

    for(float x = -0.28; x <= 0.2; x += 0.2)
    {
        for(float y = -0.4; y <= 0.3; y += 0.25)
        {
            glBegin(GL_QUADS);
                glVertex2f(x, y);
                glVertex2f(x + 0.08, y);
                glVertex2f(x + 0.08, y + 0.12);
                glVertex2f(x, y + 0.12);
            glEnd();
        }
    }

    // Static border
    glLineWidth(2);
    glColor3f(0.0, 0.25, 0.35);

    glBegin(GL_LINE_LOOP);
        glVertex2f(left, bottom);
        glVertex2f(right, bottom);
        glVertex2f(right, top);
        glVertex2f(left, top);
    glEnd();
}

// Moving neon strip
void drawNeon()
{
    float x, y;

    // Neon covers 70% of the border
    float neonLength = perimeter * 0.98;

    // Soft outer glow
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

   // Glow color
glLineWidth(4);

if(neonColor == 0)
    glColor4f(0.10, 0.25, 1.0, 0.20);

else if(neonColor == 1)
    glColor4f(1.0, 0.05, 0.55, 0.20);

else
    glColor4f(0.0, 1.0, 0.25, 0.20);

    glBegin(GL_LINE_STRIP);

    for(int i = 0; i <= 150; i++)
    {
        float distance = moveLight + neonLength * i / 150.0;

        getPosition(distance, x, y);
        glVertex2f(x, y);
    }

    glEnd();

    // Thin bright neon
   glLineWidth(1.8);

if(neonColor == 0)
    glColor4f(0.25, 0.45, 1.0, 1.0);

else if(neonColor == 1)
    glColor4f(1.0, 0.15, 0.65, 1.0);

else
    glColor4f(0.1, 1.0, 0.35, 1.0);

    glBegin(GL_LINE_STRIP);

    for(int i = 0; i <= 150; i++)
    {
        float distance = moveLight + neonLength * i / 150.0;

        getPosition(distance, x, y);
        glVertex2f(x, y);
    }

    glEnd();

    glDisable(GL_BLEND);
}
void mouse(int button, int state, int x, int y)
{
    if(button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        neonColor++;

        if(neonColor == 3)
            neonColor = 0;

        glutPostRedisplay();
    }
}

// Display
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawBuilding();
    drawNeon();

    glutSwapBuffers();
}

// Animation
void update(int value)
{
    moveLight += 0.002;

    if(moveLight >= perimeter)
        moveLight = 0.0;

    glutPostRedisplay();

    glutTimerFunc(16, update, 0);
}

// Initialization
void init()
{
    glClearColor(0.02, 0.02, 0.08, 1.0);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(-1, 1, -1, 1);
}

// Main
int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);

    glutCreateWindow("Slow Moving Neon Building");

    init();

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutTimerFunc(0, update, 0);

    glutMainLoop();

    return 0;
}
