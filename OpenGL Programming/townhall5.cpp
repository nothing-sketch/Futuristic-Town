#include <GL/glut.h>
#include <math.h>

/* ---------------- variables ---------------- */
int night = 0;                 /* 0 = day , 1 = night  (D key / N key) */
float light = 1.0;             /* 1.0 in day , 0.35 in night : every normal colour is multiplied by this */

float carX = 0, carSpeed = 0.1;        /* car position and speed          */
float trainX = 0, trainSpeed = 0.1;    /* train position and speed        */
float cloud1 = 0, cloud2 = 0, cloud3 = 0;   /* cloud positions (3 clouds, 3 speeds) */
float treeTime = 0, treeAngle1 = 0, treeAngle2 = 0;   /* tree sway */
float doorOpen = 0;            /* how much the shop doors are open (0 to 2) */
int doorWant = 0;              /* 0 = want closed , 1 = want open */
float wr, wg, wb;              /* window colour */

int neonIndex[5] = {0, 1, 2, 3, 4};      /* neon colour of the 5 buildings */
float neonTable[6][3] = { {1, 0.2, 0.7}, {0.2, 1, 1}, {0.3, 1, 0.3}, {1, 1, 0.2}, {1, 0.5, 0.1}, {0.7, 0.3, 1} };

/* ---------------- helper functions ---------------- */

/* normal colour (becomes darker at night) */
void color(float r, float g, float b)
{
    glColor3f(r * light, g * light, b * light);
}

/* colour which glows at night (lamp, windows) : day colour, night colour */
void colorNight(float dr, float dg, float db, float nr, float ng, float nb)
{
    if (night == 1)
        glColor3f(nr, ng, nb);
    else
        glColor3f(dr, dg, db);
}

/* neon colour of building number b */
void neonColor(int b)
{
    glColor3f(neonTable[neonIndex[b]][0], neonTable[neonIndex[b]][1], neonTable[neonIndex[b]][2]);
}

/* colour of the left building windows. n = window number (different colours at night) */
void windowColor(int n)
{
    if (night == 0)
    {
        wr = 0.42; wg = 0.52; wb = 0.62;
    }
    else if (n % 4 == 0)
    {
        wr = 1.0; wg = 0.85; wb = 0.4;
    }
    else if (n % 4 == 1)
    {
        wr = 0.5; wg = 0.9; wb = 1.0;
    }
    else if (n % 4 == 2)
    {
        wr = 1.0; wg = 0.6; wb = 0.3;
    }
    else
    {
        wr = 0.85; wg = 0.5; wb = 0.95;
    }
}

void rect(float x1, float y1, float x2, float y2, float r, float g, float b)
{
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
        glVertex2f(x1, y1);
        glVertex2f(x2, y1);
        glVertex2f(x2, y2);
        glVertex2f(x1, y2);
    glEnd();

    glColor3f(0.1, 0.1, 0.1);              /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(x1, y1);
        glVertex2f(x2, y1);
        glVertex2f(x2, y2);
        glVertex2f(x1, y2);
    glEnd();
}

/* circle (becomes darker at night) */
void circle(float cx, float cy, float rad, float r, float g, float b)
{
    glBegin(GL_POLYGON);
    for(int i = 0; i < 200; i++)
    {
        color(r, g, b);

        float pi = 3.1416;
        float A = (i * 2 * pi) / 200;

        float x = rad * cos(A);
        float y = rad * sin(A);

        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}

/* circle with fixed colour (sun, moon) */
void litCircle(float cx, float cy, float rad, float r, float g, float b)
{
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);
    for(int i = 0; i < 200; i++)
    {
        float pi = 3.1416;
        float A = (i * 2 * pi) / 200;

        glVertex2f(cx + rad * cos(A), cy + rad * sin(A));
    }
    glEnd();
}

/* Sun / Moon and clouds */
void drawSky()
{
    if (night == 1)
    {
        litCircle(34.41, 38.1, 2.51, 0.9, 0.9, 0.8);
        litCircle(35.5, 38.8, 2.2, 0.04, 0.05, 0.12);
    }
    else
    {
        litCircle(34.41, 38.1, 2.51, 0.9, 0.82, 0.5);
    }
    glPushMatrix();
    glTranslatef(cloud1, 0, 0);
    circle(-11.45, 35.6, 1.29, 0.91, 0.93, 0.95);
    circle(-10.11, 36.71, 1.18, 0.91, 0.93, 0.95);
    circle(-8.33, 35.9, 1.15, 0.91, 0.93, 0.95);
    circle(-9.81, 34.86, 0.96, 0.91, 0.93, 0.95);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(cloud2, 0, 0);
    circle(9.71, 35.99, 1.03, 0.91, 0.93, 0.95);
    circle(10.74, 37.24, 0.91, 0.91, 0.93, 0.95);
    circle(12.34, 37.52, 0.92, 0.91, 0.93, 0.95);
    circle(13.37, 36.25, 1.08, 0.91, 0.93, 0.95);
    circle(11.59, 35.97, 0.95, 0.91, 0.93, 0.95);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(cloud3, 0, 0);
    circle(25.2, 41.47, 1.17, 0.91, 0.93, 0.95);
    circle(26.95, 40.96, 0.96, 0.91, 0.93, 0.95);
    circle(24.95, 39.43, 1.27, 0.91, 0.93, 0.95);
    circle(26.83, 39.4, 1.16, 0.91, 0.93, 0.95);
    circle(28.03, 40.41, 0.96, 0.91, 0.93, 0.95);
    circle(23.48, 40.69, 1.36, 0.91, 0.93, 0.95);
    glPopMatrix();
}

/* Buildings */
void drawBuildings()
{
    color(0.6, 0.55, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(-5.0, 1.4);
        glVertex2f(-5.0, 26.0);
        glVertex2f(-2.0, 27.0);
        glVertex2f(-2.0, 1.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(-5.0, 1.4);
        glVertex2f(-5.0, 26.0);
        glVertex2f(-2.0, 27.0);
        glVertex2f(-2.0, 1.4);
    glEnd();
    color(0.6, 0.55, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(-2.0, 1.4);
        glVertex2f(-2.0, 27.0);
        glVertex2f(2.0, 27.0);
        glVertex2f(2.0, 1.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(-2.0, 1.4);
        glVertex2f(-2.0, 27.0);
        glVertex2f(2.0, 27.0);
        glVertex2f(2.0, 1.4);
    glEnd();
    /* neon strip */
    neonColor(1);
    glLineWidth(3 + 3 * night);
    glBegin(GL_LINE_LOOP);
        glVertex2f(-5.0, 1.4);
        glVertex2f(-5.0, 26.0);
        glVertex2f(-2.0, 27.0);
        glVertex2f(2.0, 27.0);
        glVertex2f(2.0, 1.4);
    glEnd();
    glLineWidth(1);
    color(0.52, 0.68, 0.74);
    glBegin(GL_POLYGON);
        glVertex2f(6.5, 1.4);
        glVertex2f(6.5, 23.0);
        glVertex2f(8.5, 23.5);
        glVertex2f(8.5, 1.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(6.5, 1.4);
        glVertex2f(6.5, 23.0);
        glVertex2f(8.5, 23.5);
        glVertex2f(8.5, 1.4);
    glEnd();
    color(0.5, 0.54, 0.58);
    glBegin(GL_POLYGON);
        glVertex2f(9.5, 26.5);
        glVertex2f(9.5, 28.5);
        glVertex2f(12.5, 28.5);
        glVertex2f(12.5, 1.4);
        glVertex2f(8.5, 1.4);
        glVertex2f(8.5, 23.5);
        glVertex2f(7.5, 23.25);
        glVertex2f(7.5, 26.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(9.5, 26.5);
        glVertex2f(9.5, 28.5);
        glVertex2f(12.5, 28.5);
        glVertex2f(12.5, 1.4);
        glVertex2f(8.5, 1.4);
        glVertex2f(8.5, 23.5);
        glVertex2f(7.5, 23.25);
        glVertex2f(7.5, 26.0);
    glEnd();
    color(0.52, 0.68, 0.74);
    glBegin(GL_POLYGON);
        glVertex2f(10.0, 1.4);
        glVertex2f(10.0, 25.0);
        glVertex2f(14.0, 24.0);
        glVertex2f(14.0, 1.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(10.0, 1.4);
        glVertex2f(10.0, 25.0);
        glVertex2f(14.0, 24.0);
        glVertex2f(14.0, 1.4);
    glEnd();
    /* neon strip */
    neonColor(2);
    glLineWidth(3 + 3 * night);
    glBegin(GL_LINE_LOOP);
        glVertex2f(6.5, 1.4);
        glVertex2f(6.5, 23.0);
        glVertex2f(7.5, 23.25);
        glVertex2f(7.5, 26.0);
        glVertex2f(9.5, 26.5);
        glVertex2f(9.5, 28.5);
        glVertex2f(12.5, 28.5);
        glVertex2f(12.5, 24.38);
        glVertex2f(14.0, 24.0);
        glVertex2f(14.0, 1.4);
    glEnd();
    glLineWidth(1);
    color(0.58, 0.5, 0.46);
    glBegin(GL_POLYGON);
        glVertex2f(16.0, 1.4);
        glVertex2f(20.0, 1.4);
        glVertex2f(20.0, 22.0);
        glVertex2f(16.0, 22.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(16.0, 1.4);
        glVertex2f(20.0, 1.4);
        glVertex2f(20.0, 22.0);
        glVertex2f(16.0, 22.0);
    glEnd();
    color(0.58, 0.5, 0.46);
    glBegin(GL_POLYGON);
        glVertex2f(20.0, 22.0);
        glVertex2f(18.0, 22.0);
        glVertex2f(18.0, 28.0);
        glVertex2f(26.0, 28.0);
        glVertex2f(26.0, 22.0);
        glVertex2f(24.0, 22.0);
        glVertex2f(24.0, 1.4);
        glVertex2f(20.0, 1.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(20.0, 22.0);
        glVertex2f(18.0, 22.0);
        glVertex2f(18.0, 28.0);
        glVertex2f(26.0, 28.0);
        glVertex2f(26.0, 22.0);
        glVertex2f(24.0, 22.0);
        glVertex2f(24.0, 1.4);
        glVertex2f(20.0, 1.4);
    glEnd();
    color(0.58, 0.5, 0.46);
    glBegin(GL_POLYGON);
        glVertex2f(24.0, 1.4);
        glVertex2f(28.0, 1.4);
        glVertex2f(28.0, 22.0);
        glVertex2f(24.0, 22.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(24.0, 1.4);
        glVertex2f(28.0, 1.4);
        glVertex2f(28.0, 22.0);
        glVertex2f(24.0, 22.0);
    glEnd();
    /* neon strip */
    neonColor(3);
    glLineWidth(3 + 3 * night);
    glBegin(GL_LINE_LOOP);
        glVertex2f(16.0, 1.4);
        glVertex2f(16.0, 22.0);
        glVertex2f(18.0, 22.0);
        glVertex2f(18.0, 28.0);
        glVertex2f(26.0, 28.0);
        glVertex2f(26.0, 22.0);
        glVertex2f(28.0, 22.0);
        glVertex2f(28.0, 1.4);
    glEnd();
    glLineWidth(1);
    windowColor(0);
    rect(-1.5, 5.5, -0.5, 6.5, wr, wg, wb);
    windowColor(1);
    rect(-1.5, 9.5, -0.5, 10.5, wr, wg, wb);
    windowColor(2);
    rect(-1.5, 11.5, -0.5, 12.5, wr, wg, wb);
    windowColor(3);
    rect(-1.5, 15.5, -0.5, 16.5, wr, wg, wb);
    windowColor(4);
    rect(-1.5, 17.5, -0.5, 18.5, wr, wg, wb);
    windowColor(5);
    rect(-1.5, 19.5, -0.5, 20.5, wr, wg, wb);
    windowColor(6);
    rect(-1.5, 21.5, -0.5, 22.5, wr, wg, wb);
    windowColor(7);
    rect(-1.5, 23.5, -0.5, 24.5, wr, wg, wb);
    windowColor(8);
    rect(-1.5, 25.5, -0.5, 26.5, wr, wg, wb);
    windowColor(9);
    rect(0.5, 5.5, 1.5, 6.5, wr, wg, wb);
    windowColor(10);
    rect(0.5, 7.5, 1.5, 8.5, wr, wg, wb);
    windowColor(11);
    rect(0.5, 9.5, 1.5, 10.5, wr, wg, wb);
    windowColor(12);
    rect(0.5, 11.5, 1.5, 12.5, wr, wg, wb);
    windowColor(13);
    rect(0.5, 15.5, 1.5, 16.5, wr, wg, wb);
    windowColor(14);
    rect(0.5, 17.5, 1.5, 18.5, wr, wg, wb);
    windowColor(15);
    rect(0.5, 19.5, 1.5, 20.5, wr, wg, wb);
    windowColor(16);
    rect(0.5, 21.5, 1.5, 22.5, wr, wg, wb);
    windowColor(17);
    rect(0.5, 23.5, 1.5, 24.5, wr, wg, wb);
    windowColor(18);
    rect(0.5, 25.5, 1.5, 26.5, wr, wg, wb);
}

/* Two new buildings (left and right) */
void drawNewBuildings()
{
    color(0.55, 0.58, 0.52);
    glBegin(GL_POLYGON);
        glVertex2f(-11.0, 1.4);
        glVertex2f(-15.0, 1.4);
        glVertex2f(-15.0, 26.0);
        glVertex2f(-14.31, 25.88);
        glVertex2f(-13.61, 25.9);
        glVertex2f(-12.93, 26.07);
        glVertex2f(-12.3, 26.39);
        glVertex2f(-11.75, 26.83);
        glVertex2f(-11.31, 27.37);
        glVertex2f(-11.0, 28.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(-11.0, 1.4);
        glVertex2f(-15.0, 1.4);
        glVertex2f(-15.0, 26.0);
        glVertex2f(-14.31, 25.88);
        glVertex2f(-13.61, 25.9);
        glVertex2f(-12.93, 26.07);
        glVertex2f(-12.3, 26.39);
        glVertex2f(-11.75, 26.83);
        glVertex2f(-11.31, 27.37);
        glVertex2f(-11.0, 28.0);
    glEnd();
    color(0.5, 0.52, 0.58);
    glBegin(GL_POLYGON);
        glVertex2f(-11.0, 1.4);
        glVertex2f(-11.0, 28.0);
        glVertex2f(-10.77, 27.17);
        glVertex2f(-10.4, 26.4);
        glVertex2f(-9.91, 25.7);
        glVertex2f(-9.3, 25.09);
        glVertex2f(-8.6, 24.6);
        glVertex2f(-7.83, 24.23);
        glVertex2f(-7.0, 24.0);
        glVertex2f(-7.0, 1.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(-11.0, 1.4);
        glVertex2f(-11.0, 28.0);
        glVertex2f(-10.77, 27.17);
        glVertex2f(-10.4, 26.4);
        glVertex2f(-9.91, 25.7);
        glVertex2f(-9.3, 25.09);
        glVertex2f(-8.6, 24.6);
        glVertex2f(-7.83, 24.23);
        glVertex2f(-7.0, 24.0);
        glVertex2f(-7.0, 1.4);
    glEnd();
    /* neon strip */
    neonColor(0);
    glLineWidth(3 + 3 * night);
    glBegin(GL_LINE_LOOP);
        glVertex2f(-15.0, 1.4);
        glVertex2f(-15.0, 26.0);
        glVertex2f(-14.31, 25.88);
        glVertex2f(-13.61, 25.9);
        glVertex2f(-12.93, 26.07);
        glVertex2f(-12.3, 26.39);
        glVertex2f(-11.75, 26.83);
        glVertex2f(-11.31, 27.37);
        glVertex2f(-11.0, 28.0);
        glVertex2f(-10.77, 27.17);
        glVertex2f(-10.4, 26.4);
        glVertex2f(-9.91, 25.7);
        glVertex2f(-9.3, 25.09);
        glVertex2f(-8.6, 24.6);
        glVertex2f(-7.83, 24.23);
        glVertex2f(-7.0, 24.0);
        glVertex2f(-7.0, 1.4);
    glEnd();
    glLineWidth(1);
    color(0.56, 0.54, 0.6);
    glBegin(GL_POLYGON);
        glVertex2f(40.0, 1.4);
        glVertex2f(40.0, 26.0);
        glVertex2f(32.0, 22.0);
        glVertex2f(34.0, 1.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(40.0, 1.4);
        glVertex2f(40.0, 26.0);
        glVertex2f(32.0, 22.0);
        glVertex2f(34.0, 1.4);
    glEnd();
    color(0.62, 0.58, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(31.0, 1.4);
        glVertex2f(31.0, 20.0);
        glVertex2f(38.0, 18.0);
        glVertex2f(34.0, 1.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(31.0, 1.4);
        glVertex2f(31.0, 20.0);
        glVertex2f(38.0, 18.0);
        glVertex2f(34.0, 1.4);
    glEnd();
    /* neon strip */
    neonColor(4);
    glLineWidth(3 + 3 * night);
    glBegin(GL_LINE_LOOP);
        glVertex2f(40.0, 1.4);
        glVertex2f(40.0, 26.0);
        glVertex2f(32.0, 22.0);
        glVertex2f(34.0, 1.4);
    glEnd();
    glLineWidth(1);
    /* neon strip */
    neonColor(4);
    glLineWidth(3 + 3 * night);
    glBegin(GL_LINE_LOOP);
        glVertex2f(31.0, 1.4);
        glVertex2f(31.0, 20.0);
        glVertex2f(38.0, 18.0);
        glVertex2f(34.0, 1.4);
    glEnd();
    glLineWidth(1);
}

/* Billboard */
void drawBillboard()
{
    color(0.0, 0.0, 0.0);
    glBegin(GL_POLYGON);
        glVertex2f(18.8, 28.0);
        glVertex2f(19.2, 28.0);
        glVertex2f(19.2, 30.2);
        glVertex2f(18.8, 30.2);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(18.8, 28.0);
        glVertex2f(19.2, 28.0);
        glVertex2f(19.2, 30.2);
        glVertex2f(18.8, 30.2);
    glEnd();
    color(0.0, 0.0, 0.0);
    glBegin(GL_POLYGON);
        glVertex2f(18.8, 30.2);
        glVertex2f(19.2, 30.2);
        glVertex2f(19.6, 30.4);
        glVertex2f(19.6, 30.6);
        glVertex2f(18.4, 30.6);
        glVertex2f(18.4, 30.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(18.8, 30.2);
        glVertex2f(19.2, 30.2);
        glVertex2f(19.6, 30.4);
        glVertex2f(19.6, 30.6);
        glVertex2f(18.4, 30.6);
        glVertex2f(18.4, 30.4);
    glEnd();
    color(0.0, 0.0, 0.0);
    glBegin(GL_POLYGON);
        glVertex2f(24.8, 28.0);
        glVertex2f(25.2, 28.0);
        glVertex2f(25.2, 30.2);
        glVertex2f(24.8, 30.2);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(24.8, 28.0);
        glVertex2f(25.2, 28.0);
        glVertex2f(25.2, 30.2);
        glVertex2f(24.8, 30.2);
    glEnd();
    color(0.0, 0.0, 0.0);
    glBegin(GL_POLYGON);
        glVertex2f(24.8, 30.2);
        glVertex2f(25.2, 30.2);
        glVertex2f(25.6, 30.4);
        glVertex2f(25.6, 30.6);
        glVertex2f(24.4, 30.6);
        glVertex2f(24.4, 30.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(24.8, 30.2);
        glVertex2f(25.2, 30.2);
        glVertex2f(25.6, 30.4);
        glVertex2f(25.6, 30.6);
        glVertex2f(24.4, 30.6);
        glVertex2f(24.4, 30.4);
    glEnd();
    color(0.0, 0.0, 0.0);
    glBegin(GL_POLYGON);
        glVertex2f(17.0, 30.6);
        glVertex2f(27.0, 30.6);
        glVertex2f(27.0, 34.0);
        glVertex2f(17.0, 34.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(17.0, 30.6);
        glVertex2f(27.0, 30.6);
        glVertex2f(27.0, 34.0);
        glVertex2f(17.0, 34.0);
    glEnd();
    color(0.8, 0.78, 0.68);
    glBegin(GL_POLYGON);
        glVertex2f(17.4, 31.0);
        glVertex2f(26.6, 31.0);
        glVertex2f(26.6, 33.6);
        glVertex2f(17.4, 33.6);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(17.4, 31.0);
        glVertex2f(26.6, 31.0);
        glVertex2f(26.6, 33.6);
        glVertex2f(17.4, 33.6);
    glEnd();
}

/* Car (moves horizontally) */
void drawCar()
{
    glPushMatrix();
    glTranslatef(carX, 0, 0);
    color(0.55, 0.3, 0.3);
    glBegin(GL_POLYGON);
        glVertex2f(7.0, 31.0);
        glVertex2f(7.77, 31.79);
        glVertex2f(7.82, 32.3);
        glVertex2f(5.55, 32.59);
        glVertex2f(1.98, 32.6);
        glVertex2f(0.98, 32.35);
        glVertex2f(1.0, 31.42);
        glVertex2f(1.8, 30.97);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(7.0, 31.0);
        glVertex2f(7.77, 31.79);
        glVertex2f(7.82, 32.3);
        glVertex2f(5.55, 32.59);
        glVertex2f(1.98, 32.6);
        glVertex2f(0.98, 32.35);
        glVertex2f(1.0, 31.42);
        glVertex2f(1.8, 30.97);
    glEnd();
    color(0.45, 0.25, 0.25);
    glBegin(GL_POLYGON);
        glVertex2f(1.98, 32.6);
        glVertex2f(3.0, 33.59);
        glVertex2f(4.95, 33.59);
        glVertex2f(5.55, 32.59);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(1.98, 32.6);
        glVertex2f(3.0, 33.59);
        glVertex2f(4.95, 33.59);
        glVertex2f(5.55, 32.59);
    glEnd();
    colorNight(0.65, 0.8, 0.86, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(2.12, 32.65);
        glVertex2f(3.02, 33.54);
        glVertex2f(3.94, 33.54);
        glVertex2f(3.95, 32.65);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(2.12, 32.65);
        glVertex2f(3.02, 33.54);
        glVertex2f(3.94, 33.54);
        glVertex2f(3.95, 32.65);
    glEnd();
    colorNight(0.65, 0.8, 0.86, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(4.08, 32.65);
        glVertex2f(4.06, 33.54);
        glVertex2f(4.92, 33.55);
        glVertex2f(5.45, 32.65);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(4.08, 32.65);
        glVertex2f(4.06, 33.54);
        glVertex2f(4.92, 33.55);
        glVertex2f(5.45, 32.65);
    glEnd();
    color(0.15, 0.15, 0.15);
    glBegin(GL_POLYGON);
        glVertex2f(2.2, 30.8);
        glVertex2f(3.8, 30.8);
        glVertex2f(3.8, 31.2);
        glVertex2f(2.2, 31.2);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(2.2, 30.8);
        glVertex2f(3.8, 30.8);
        glVertex2f(3.8, 31.2);
        glVertex2f(2.2, 31.2);
    glEnd();
    color(0.15, 0.15, 0.15);
    glBegin(GL_POLYGON);
        glVertex2f(5.0, 30.8);
        glVertex2f(6.6, 30.8);
        glVertex2f(6.6, 31.2);
        glVertex2f(5.0, 31.2);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(5.0, 30.8);
        glVertex2f(6.6, 30.8);
        glVertex2f(6.6, 31.2);
        glVertex2f(5.0, 31.2);
    glEnd();
    color(0.15, 0.15, 0.15);
    glBegin(GL_POLYGON);
        glVertex2f(2.1, 32.4);
        glVertex2f(2.5, 32.4);
        glVertex2f(2.5, 32.5);
        glVertex2f(2.1, 32.5);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(2.1, 32.4);
        glVertex2f(2.5, 32.4);
        glVertex2f(2.5, 32.5);
        glVertex2f(2.1, 32.5);
    glEnd();
    color(0.15, 0.15, 0.15);
    glBegin(GL_POLYGON);
        glVertex2f(4.1, 32.4);
        glVertex2f(4.5, 32.4);
        glVertex2f(4.5, 32.5);
        glVertex2f(4.1, 32.5);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(4.1, 32.4);
        glVertex2f(4.5, 32.4);
        glVertex2f(4.5, 32.5);
        glVertex2f(4.1, 32.5);
    glEnd();
    colorNight(0.85, 0.8, 0.55, 1.0, 1.0, 0.8);
    glBegin(GL_POLYGON);
        glVertex2f(7.4, 32.3);
        glVertex2f(7.74, 32.26);
        glVertex2f(7.73, 32.11);
        glVertex2f(7.66, 32.11);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(7.4, 32.3);
        glVertex2f(7.74, 32.26);
        glVertex2f(7.73, 32.11);
        glVertex2f(7.66, 32.11);
    glEnd();
    colorNight(0.7, 0.25, 0.25, 1.0, 0.2, 0.2);
    glBegin(GL_POLYGON);
        glVertex2f(1.05, 32.0);
        glVertex2f(1.2, 32.0);
        glVertex2f(1.2, 32.3);
        glVertex2f(1.05, 32.3);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(1.05, 32.0);
        glVertex2f(1.2, 32.0);
        glVertex2f(1.2, 32.3);
        glVertex2f(1.05, 32.3);
    glEnd();
    colorNight(0.7, 0.25, 0.25, 1.0, 0.2, 0.2);
    glBegin(GL_POLYGON);
        glVertex2f(1.05, 32.25);
        glVertex2f(1.4, 32.3);
        glVertex2f(1.4, 32.4);
        glVertex2f(1.05, 32.3);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(1.05, 32.25);
        glVertex2f(1.4, 32.3);
        glVertex2f(1.4, 32.4);
        glVertex2f(1.05, 32.3);
    glEnd();
    glPopMatrix();
}

/* Walls */
void drawWalls()
{
    color(0.62, 0.6, 0.56);
    glBegin(GL_POLYGON);
        glVertex2f(-15.0, 1.4);
        glVertex2f(-15.0, 5.0);
        glVertex2f(8.0, 5.0);
        glVertex2f(8.0, 1.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(-15.0, 1.4);
        glVertex2f(-15.0, 5.0);
        glVertex2f(8.0, 5.0);
        glVertex2f(8.0, 1.4);
    glEnd();
    color(0.62, 0.6, 0.56);
    glBegin(GL_POLYGON);
        glVertex2f(40.0, 1.4);
        glVertex2f(40.0, 5.0);
        glVertex2f(17.0, 5.0);
        glVertex2f(17.0, 1.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(40.0, 1.4);
        glVertex2f(40.0, 5.0);
        glVertex2f(17.0, 5.0);
        glVertex2f(17.0, 1.4);
    glEnd();
}

/* Ground */
void drawGround()
{
    color(0.3, 0.3, 0.32);
    glBegin(GL_POLYGON);
        glVertex2f(-15.0, 0.0);
        glVertex2f(40.0, 0.0);
        glVertex2f(40.0, 1.0);
        glVertex2f(-15.0, 1.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(-15.0, 0.0);
        glVertex2f(40.0, 0.0);
        glVertex2f(40.0, 1.0);
        glVertex2f(-15.0, 1.0);
    glEnd();
    color(0.6, 0.6, 0.58);
    glBegin(GL_POLYGON);
        glVertex2f(-15.0, 1.0);
        glVertex2f(40.0, 1.0);
        glVertex2f(40.0, 1.4);
        glVertex2f(-15.0, 1.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(-15.0, 1.0);
        glVertex2f(40.0, 1.0);
        glVertex2f(40.0, 1.4);
        glVertex2f(-15.0, 1.4);
    glEnd();
}

/* Metro Bridge */
void drawBridge()
{
    color(0.55, 0.55, 0.55);
    glBegin(GL_POLYGON);
        glVertex2f(2.0, 1.4);
        glVertex2f(3.5, 1.4);
        glVertex2f(3.5, 12.0);
        glVertex2f(2.0, 12.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(2.0, 1.4);
        glVertex2f(3.5, 1.4);
        glVertex2f(3.5, 12.0);
        glVertex2f(2.0, 12.0);
    glEnd();
    color(0.55, 0.55, 0.55);
    glBegin(GL_POLYGON);
        glVertex2f(21.5, 1.4);
        glVertex2f(23.0, 1.4);
        glVertex2f(23.0, 12.0);
        glVertex2f(21.5, 12.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(21.5, 1.4);
        glVertex2f(23.0, 1.4);
        glVertex2f(23.0, 12.0);
        glVertex2f(21.5, 12.0);
    glEnd();
    color(0.55, 0.55, 0.55);
    glBegin(GL_POLYGON);
        glVertex2f(2.0, 12.0);
        glVertex2f(1.0, 12.0);
        glVertex2f(0.5, 12.5);
        glVertex2f(0.5, 13.5);
        glVertex2f(5.0, 13.5);
        glVertex2f(5.0, 12.5);
        glVertex2f(4.5, 12.0);
        glVertex2f(3.5, 12.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(2.0, 12.0);
        glVertex2f(1.0, 12.0);
        glVertex2f(0.5, 12.5);
        glVertex2f(0.5, 13.5);
        glVertex2f(5.0, 13.5);
        glVertex2f(5.0, 12.5);
        glVertex2f(4.5, 12.0);
        glVertex2f(3.5, 12.0);
    glEnd();
    color(0.55, 0.55, 0.55);
    glBegin(GL_POLYGON);
        glVertex2f(21.5, 12.0);
        glVertex2f(20.5, 12.0);
        glVertex2f(20.0, 12.5);
        glVertex2f(20.0, 13.5);
        glVertex2f(24.5, 13.5);
        glVertex2f(24.5, 12.5);
        glVertex2f(24.0, 12.0);
        glVertex2f(23.0, 12.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(21.5, 12.0);
        glVertex2f(20.5, 12.0);
        glVertex2f(20.0, 12.5);
        glVertex2f(20.0, 13.5);
        glVertex2f(24.5, 13.5);
        glVertex2f(24.5, 12.5);
        glVertex2f(24.0, 12.0);
        glVertex2f(23.0, 12.0);
    glEnd();
    color(0.55, 0.55, 0.55);
    glBegin(GL_POLYGON);
        glVertex2f(-5.0, 13.5);
        glVertex2f(29.5, 13.5);
        glVertex2f(29.5, 14.0);
        glVertex2f(-5.0, 14.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(-5.0, 13.5);
        glVertex2f(29.5, 13.5);
        glVertex2f(29.5, 14.0);
        glVertex2f(-5.0, 14.0);
    glEnd();
    color(0.55, 0.55, 0.55);
    glBegin(GL_POLYGON);
        glVertex2f(-15.0, 14.0);
        glVertex2f(40.0, 14.0);
        glVertex2f(40.0, 15.0);
        glVertex2f(-15.0, 15.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(-15.0, 14.0);
        glVertex2f(40.0, 14.0);
        glVertex2f(40.0, 15.0);
        glVertex2f(-15.0, 15.0);
    glEnd();
    color(0.42, 0.42, 0.44);
    glBegin(GL_POLYGON);
        glVertex2f(-15.0, 13.5);
        glVertex2f(40.0, 13.5);
        glVertex2f(40.0, 14.0);
        glVertex2f(-15.0, 14.0);
    glEnd();
}

/* Metro Train (moves horizontally) */
void drawTrain()
{
    glPushMatrix();
    glTranslatef(trainX, 0, 0);
    color(0.3, 0.34, 0.4);
    glBegin(GL_POLYGON);
        glVertex2f(5.8, 15.0);
        glVertex2f(7.0, 15.0);
        glVertex2f(7.0, 17.4);
        glVertex2f(5.8, 17.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(5.8, 15.0);
        glVertex2f(7.0, 15.0);
        glVertex2f(7.0, 17.4);
        glVertex2f(5.8, 17.4);
    glEnd();
    color(0.3, 0.34, 0.4);
    glBegin(GL_POLYGON);
        glVertex2f(12.0, 15.0);
        glVertex2f(13.0, 15.0);
        glVertex2f(13.0, 17.4);
        glVertex2f(12.0, 17.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(12.0, 15.0);
        glVertex2f(13.0, 15.0);
        glVertex2f(13.0, 17.4);
        glVertex2f(12.0, 17.4);
    glEnd();
    color(0.3, 0.34, 0.4);
    glBegin(GL_POLYGON);
        glVertex2f(18.0, 15.0);
        glVertex2f(19.0, 15.0);
        glVertex2f(19.0, 17.4);
        glVertex2f(18.0, 17.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(18.0, 15.0);
        glVertex2f(19.0, 15.0);
        glVertex2f(19.0, 17.4);
        glVertex2f(18.0, 17.4);
    glEnd();
    color(0.5, 0.56, 0.64);
    glBegin(GL_POLYGON);
        glVertex2f(6.0, 15.0);
        glVertex2f(6.41, 15.4);
        glVertex2f(6.4, 16.99);
        glVertex2f(5.81, 17.39);
        glVertex2f(2.0, 17.39);
        glVertex2f(0.61, 16.4);
        glVertex2f(0.61, 15.39);
        glVertex2f(1.0, 15.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(6.0, 15.0);
        glVertex2f(6.41, 15.4);
        glVertex2f(6.4, 16.99);
        glVertex2f(5.81, 17.39);
        glVertex2f(2.0, 17.39);
        glVertex2f(0.61, 16.4);
        glVertex2f(0.61, 15.39);
        glVertex2f(1.0, 15.0);
    glEnd();
    color(0.5, 0.56, 0.64);
    glBegin(GL_POLYGON);
        glVertex2f(7.0, 15.0);
        glVertex2f(6.59, 15.39);
        glVertex2f(6.59, 16.99);
        glVertex2f(7.01, 17.41);
        glVertex2f(12.0, 17.4);
        glVertex2f(12.37, 17.01);
        glVertex2f(12.38, 15.38);
        glVertex2f(12.0, 15.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(7.0, 15.0);
        glVertex2f(6.59, 15.39);
        glVertex2f(6.59, 16.99);
        glVertex2f(7.01, 17.41);
        glVertex2f(12.0, 17.4);
        glVertex2f(12.37, 17.01);
        glVertex2f(12.38, 15.38);
        glVertex2f(12.0, 15.0);
    glEnd();
    color(0.5, 0.56, 0.64);
    glBegin(GL_POLYGON);
        glVertex2f(13.0, 15.0);
        glVertex2f(12.61, 15.39);
        glVertex2f(12.6, 17.0);
        glVertex2f(13.0, 17.41);
        glVertex2f(18.01, 17.39);
        glVertex2f(18.4, 17.01);
        glVertex2f(18.4, 15.41);
        glVertex2f(18.0, 15.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(13.0, 15.0);
        glVertex2f(12.61, 15.39);
        glVertex2f(12.6, 17.0);
        glVertex2f(13.0, 17.41);
        glVertex2f(18.01, 17.39);
        glVertex2f(18.4, 17.01);
        glVertex2f(18.4, 15.41);
        glVertex2f(18.0, 15.0);
    glEnd();
    color(0.5, 0.56, 0.64);
    glBegin(GL_POLYGON);
        glVertex2f(19.0, 15.0);
        glVertex2f(18.6, 15.41);
        glVertex2f(18.61, 17.0);
        glVertex2f(19.01, 17.39);
        glVertex2f(23.0, 17.4);
        glVertex2f(24.38, 16.41);
        glVertex2f(24.38, 15.42);
        glVertex2f(24.0, 15.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(19.0, 15.0);
        glVertex2f(18.6, 15.41);
        glVertex2f(18.61, 17.0);
        glVertex2f(19.01, 17.39);
        glVertex2f(23.0, 17.4);
        glVertex2f(24.38, 16.41);
        glVertex2f(24.38, 15.42);
        glVertex2f(24.0, 15.0);
    glEnd();
    color(0.3, 0.34, 0.4);
    glBegin(GL_POLYGON);
        glVertex2f(2.4, 15.0);
        glVertex2f(3.4, 15.0);
        glVertex2f(3.4, 17.0);
        glVertex2f(2.4, 17.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(2.4, 15.0);
        glVertex2f(3.4, 15.0);
        glVertex2f(3.4, 17.0);
        glVertex2f(2.4, 17.0);
    glEnd();
    color(0.3, 0.34, 0.4);
    glBegin(GL_POLYGON);
        glVertex2f(9.0, 15.0);
        glVertex2f(10.0, 15.0);
        glVertex2f(10.0, 17.0);
        glVertex2f(9.0, 17.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(9.0, 15.0);
        glVertex2f(10.0, 15.0);
        glVertex2f(10.0, 17.0);
        glVertex2f(9.0, 17.0);
    glEnd();
    color(0.3, 0.34, 0.4);
    glBegin(GL_POLYGON);
        glVertex2f(15.0, 15.0);
        glVertex2f(16.0, 15.0);
        glVertex2f(16.0, 17.0);
        glVertex2f(15.0, 17.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(15.0, 15.0);
        glVertex2f(16.0, 15.0);
        glVertex2f(16.0, 17.0);
        glVertex2f(15.0, 17.0);
    glEnd();
    color(0.3, 0.34, 0.4);
    glBegin(GL_POLYGON);
        glVertex2f(21.6, 15.0);
        glVertex2f(22.6, 15.0);
        glVertex2f(22.6, 17.0);
        glVertex2f(21.6, 17.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(21.6, 15.0);
        glVertex2f(22.6, 15.0);
        glVertex2f(22.6, 17.0);
        glVertex2f(21.6, 17.0);
    glEnd();
    color(0.3, 0.34, 0.4);
    glBegin(GL_POLYGON);
        glVertex2f(4.0, 16.2);
        glVertex2f(5.8, 16.2);
        glVertex2f(5.8, 16.8);
        glVertex2f(4.0, 16.8);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(4.0, 16.2);
        glVertex2f(5.8, 16.2);
        glVertex2f(5.8, 16.8);
        glVertex2f(4.0, 16.8);
    glEnd();
    color(0.3, 0.34, 0.4);
    glBegin(GL_POLYGON);
        glVertex2f(7.0, 16.2);
        glVertex2f(8.6, 16.2);
        glVertex2f(8.6, 16.8);
        glVertex2f(7.0, 16.8);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(7.0, 16.2);
        glVertex2f(8.6, 16.2);
        glVertex2f(8.6, 16.8);
        glVertex2f(7.0, 16.8);
    glEnd();
    color(0.3, 0.34, 0.4);
    glBegin(GL_POLYGON);
        glVertex2f(10.4, 16.2);
        glVertex2f(12.0, 16.2);
        glVertex2f(12.0, 16.8);
        glVertex2f(10.4, 16.8);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(10.4, 16.2);
        glVertex2f(12.0, 16.2);
        glVertex2f(12.0, 16.8);
        glVertex2f(10.4, 16.8);
    glEnd();
    color(0.3, 0.34, 0.4);
    glBegin(GL_POLYGON);
        glVertex2f(13.0, 16.2);
        glVertex2f(14.6, 16.2);
        glVertex2f(14.6, 16.8);
        glVertex2f(13.0, 16.8);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(13.0, 16.2);
        glVertex2f(14.6, 16.2);
        glVertex2f(14.6, 16.8);
        glVertex2f(13.0, 16.8);
    glEnd();
    color(0.3, 0.34, 0.4);
    glBegin(GL_POLYGON);
        glVertex2f(16.4, 16.2);
        glVertex2f(18.0, 16.2);
        glVertex2f(18.0, 16.8);
        glVertex2f(16.4, 16.8);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(16.4, 16.2);
        glVertex2f(18.0, 16.2);
        glVertex2f(18.0, 16.8);
        glVertex2f(16.4, 16.8);
    glEnd();
    color(0.3, 0.34, 0.4);
    glBegin(GL_POLYGON);
        glVertex2f(19.0, 16.2);
        glVertex2f(20.6, 16.2);
        glVertex2f(20.6, 16.8);
        glVertex2f(19.0, 16.8);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(19.0, 16.2);
        glVertex2f(20.6, 16.2);
        glVertex2f(20.6, 16.8);
        glVertex2f(19.0, 16.8);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(1.0, 16.0);
        glVertex2f(2.0, 17.0);
        glVertex2f(2.0, 16.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(1.0, 16.0);
        glVertex2f(2.0, 17.0);
        glVertex2f(2.0, 16.0);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(24.0, 16.0);
        glVertex2f(23.0, 17.0);
        glVertex2f(23.0, 16.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(24.0, 16.0);
        glVertex2f(23.0, 17.0);
        glVertex2f(23.0, 16.0);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(2.5, 16.1);
        glVertex2f(2.8, 16.1);
        glVertex2f(2.8, 16.9);
        glVertex2f(2.5, 16.9);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(2.5, 16.1);
        glVertex2f(2.8, 16.1);
        glVertex2f(2.8, 16.9);
        glVertex2f(2.5, 16.9);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(3.0, 16.1);
        glVertex2f(3.3, 16.1);
        glVertex2f(3.3, 16.9);
        glVertex2f(3.0, 16.9);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(3.0, 16.1);
        glVertex2f(3.3, 16.1);
        glVertex2f(3.3, 16.9);
        glVertex2f(3.0, 16.9);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(9.1, 16.1);
        glVertex2f(9.4, 16.1);
        glVertex2f(9.4, 16.9);
        glVertex2f(9.1, 16.9);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(9.1, 16.1);
        glVertex2f(9.4, 16.1);
        glVertex2f(9.4, 16.9);
        glVertex2f(9.1, 16.9);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(9.6, 16.1);
        glVertex2f(9.9, 16.1);
        glVertex2f(9.9, 16.9);
        glVertex2f(9.6, 16.9);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(9.6, 16.1);
        glVertex2f(9.9, 16.1);
        glVertex2f(9.9, 16.9);
        glVertex2f(9.6, 16.9);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(15.1, 16.1);
        glVertex2f(15.4, 16.1);
        glVertex2f(15.4, 16.9);
        glVertex2f(15.1, 16.9);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(15.1, 16.1);
        glVertex2f(15.4, 16.1);
        glVertex2f(15.4, 16.9);
        glVertex2f(15.1, 16.9);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(15.6, 16.1);
        glVertex2f(15.9, 16.1);
        glVertex2f(15.9, 16.9);
        glVertex2f(15.6, 16.9);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(15.6, 16.1);
        glVertex2f(15.9, 16.1);
        glVertex2f(15.9, 16.9);
        glVertex2f(15.6, 16.9);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(21.7, 16.1);
        glVertex2f(22.0, 16.1);
        glVertex2f(22.0, 16.9);
        glVertex2f(21.7, 16.9);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(21.7, 16.1);
        glVertex2f(22.0, 16.1);
        glVertex2f(22.0, 16.9);
        glVertex2f(21.7, 16.9);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(22.2, 16.1);
        glVertex2f(22.5, 16.1);
        glVertex2f(22.5, 16.9);
        glVertex2f(22.2, 16.9);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(22.2, 16.1);
        glVertex2f(22.5, 16.1);
        glVertex2f(22.5, 16.9);
        glVertex2f(22.2, 16.9);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(4.1, 16.3);
        glVertex2f(4.9, 16.3);
        glVertex2f(4.9, 16.7);
        glVertex2f(4.1, 16.7);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(4.1, 16.3);
        glVertex2f(4.9, 16.3);
        glVertex2f(4.9, 16.7);
        glVertex2f(4.1, 16.7);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(5.1, 16.3);
        glVertex2f(5.7, 16.3);
        glVertex2f(5.7, 16.7);
        glVertex2f(5.1, 16.7);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(5.1, 16.3);
        glVertex2f(5.7, 16.3);
        glVertex2f(5.7, 16.7);
        glVertex2f(5.1, 16.7);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(7.1, 16.3);
        glVertex2f(7.7, 16.3);
        glVertex2f(7.7, 16.7);
        glVertex2f(7.1, 16.7);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(7.1, 16.3);
        glVertex2f(7.7, 16.3);
        glVertex2f(7.7, 16.7);
        glVertex2f(7.1, 16.7);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(7.9, 16.3);
        glVertex2f(8.5, 16.3);
        glVertex2f(8.5, 16.7);
        glVertex2f(7.9, 16.7);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(7.9, 16.3);
        glVertex2f(8.5, 16.3);
        glVertex2f(8.5, 16.7);
        glVertex2f(7.9, 16.7);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(10.5, 16.3);
        glVertex2f(11.1, 16.3);
        glVertex2f(11.1, 16.7);
        glVertex2f(10.5, 16.7);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(10.5, 16.3);
        glVertex2f(11.1, 16.3);
        glVertex2f(11.1, 16.7);
        glVertex2f(10.5, 16.7);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(11.3, 16.3);
        glVertex2f(11.9, 16.3);
        glVertex2f(11.9, 16.7);
        glVertex2f(11.3, 16.7);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(11.3, 16.3);
        glVertex2f(11.9, 16.3);
        glVertex2f(11.9, 16.7);
        glVertex2f(11.3, 16.7);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(13.1, 16.3);
        glVertex2f(13.7, 16.3);
        glVertex2f(13.7, 16.7);
        glVertex2f(13.1, 16.7);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(13.1, 16.3);
        glVertex2f(13.7, 16.3);
        glVertex2f(13.7, 16.7);
        glVertex2f(13.1, 16.7);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(13.9, 16.3);
        glVertex2f(14.5, 16.3);
        glVertex2f(14.5, 16.7);
        glVertex2f(13.9, 16.7);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(13.9, 16.3);
        glVertex2f(14.5, 16.3);
        glVertex2f(14.5, 16.7);
        glVertex2f(13.9, 16.7);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(16.5, 16.3);
        glVertex2f(17.1, 16.3);
        glVertex2f(17.1, 16.7);
        glVertex2f(16.5, 16.7);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(16.5, 16.3);
        glVertex2f(17.1, 16.3);
        glVertex2f(17.1, 16.7);
        glVertex2f(16.5, 16.7);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(17.3, 16.3);
        glVertex2f(17.9, 16.3);
        glVertex2f(17.9, 16.7);
        glVertex2f(17.3, 16.7);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(17.3, 16.3);
        glVertex2f(17.9, 16.3);
        glVertex2f(17.9, 16.7);
        glVertex2f(17.3, 16.7);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(19.1, 16.3);
        glVertex2f(19.7, 16.3);
        glVertex2f(19.7, 16.7);
        glVertex2f(19.1, 16.7);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(19.1, 16.3);
        glVertex2f(19.7, 16.3);
        glVertex2f(19.7, 16.7);
        glVertex2f(19.1, 16.7);
    glEnd();
    colorNight(0.62, 0.78, 0.85, 1.0, 0.9, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(19.9, 16.3);
        glVertex2f(20.5, 16.3);
        glVertex2f(20.5, 16.7);
        glVertex2f(19.9, 16.7);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(19.9, 16.3);
        glVertex2f(20.5, 16.3);
        glVertex2f(20.5, 16.7);
        glVertex2f(19.9, 16.7);
    glEnd();
    glPopMatrix();
}

/* Shop (doors slide open / close) */
void drawShop()
{
    color(0.68, 0.58, 0.48);
    glBegin(GL_POLYGON);
        glVertex2f(8.0, 1.4);
        glVertex2f(17.0, 1.4);
        glVertex2f(17.0, 7.0);
        glVertex2f(8.0, 7.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(8.0, 1.4);
        glVertex2f(17.0, 1.4);
        glVertex2f(17.0, 7.0);
        glVertex2f(8.0, 7.0);
    glEnd();
    colorNight(0.18, 0.16, 0.15, 0.9, 0.75, 0.4);
    glBegin(GL_POLYGON);
        glVertex2f(10.0, 1.4);
        glVertex2f(15.0, 1.4);
        glVertex2f(15.0, 7.0);
        glVertex2f(10.0, 7.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(10.0, 1.4);
        glVertex2f(15.0, 1.4);
        glVertex2f(15.0, 7.0);
        glVertex2f(10.0, 7.0);
    glEnd();
    glPushMatrix();
    glTranslatef(-doorOpen, 0, 0);
    color(0.3, 0.3, 0.3);
    glBegin(GL_POLYGON);
        glVertex2f(10.0, 1.4);
        glVertex2f(12.5, 1.4);
        glVertex2f(12.5, 7.0);
        glVertex2f(10.0, 7.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(10.0, 1.4);
        glVertex2f(12.5, 1.4);
        glVertex2f(12.5, 7.0);
        glVertex2f(10.0, 7.0);
    glEnd();
    colorNight(0.62, 0.78, 0.84, 1.0, 0.85, 0.45);
    glBegin(GL_POLYGON);
        glVertex2f(10.2, 1.6);
        glVertex2f(12.2, 1.6);
        glVertex2f(12.2, 6.8);
        glVertex2f(10.2, 6.8);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(10.2, 1.6);
        glVertex2f(12.2, 1.6);
        glVertex2f(12.2, 6.8);
        glVertex2f(10.2, 6.8);
    glEnd();
    colorNight(0.55, 0.72, 0.78, 0.95, 0.78, 0.4);
    glBegin(GL_POLYGON);
        glVertex2f(10.2, 1.6);
        glVertex2f(11.5, 1.6);
        glVertex2f(11.5, 5.5);
        glVertex2f(10.2, 5.5);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(10.2, 1.6);
        glVertex2f(11.5, 1.6);
        glVertex2f(11.5, 5.5);
        glVertex2f(10.2, 5.5);
    glEnd();
    color(0.3, 0.3, 0.3);
    glBegin(GL_POLYGON);
        glVertex2f(10.2, 1.6);
        glVertex2f(11.5, 1.6);
        glVertex2f(11.5, 1.8);
        glVertex2f(10.2, 1.8);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(10.2, 1.6);
        glVertex2f(11.5, 1.6);
        glVertex2f(11.5, 1.8);
        glVertex2f(10.2, 1.8);
    glEnd();
    color(0.3, 0.3, 0.3);
    glBegin(GL_POLYGON);
        glVertex2f(10.2, 2.5);
        glVertex2f(11.5, 2.5);
        glVertex2f(11.5, 2.7);
        glVertex2f(10.2, 2.7);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(10.2, 2.5);
        glVertex2f(11.5, 2.5);
        glVertex2f(11.5, 2.7);
        glVertex2f(10.2, 2.7);
    glEnd();
    color(0.3, 0.3, 0.3);
    glBegin(GL_POLYGON);
        glVertex2f(10.2, 3.5);
        glVertex2f(11.5, 3.5);
        glVertex2f(11.5, 3.7);
        glVertex2f(10.2, 3.7);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(10.2, 3.5);
        glVertex2f(11.5, 3.5);
        glVertex2f(11.5, 3.7);
        glVertex2f(10.2, 3.7);
    glEnd();
    color(0.3, 0.3, 0.3);
    glBegin(GL_POLYGON);
        glVertex2f(10.2, 4.5);
        glVertex2f(11.5, 4.5);
        glVertex2f(11.5, 4.7);
        glVertex2f(10.2, 4.7);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(10.2, 4.5);
        glVertex2f(11.5, 4.5);
        glVertex2f(11.5, 4.7);
        glVertex2f(10.2, 4.7);
    glEnd();
    color(0.3, 0.3, 0.3);
    glBegin(GL_POLYGON);
        glVertex2f(12.32, 4.04);
        glVertex2f(12.44, 4.04);
        glVertex2f(12.44, 4.57);
        glVertex2f(12.32, 4.57);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(12.32, 4.04);
        glVertex2f(12.44, 4.04);
        glVertex2f(12.44, 4.57);
        glVertex2f(12.32, 4.57);
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(doorOpen, 0, 0);
    color(0.3, 0.3, 0.3);
    glBegin(GL_POLYGON);
        glVertex2f(12.5, 1.4);
        glVertex2f(15.0, 1.4);
        glVertex2f(15.0, 7.0);
        glVertex2f(12.5, 7.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(12.5, 1.4);
        glVertex2f(15.0, 1.4);
        glVertex2f(15.0, 7.0);
        glVertex2f(12.5, 7.0);
    glEnd();
    colorNight(0.62, 0.78, 0.84, 1.0, 0.85, 0.45);
    glBegin(GL_POLYGON);
        glVertex2f(12.8, 1.6);
        glVertex2f(14.8, 1.6);
        glVertex2f(14.8, 6.8);
        glVertex2f(12.8, 6.8);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(12.8, 1.6);
        glVertex2f(14.8, 1.6);
        glVertex2f(14.8, 6.8);
        glVertex2f(12.8, 6.8);
    glEnd();
    colorNight(0.55, 0.72, 0.78, 0.95, 0.78, 0.4);
    glBegin(GL_POLYGON);
        glVertex2f(13.5, 1.6);
        glVertex2f(14.8, 1.6);
        glVertex2f(14.8, 5.5);
        glVertex2f(13.5, 5.5);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(13.5, 1.6);
        glVertex2f(14.8, 1.6);
        glVertex2f(14.8, 5.5);
        glVertex2f(13.5, 5.5);
    glEnd();
    color(0.3, 0.3, 0.3);
    glBegin(GL_POLYGON);
        glVertex2f(13.5, 1.6);
        glVertex2f(14.8, 1.6);
        glVertex2f(14.8, 1.8);
        glVertex2f(13.5, 1.8);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(13.5, 1.6);
        glVertex2f(14.8, 1.6);
        glVertex2f(14.8, 1.8);
        glVertex2f(13.5, 1.8);
    glEnd();
    color(0.3, 0.3, 0.3);
    glBegin(GL_POLYGON);
        glVertex2f(13.5, 2.5);
        glVertex2f(14.8, 2.5);
        glVertex2f(14.8, 2.7);
        glVertex2f(13.5, 2.7);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(13.5, 2.5);
        glVertex2f(14.8, 2.5);
        glVertex2f(14.8, 2.7);
        glVertex2f(13.5, 2.7);
    glEnd();
    color(0.3, 0.3, 0.3);
    glBegin(GL_POLYGON);
        glVertex2f(13.5, 3.5);
        glVertex2f(14.8, 3.5);
        glVertex2f(14.8, 3.7);
        glVertex2f(13.5, 3.7);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(13.5, 3.5);
        glVertex2f(14.8, 3.5);
        glVertex2f(14.8, 3.7);
        glVertex2f(13.5, 3.7);
    glEnd();
    color(0.3, 0.3, 0.3);
    glBegin(GL_POLYGON);
        glVertex2f(13.5, 4.5);
        glVertex2f(14.8, 4.5);
        glVertex2f(14.8, 4.7);
        glVertex2f(13.5, 4.7);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(13.5, 4.5);
        glVertex2f(14.8, 4.5);
        glVertex2f(14.8, 4.7);
        glVertex2f(13.5, 4.7);
    glEnd();
    color(0.3, 0.3, 0.3);
    glBegin(GL_POLYGON);
        glVertex2f(12.56, 4.04);
        glVertex2f(12.68, 4.04);
        glVertex2f(12.68, 4.55);
        glVertex2f(12.56, 4.55);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(12.56, 4.04);
        glVertex2f(12.68, 4.04);
        glVertex2f(12.68, 4.55);
        glVertex2f(12.56, 4.55);
    glEnd();
    glPopMatrix();
    color(0.52, 0.42, 0.38);
    glBegin(GL_POLYGON);
        glVertex2f(8.0, 1.4);
        glVertex2f(10.0, 1.4);
        glVertex2f(10.0, 7.0);
        glVertex2f(8.0, 7.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(8.0, 1.4);
        glVertex2f(10.0, 1.4);
        glVertex2f(10.0, 7.0);
        glVertex2f(8.0, 7.0);
    glEnd();
    color(0.52, 0.42, 0.38);
    glBegin(GL_POLYGON);
        glVertex2f(15.0, 1.4);
        glVertex2f(17.0, 1.4);
        glVertex2f(17.0, 7.0);
        glVertex2f(15.0, 7.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(15.0, 1.4);
        glVertex2f(17.0, 1.4);
        glVertex2f(17.0, 7.0);
        glVertex2f(15.0, 7.0);
    glEnd();
    color(0.45, 0.36, 0.32);
    glBegin(GL_POLYGON);
        glVertex2f(7.0, 7.0);
        glVertex2f(18.0, 7.0);
        glVertex2f(18.0, 9.0);
        glVertex2f(7.0, 9.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(7.0, 7.0);
        glVertex2f(18.0, 7.0);
        glVertex2f(18.0, 9.0);
        glVertex2f(7.0, 9.0);
    glEnd();
    color(0.33, 0.38, 0.42);
    glBegin(GL_POLYGON);
        glVertex2f(7.2, 7.2);
        glVertex2f(17.8, 7.2);
        glVertex2f(17.8, 8.8);
        glVertex2f(7.2, 8.8);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(7.2, 7.2);
        glVertex2f(17.8, 7.2);
        glVertex2f(17.8, 8.8);
        glVertex2f(7.2, 8.8);
    glEnd();
}

/* Power box beside the shop */
void drawPowerBox()
{
    color(0.28, 0.38, 0.34);
    glBegin(GL_POLYGON);
        glVertex2f(17.0, 1.4);
        glVertex2f(19.0, 1.4);
        glVertex2f(19.0, 1.8);
        glVertex2f(17.0, 1.8);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(17.0, 1.4);
        glVertex2f(19.0, 1.4);
        glVertex2f(19.0, 1.8);
        glVertex2f(17.0, 1.8);
    glEnd();
    color(0.38, 0.5, 0.44);
    glBegin(GL_POLYGON);
        glVertex2f(17.0, 1.8);
        glVertex2f(19.0, 1.8);
        glVertex2f(19.0, 4.0);
        glVertex2f(17.0, 4.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(17.0, 1.8);
        glVertex2f(19.0, 1.8);
        glVertex2f(19.0, 4.0);
        glVertex2f(17.0, 4.0);
    glEnd();
    color(0.32, 0.43, 0.38);
    glBegin(GL_POLYGON);
        glVertex2f(17.2, 2.6);
        glVertex2f(18.8, 2.6);
        glVertex2f(18.8, 4.0);
        glVertex2f(17.2, 4.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(17.2, 2.6);
        glVertex2f(18.8, 2.6);
        glVertex2f(18.8, 4.0);
        glVertex2f(17.2, 4.0);
    glEnd();
}

/* Trees (sway in the wind) */
void drawTrees()
{
    color(0.45, 0.45, 0.42);
    glBegin(GL_POLYGON);
        glVertex2f(-3.0, 1.4);
        glVertex2f(0.0, 1.4);
        glVertex2f(0.0, 2.0);
        glVertex2f(-3.0, 2.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(-3.0, 1.4);
        glVertex2f(0.0, 1.4);
        glVertex2f(0.0, 2.0);
        glVertex2f(-3.0, 2.0);
    glEnd();
    color(0.45, 0.45, 0.42);
    glBegin(GL_POLYGON);
        glVertex2f(25.0, 1.4);
        glVertex2f(28.0, 1.4);
        glVertex2f(28.0, 2.0);
        glVertex2f(25.0, 2.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(25.0, 1.4);
        glVertex2f(28.0, 1.4);
        glVertex2f(28.0, 2.0);
        glVertex2f(25.0, 2.0);
    glEnd();
    glPushMatrix();
    glTranslatef(-1.75, 2.0, 0);
    glRotatef(treeAngle1, 0, 0, 1);
    glTranslatef(1.75, -2.0, 0);
    color(0.4, 0.3, 0.22);
    glBegin(GL_POLYGON);
        glVertex2f(-2.09, 5.7);
        glVertex2f(-2.5, 2.0);
        glVertex2f(-2.32, 5.52);
        glVertex2f(-3.0, 6.0);
        glVertex2f(-3.24, 5.89);
        glVertex2f(-3.79, 6.49);
        glVertex2f(-3.55, 6.6);
        glVertex2f(-3.28, 6.25);
        glVertex2f(-3.13, 6.36);
        glVertex2f(-3.73, 7.1);
        glVertex2f(-3.52, 7.2);
        glVertex2f(-2.31, 6.0);
        glVertex2f(-2.31, 7.1);
        glVertex2f(-2.61, 7.5);
        glVertex2f(-2.38, 7.51);
        glVertex2f(-2.11, 7.11);
        glVertex2f(-2.0, 7.5);
        glVertex2f(-1.81, 7.51);
        glVertex2f(-1.89, 7.1);
        glVertex2f(-1.9, 6.0);
        glVertex2f(-0.9, 7.2);
        glVertex2f(-0.8, 7.0);
        glVertex2f(-1.2, 6.51);
        glVertex2f(-1.1, 6.41);
        glVertex2f(-0.7, 6.61);
        glVertex2f(-0.79, 6.41);
        glVertex2f(-1.16, 6.23);
        glVertex2f(-1.3, 6.36);
        glVertex2f(-1.63, 5.5);
        glVertex2f(-1.0, 2.0);
        glVertex2f(-2.5, 2.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(-2.5, 2.0);
        glVertex2f(-2.32, 5.52);
        glVertex2f(-3.0, 6.0);
        glVertex2f(-3.24, 5.89);
        glVertex2f(-3.79, 6.49);
        glVertex2f(-3.55, 6.6);
        glVertex2f(-3.28, 6.25);
        glVertex2f(-3.13, 6.36);
        glVertex2f(-3.73, 7.1);
        glVertex2f(-3.52, 7.2);
        glVertex2f(-2.31, 6.0);
        glVertex2f(-2.31, 7.1);
        glVertex2f(-2.61, 7.5);
        glVertex2f(-2.38, 7.51);
        glVertex2f(-2.11, 7.11);
        glVertex2f(-2.0, 7.5);
        glVertex2f(-1.81, 7.51);
        glVertex2f(-1.89, 7.1);
        glVertex2f(-1.9, 6.0);
        glVertex2f(-0.9, 7.2);
        glVertex2f(-0.8, 7.0);
        glVertex2f(-1.2, 6.51);
        glVertex2f(-1.1, 6.41);
        glVertex2f(-0.7, 6.61);
        glVertex2f(-0.79, 6.41);
        glVertex2f(-1.16, 6.23);
        glVertex2f(-1.3, 6.36);
        glVertex2f(-1.63, 5.5);
        glVertex2f(-1.0, 2.0);
    glEnd();
    circle(-4.84, 8.14, 1.17, 0.3, 0.45, 0.3);
    circle(-3.62, 9.45, 1.27, 0.3, 0.45, 0.3);
    circle(-1.9, 9.45, 1.16, 0.3, 0.45, 0.3);
    circle(-0.27, 8.76, 1.13, 0.3, 0.45, 0.3);
    circle(0.0, 7.0, 1.26, 0.3, 0.45, 0.3);
    circle(-4.11, 6.4, 1.24, 0.3, 0.45, 0.3);
    circle(-3.0, 8.0, 1.27, 0.3, 0.45, 0.3);
    circle(-1.36, 7.79, 1.44, 0.3, 0.45, 0.3);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(26.5, 2.0, 0);
    glRotatef(treeAngle2, 0, 0, 1);
    glTranslatef(-26.5, -2.0, 0);
    color(0.4, 0.3, 0.22);
    glBegin(GL_POLYGON);
        glVertex2f(25.99, 5.1);
        glVertex2f(25.5, 2.0);
        glVertex2f(25.97, 5.1);
        glVertex2f(25.18, 5.33);
        glVertex2f(24.69, 5.92);
        glVertex2f(24.91, 6.08);
        glVertex2f(25.31, 5.61);
        glVertex2f(25.61, 5.53);
        glVertex2f(25.17, 6.63);
        glVertex2f(25.39, 6.61);
        glVertex2f(25.99, 5.8);
        glVertex2f(26.25, 6.68);
        glVertex2f(25.88, 7.12);
        glVertex2f(26.1, 7.32);
        glVertex2f(26.47, 6.88);
        glVertex2f(27.02, 7.34);
        glVertex2f(27.09, 7.07);
        glVertex2f(26.74, 6.77);
        glVertex2f(26.29, 5.72);
        glVertex2f(27.2, 6.09);
        glVertex2f(27.53, 6.6);
        glVertex2f(27.69, 6.5);
        glVertex2f(27.54, 6.17);
        glVertex2f(28.17, 6.53);
        glVertex2f(28.17, 6.26);
        glVertex2f(27.68, 5.98);
        glVertex2f(26.82, 5.29);
        glVertex2f(27.5, 2.0);
        glVertex2f(25.5, 2.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(25.5, 2.0);
        glVertex2f(25.97, 5.1);
        glVertex2f(25.18, 5.33);
        glVertex2f(24.69, 5.92);
        glVertex2f(24.91, 6.08);
        glVertex2f(25.31, 5.61);
        glVertex2f(25.61, 5.53);
        glVertex2f(25.17, 6.63);
        glVertex2f(25.39, 6.61);
        glVertex2f(25.99, 5.8);
        glVertex2f(26.25, 6.68);
        glVertex2f(25.88, 7.12);
        glVertex2f(26.1, 7.32);
        glVertex2f(26.47, 6.88);
        glVertex2f(27.02, 7.34);
        glVertex2f(27.09, 7.07);
        glVertex2f(26.74, 6.77);
        glVertex2f(26.29, 5.72);
        glVertex2f(27.2, 6.09);
        glVertex2f(27.53, 6.6);
        glVertex2f(27.69, 6.5);
        glVertex2f(27.54, 6.17);
        glVertex2f(28.17, 6.53);
        glVertex2f(28.17, 6.26);
        glVertex2f(27.68, 5.98);
        glVertex2f(26.82, 5.29);
        glVertex2f(27.5, 2.0);
    glEnd();
    circle(24.24, 6.47, 1.05, 0.3, 0.45, 0.3);
    circle(24.49, 8.09, 1.04, 0.3, 0.45, 0.3);
    circle(26.03, 8.4, 0.91, 0.3, 0.45, 0.3);
    circle(27.3, 8.74, 0.74, 0.3, 0.45, 0.3);
    circle(28.0, 8.0, 0.92, 0.3, 0.45, 0.3);
    circle(28.7, 6.85, 0.99, 0.3, 0.45, 0.3);
    circle(25.58, 7.26, 0.91, 0.3, 0.45, 0.3);
    circle(27.09, 7.07, 1.01, 0.3, 0.45, 0.3);
    circle(25.07, 9.44, 0.81, 0.3, 0.45, 0.3);
    circle(26.52, 9.72, 0.8, 0.3, 0.45, 0.3);
    glPopMatrix();
}

/* Lamp posts */
void drawLamps()
{
    if (night == 1)           /* light of the street lamp */
    {
        glColor4f(1.0, 0.95, 0.5, 0.25);
        glBegin(GL_POLYGON);
            glVertex2f(4.6, 6.4);
            glVertex2f(5.4, 6.4);
            glVertex2f(7.0, 1.4);
            glVertex2f(3.0, 1.4);
        glEnd();
    }
    if (night == 1)           /* light of the street lamp */
    {
        glColor4f(1.0, 0.95, 0.5, 0.25);
        glBegin(GL_POLYGON);
            glVertex2f(19.6, 6.4);
            glVertex2f(20.4, 6.4);
            glVertex2f(22.0, 1.4);
            glVertex2f(18.0, 1.4);
        glEnd();
    }
    color(0.25, 0.25, 0.27);
    glBegin(GL_POLYGON);
        glVertex2f(4.4, 1.4);
        glVertex2f(5.6, 1.4);
        glVertex2f(5.6, 1.6);
        glVertex2f(4.4, 1.6);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(4.4, 1.4);
        glVertex2f(5.6, 1.4);
        glVertex2f(5.6, 1.6);
        glVertex2f(4.4, 1.6);
    glEnd();
    color(0.25, 0.25, 0.27);
    glBegin(GL_POLYGON);
        glVertex2f(4.6, 1.6);
        glVertex2f(5.4, 1.6);
        glVertex2f(5.28, 2.0);
        glVertex2f(4.72, 2.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(4.6, 1.6);
        glVertex2f(5.4, 1.6);
        glVertex2f(5.28, 2.0);
        glVertex2f(4.72, 2.0);
    glEnd();
    color(0.25, 0.25, 0.27);
    glBegin(GL_POLYGON);
        glVertex2f(4.72, 2.0);
        glVertex2f(5.28, 2.0);
        glVertex2f(5.28, 2.2);
        glVertex2f(4.72, 2.2);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(4.72, 2.0);
        glVertex2f(5.28, 2.0);
        glVertex2f(5.28, 2.2);
        glVertex2f(4.72, 2.2);
    glEnd();
    color(0.25, 0.25, 0.27);
    glBegin(GL_POLYGON);
        glVertex2f(4.8, 2.2);
        glVertex2f(5.2, 2.2);
        glVertex2f(5.2, 6.4);
        glVertex2f(4.8, 6.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(4.8, 2.2);
        glVertex2f(5.2, 2.2);
        glVertex2f(5.2, 6.4);
        glVertex2f(4.8, 6.4);
    glEnd();
    color(0.25, 0.25, 0.27);
    glBegin(GL_POLYGON);
        glVertex2f(4.0, 7.4);
        glVertex2f(4.15, 7.7);
        glVertex2f(4.45, 7.95);
        glVertex2f(5.0, 8.1);
        glVertex2f(5.55, 7.95);
        glVertex2f(5.85, 7.7);
        glVertex2f(6.0, 7.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(4.0, 7.4);
        glVertex2f(4.15, 7.7);
        glVertex2f(4.45, 7.95);
        glVertex2f(5.0, 8.1);
        glVertex2f(5.55, 7.95);
        glVertex2f(5.85, 7.7);
        glVertex2f(6.0, 7.4);
    glEnd();
    color(0.25, 0.25, 0.27);
    glBegin(GL_POLYGON);
        glVertex2f(4.0, 7.2);
        glVertex2f(6.0, 7.2);
        glVertex2f(6.0, 7.4);
        glVertex2f(4.0, 7.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(4.0, 7.2);
        glVertex2f(6.0, 7.2);
        glVertex2f(6.0, 7.4);
        glVertex2f(4.0, 7.4);
    glEnd();
    colorNight(0.92, 0.88, 0.62, 1.0, 0.95, 0.55);
    glBegin(GL_POLYGON);
        glVertex2f(4.6, 6.4);
        glVertex2f(5.4, 6.4);
        glVertex2f(5.8, 7.2);
        glVertex2f(4.2, 7.2);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(4.6, 6.4);
        glVertex2f(5.4, 6.4);
        glVertex2f(5.8, 7.2);
        glVertex2f(4.2, 7.2);
    glEnd();
    color(0.25, 0.25, 0.27);
    glBegin(GL_POLYGON);
        glVertex2f(19.4, 1.4);
        glVertex2f(20.6, 1.4);
        glVertex2f(20.6, 1.6);
        glVertex2f(19.4, 1.6);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(19.4, 1.4);
        glVertex2f(20.6, 1.4);
        glVertex2f(20.6, 1.6);
        glVertex2f(19.4, 1.6);
    glEnd();
    color(0.25, 0.25, 0.27);
    glBegin(GL_POLYGON);
        glVertex2f(19.6, 1.6);
        glVertex2f(20.4, 1.6);
        glVertex2f(20.28, 2.0);
        glVertex2f(19.72, 2.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(19.6, 1.6);
        glVertex2f(20.4, 1.6);
        glVertex2f(20.28, 2.0);
        glVertex2f(19.72, 2.0);
    glEnd();
    color(0.25, 0.25, 0.27);
    glBegin(GL_POLYGON);
        glVertex2f(19.72, 2.0);
        glVertex2f(20.28, 2.0);
        glVertex2f(20.28, 2.2);
        glVertex2f(19.72, 2.2);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(19.72, 2.0);
        glVertex2f(20.28, 2.0);
        glVertex2f(20.28, 2.2);
        glVertex2f(19.72, 2.2);
    glEnd();
    color(0.25, 0.25, 0.27);
    glBegin(GL_POLYGON);
        glVertex2f(19.8, 2.2);
        glVertex2f(20.2, 2.2);
        glVertex2f(20.2, 6.4);
        glVertex2f(19.8, 6.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(19.8, 2.2);
        glVertex2f(20.2, 2.2);
        glVertex2f(20.2, 6.4);
        glVertex2f(19.8, 6.4);
    glEnd();
    color(0.25, 0.25, 0.27);
    glBegin(GL_POLYGON);
        glVertex2f(19.0, 7.4);
        glVertex2f(19.15, 7.7);
        glVertex2f(19.45, 7.95);
        glVertex2f(20.0, 8.1);
        glVertex2f(20.55, 7.95);
        glVertex2f(20.85, 7.7);
        glVertex2f(21.0, 7.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(19.0, 7.4);
        glVertex2f(19.15, 7.7);
        glVertex2f(19.45, 7.95);
        glVertex2f(20.0, 8.1);
        glVertex2f(20.55, 7.95);
        glVertex2f(20.85, 7.7);
        glVertex2f(21.0, 7.4);
    glEnd();
    color(0.25, 0.25, 0.27);
    glBegin(GL_POLYGON);
        glVertex2f(19.0, 7.2);
        glVertex2f(21.0, 7.2);
        glVertex2f(21.0, 7.4);
        glVertex2f(19.0, 7.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(19.0, 7.2);
        glVertex2f(21.0, 7.2);
        glVertex2f(21.0, 7.4);
        glVertex2f(19.0, 7.4);
    glEnd();
    colorNight(0.92, 0.88, 0.62, 1.0, 0.95, 0.55);
    glBegin(GL_POLYGON);
        glVertex2f(19.6, 6.4);
        glVertex2f(20.4, 6.4);
        glVertex2f(20.8, 7.2);
        glVertex2f(19.2, 7.2);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(19.6, 6.4);
        glVertex2f(20.4, 6.4);
        glVertex2f(20.8, 7.2);
        glVertex2f(19.2, 7.2);
    glEnd();
}

/* which thing is at the mouse point : 0-4 = buildings, 5 = shop, -1 = nothing (sky) */
int hit(float x, float y)
{
    if (x > 7 && x < 18 && y < 9) return 5;               /* shop           */
    if (x > -15 && x < -7 && y < 28) return 0;            /* new left       */
    if (x > -5 && x < 2 && y < 27) return 1;              /* old left       */
    if (x > 6.5 && x < 14 && y < 28.5) return 2;          /* middle         */
    if (x > 16 && x < 28 && y < 28) return 3;             /* old right      */
    if (x > 31 && x < 40 && y < 26) return 4;             /* new right      */
    return -1;
}

void mouse(int button, int state, int mx, int my)
{
    float x, y;
    int what;

    if (state != GLUT_DOWN) return;

    /* change window pixel position into scene position */
    x = -15 + mx * 55.0 / glutGet(GLUT_WINDOW_WIDTH);
    y = 43 - my * 43.0 / glutGet(GLUT_WINDOW_HEIGHT);
    what = hit(x, y);

    if (button == GLUT_LEFT_BUTTON)
    {
        if (what == 5)
            doorWant = 1 - doorWant;                       /* open / close shop door */
        else if (what >= 0)
            neonIndex[what] = (neonIndex[what] + 1) % 6;   /* next neon colour */
        else if (y > 15)
        {
            carSpeed = carSpeed + 0.05;                    /* sky : car faster */
            if (carSpeed > 1.0) carSpeed = 1.0;
        }
    }

    if (button == GLUT_RIGHT_BUTTON && what == -1 && y > 15)
    {
        carSpeed = carSpeed - 0.05;                        /* sky : car slower */
        if (carSpeed < 0.0) carSpeed = 0.0;
    }
}

void keyboard(unsigned char key, int x, int y)
{
    if (key == 'd' || key == 'D')
    {
        night = 0;
        light = 1.0;
    }
    if (key == 'n' || key == 'N')
    {
        night = 1;
        light = 0.35;
    }
}

/* runs again and again (about 60 times in one second) */
void update(int value)
{
    /* car and train */
    carX = carX + carSpeed;
    if (carX > 40) carX = -23;
    trainX = trainX + trainSpeed;
    if (trainX > 40) trainX = -25;

    /* clouds : each cloud has its own slow speed */
    cloud1 = cloud1 + 0.006;
    cloud2 = cloud2 + 0.012;
    cloud3 = cloud3 + 0.02;
    if (cloud1 > 53) cloud1 = -9;
    if (cloud2 > 32) cloud2 = -31;
    if (cloud3 > 18) cloud3 = -46;

    /* trees sway left and right */
    treeTime = treeTime + 0.05;
    treeAngle1 = 2.5 * sin(treeTime);
    treeAngle2 = 2.5 * sin(treeTime + 1.5);

    /* shop doors slide open / close */
    if (doorWant == 1 && doorOpen < 2.0) doorOpen = doorOpen + 0.06;
    if (doorWant == 0 && doorOpen > 0.0) doorOpen = doorOpen - 0.06;

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void display()
{
    if (night == 1)
        glClearColor(0.04, 0.05, 0.12, 1.0);      /* night sky */
    else
        glClearColor(0.78, 0.84, 0.88, 1.0);      /* day sky */
    glClear(GL_COLOR_BUFFER_BIT);

    drawSky();
    drawBuildings();
    drawNewBuildings();
    drawBillboard();
    drawCar();
    drawWalls();
    drawGround();
    drawBridge();
    drawTrain();
    drawShop();
    drawPowerBox();
    drawTrees();
    drawLamps();

    glutSwapBuffers();
}

void init()
{
    gluOrtho2D(-15, 40, 0, 43);
    glEnable(GL_BLEND);                                  /* for the soft lamp light */
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1000, 780);
    glutInitWindowPosition(50, 30);
    glutCreateWindow("Shop, Metro and Buildings");
    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16, update, 0);
    glutMainLoop();
    return 0;
}