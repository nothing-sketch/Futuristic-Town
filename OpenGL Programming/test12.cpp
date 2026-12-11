#include <GL/glut.h>
#include <math.h>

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

void circle(float cx, float cy, float rad, float r, float g, float b)
{
        glBegin(GL_POLYGON);
    for(int i = 0; i < 200; i++)
    {
        glColor3f(r, g, b);

        float pi = 3.1416;
        float A = (i * 2 * pi) / 200;

        float x = rad * cos(A);
        float y = rad * sin(A);

        glVertex2f(cx + x, cy + y);
    }
    glEnd();

}

/* Thin dark line (same dark color as the borders) */
void line(float x1, float y1, float x2, float y2)
{
    glColor3f(0.1, 0.1, 0.1);
    glLineWidth(1.0);
    glBegin(GL_LINES);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
    glEnd();
}

/* Glass window mark: "black" mark in GeoGebra.
   Slightly darker than the glass, low opacity, thin */
void blackMark(float x1, float y1, float x2, float y2)
{
    glColor4f(0.25, 0.4, 0.5, 0.45);
    glLineWidth(1.0);
    glBegin(GL_LINES);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
    glEnd();
}

/* Glass window mark: "purple" mark in GeoGebra.
   A little deeper than the black mark, slightly thicker */
void purpleMark(float x1, float y1, float x2, float y2)
{
    glColor4f(0.25, 0.3, 0.55, 0.7);
    glLineWidth(2.5);
    glBegin(GL_LINES);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
    glEnd();
    glLineWidth(1.0);
}

/* Sun and clouds */
void drawSky()
{
    circle(34.41, 38.1, 2.51, 0.9, 0.82, 0.5);
    circle(-11.45, 35.6, 1.29, 0.91, 0.93, 0.95);
    circle(-10.11, 36.71, 1.18, 0.91, 0.93, 0.95);
    circle(-8.33, 35.9, 1.14, 0.91, 0.93, 0.95);
    circle(-9.81, 34.86, 0.96, 0.91, 0.93, 0.95);
    circle(9.71, 35.99, 1.03, 0.91, 0.93, 0.95);
    circle(10.74, 37.24, 0.91, 0.91, 0.93, 0.95);
    circle(12.34, 37.52, 0.92, 0.91, 0.93, 0.95);
    circle(13.37, 36.25, 1.08, 0.91, 0.93, 0.95);
    circle(11.59, 35.97, 0.95, 0.91, 0.93, 0.95);
    circle(25.2, 41.47, 1.17, 0.91, 0.93, 0.95);
    circle(26.69, 41.19, 1.42, 0.91, 0.93, 0.95);
    circle(24.95, 39.43, 1.27, 0.91, 0.93, 0.95);
    circle(26.82, 39.4, 1.16, 0.91, 0.93, 0.95);
    circle(28.02, 40.41, 0.96, 0.91, 0.93, 0.95);
    circle(23.48, 40.69, 1.36, 0.91, 0.93, 0.95);
    /* new cloud at the top */
    circle(-0.83, 41.3, 0.96, 0.91, 0.93, 0.95);
    circle(0.43, 41.85, 0.68, 0.91, 0.93, 0.95);
    circle(1.21, 42.12, 0.66, 0.91, 0.93, 0.95);
    circle(2.02, 41.79, 0.58, 0.91, 0.93, 0.95);
    circle(2.87, 42.14, 0.66, 0.91, 0.93, 0.95);
    circle(3.38, 41.46, 0.5, 0.91, 0.93, 0.95);
    circle(4.11, 41.48, 0.85, 0.91, 0.93, 0.95);
    circle(-0.19, 40.85, 0.65, 0.91, 0.93, 0.95);
    circle(0.8, 40.86, 0.76, 0.91, 0.93, 0.95);
    circle(1.92, 41.05, 0.7, 0.91, 0.93, 0.95);
    circle(2.77, 40.86, 0.87, 0.91, 0.93, 0.95);
    circle(2.06, 42.86, 0.65, 0.91, 0.93, 0.95);
}

/* Buildings */
void drawBuildings()
{
    glColor3f(0.6, 0.55, 0.5);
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
    glColor3f(0.6, 0.55, 0.5);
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
    glColor3f(0.52, 0.68, 0.74);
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
    glColor3f(0.5, 0.54, 0.58);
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
    glColor3f(0.52, 0.68, 0.74);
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
    /* window marks on the glass building (thin, low opacity) */
    blackMark(11.0, 24.75, 11.0, 1.41);
    blackMark(12.0, 24.5, 11.99, 1.41);
    blackMark(13.01, 24.28, 13.0, 1.4);
    blackMark(10.0, 24.0, 14.0, 24.0);
    blackMark(10.0, 23.0, 14.0, 23.0);
    blackMark(10.0, 22.0, 14.0, 22.0);
    blackMark(10.0, 21.0, 14.0, 21.0);
    blackMark(10.0, 20.0, 14.0, 20.0);
    blackMark(10.0, 19.0, 14.0, 19.0);
    blackMark(10.0, 18.0, 14.0, 18.0);
    blackMark(10.0, 17.0, 14.0, 17.0);
    blackMark(10.0, 16.0, 14.0, 16.0);
    blackMark(10.0, 15.0, 14.0, 15.0);
    blackMark(10.0, 14.0, 14.0, 14.0);
    blackMark(10.0, 13.0, 14.0, 13.0);
    blackMark(10.0, 12.0, 14.0, 12.0);
    blackMark(10.0, 11.0, 14.0, 11.0);
    blackMark(10.0, 10.0, 14.0, 10.0);
    blackMark(10.0, 9.0, 14.0, 9.0);
    rect(16.0, 1.4, 20.0, 22.0, 0.58, 0.5, 0.46);
    glColor3f(0.58, 0.5, 0.46);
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
    rect(24.0, 1.4, 28.0, 22.0, 0.58, 0.5, 0.46);
    line(-2.0, 27.0, -2.0, 1.4);
    rect(-1.5, 5.5, -0.5, 6.5, 0.42, 0.52, 0.62);
    rect(-1.5, 9.5, -0.5, 10.5, 0.42, 0.52, 0.62);
    rect(-1.5, 11.5, -0.5, 12.5, 0.42, 0.52, 0.62);
    rect(-1.5, 15.5, -0.5, 16.5, 0.42, 0.52, 0.62);
    rect(-1.5, 17.5, -0.5, 18.5, 0.42, 0.52, 0.62);
    rect(-1.5, 19.5, -0.5, 20.5, 0.42, 0.52, 0.62);
    rect(-1.5, 21.5, -0.5, 22.5, 0.42, 0.52, 0.62);
    rect(-1.5, 23.5, -0.5, 24.5, 0.42, 0.52, 0.62);
    rect(-1.5, 25.5, -0.5, 26.5, 0.42, 0.52, 0.62);
    rect(0.5, 5.5, 1.5, 6.5, 0.42, 0.52, 0.62);
    rect(0.5, 7.5, 1.5, 8.5, 0.42, 0.52, 0.62);
    rect(0.5, 9.5, 1.5, 10.5, 0.42, 0.52, 0.62);
    rect(0.5, 11.5, 1.5, 12.5, 0.42, 0.52, 0.62);
    rect(0.5, 15.5, 1.5, 16.5, 0.42, 0.52, 0.62);
    rect(0.5, 17.5, 1.5, 18.5, 0.42, 0.52, 0.62);
    rect(0.5, 19.5, 1.5, 20.5, 0.42, 0.52, 0.62);
    rect(0.5, 21.5, 1.5, 22.5, 0.42, 0.52, 0.62);
    rect(0.5, 23.5, 1.5, 24.5, 0.42, 0.52, 0.62);
    rect(0.5, 25.5, 1.5, 26.5, 0.42, 0.52, 0.62);
}

/* Two new buildings (left and right) */
void drawNewBuildings()
{
    /* ---------- far-left building : full glass ---------- */
    glBegin(GL_POLYGON);
        glColor4f(0.48, 0.68, 0.8, 0.85);
        glVertex2f(-11.0, 1.4);
        glColor4f(0.48, 0.68, 0.8, 0.85);
        glVertex2f(-15.0, 1.4);
        glColor4f(0.66, 0.84, 0.92, 0.85);
        glVertex2f(-15.0, 26.0);
        glColor4f(0.66, 0.84, 0.92, 0.85);
        glVertex2f(-14.31, 25.88);
        glColor4f(0.66, 0.84, 0.92, 0.85);
        glVertex2f(-13.61, 25.9);
        glColor4f(0.66, 0.84, 0.92, 0.85);
        glVertex2f(-12.93, 26.07);
        glColor4f(0.66, 0.84, 0.92, 0.85);
        glVertex2f(-12.3, 26.39);
        glColor4f(0.66, 0.84, 0.92, 0.85);
        glVertex2f(-11.75, 26.83);
        glColor4f(0.66, 0.84, 0.92, 0.85);
        glVertex2f(-11.31, 27.37);
        glColor4f(0.66, 0.84, 0.92, 0.85);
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
    glBegin(GL_POLYGON);
        glColor4f(0.42, 0.62, 0.76, 0.85);
        glVertex2f(-11.0, 1.4);
        glColor4f(0.6, 0.8, 0.9, 0.85);
        glVertex2f(-11.0, 28.0);
        glColor4f(0.6, 0.8, 0.9, 0.85);
        glVertex2f(-10.77, 27.17);
        glColor4f(0.6, 0.8, 0.9, 0.85);
        glVertex2f(-10.4, 26.4);
        glColor4f(0.6, 0.8, 0.9, 0.85);
        glVertex2f(-9.91, 25.7);
        glColor4f(0.6, 0.8, 0.9, 0.85);
        glVertex2f(-9.3, 25.09);
        glColor4f(0.6, 0.8, 0.9, 0.85);
        glVertex2f(-8.6, 24.6);
        glColor4f(0.6, 0.8, 0.9, 0.85);
        glVertex2f(-7.83, 24.23);
        glColor4f(0.6, 0.8, 0.9, 0.85);
        glVertex2f(-7.0, 24.0);
        glColor4f(0.42, 0.62, 0.76, 0.85);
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
    /* black marks : thin */
    blackMark(-13.0, 26.05, -13.0, 1.4);
    blackMark(-8.98, 24.84, -8.98, 1.41);
    blackMark(-7.98, 24.29, -8.0, 1.44);
    blackMark(-15.0, 24.04, -7.0, 24.0);
    blackMark(-15.0, 20.0, -7.0, 20.02);
    blackMark(-15.0, 16.1, -7.0, 16.06);
    blackMark(-15.0, 14.0, -7.0, 14.0);
    blackMark(-15.0, 12.04, -7.0, 12.07);
    blackMark(-15.0, 8.08, -7.0, 7.98);
    /* purple marks : slightly thicker and deeper */
    purpleMark(-14.0, 25.87, -13.98, 1.42);
    purpleMark(-11.96, 26.63, -12.0, 1.4);
    purpleMark(-10.0, 1.4, -9.99, 25.8);
    purpleMark(-15.0, 22.03, -7.0, 22.0);
    purpleMark(-15.0, 18.0, -7.0, 18.02);
    purpleMark(-15.0, 10.0, -7.0, 10.02);
    purpleMark(-15.0, 5.91, -7.0, 5.98);
    /* antenna on top */
    glColor3f(0.1, 0.1, 0.1);
    glLineWidth(2.0);
    glBegin(GL_LINES);
        glVertex2f(-11.0, 28.0);
        glVertex2f(-11.0, 31.0);
    glEnd();
    glLineWidth(1.0);
    circle(-11.0, 31.0, 0.38, 0.25, 0.25, 0.27);

    /* ---------- far-right building ---------- */
    /* back part : normal building color */
    glColor3f(0.56, 0.54, 0.6);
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
    /* front part : glass */
    glBegin(GL_POLYGON);
        glColor4f(0.46, 0.66, 0.78, 0.85);
        glVertex2f(31.0, 1.4);
        glColor4f(0.66, 0.84, 0.92, 0.85);
        glVertex2f(31.0, 20.0);
        glColor4f(0.66, 0.84, 0.92, 0.85);
        glVertex2f(38.0, 18.0);
        glColor4f(0.46, 0.66, 0.78, 0.85);
        glVertex2f(34.0, 1.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(31.0, 1.4);
        glVertex2f(31.0, 20.0);
        glVertex2f(38.0, 18.0);
        glVertex2f(34.0, 1.4);
    glEnd();
}

/* Billboard */
void drawBillboard()
{
    rect(18.8, 28.0, 19.2, 30.2, 0.0, 0.0, 0.0);
    glColor3f(0.0, 0.0, 0.0);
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
    rect(24.8, 28.0, 25.2, 30.2, 0.0, 0.0, 0.0);
    glColor3f(0.0, 0.0, 0.0);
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
    rect(17.0, 30.6, 27.0, 34.0, 0.0, 0.0, 0.0);
    rect(17.4, 31.0, 26.6, 33.6, 0.8, 0.78, 0.68);
}

/* Car */
void drawCar()
{
    glColor3f(0.55, 0.3, 0.3);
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
    glColor3f(0.45, 0.25, 0.25);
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
    glColor3f(0.65, 0.8, 0.86);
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
    glColor3f(0.65, 0.8, 0.86);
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
    rect(2.2, 30.8, 3.8, 31.2, 0.15, 0.15, 0.15);
    rect(5.0, 30.8, 6.6, 31.2, 0.15, 0.15, 0.15);
    rect(2.1, 32.4, 2.5, 32.5, 0.15, 0.15, 0.15);
    rect(4.1, 32.4, 4.5, 32.5, 0.15, 0.15, 0.15);
    glColor3f(0.85, 0.8, 0.55);
    glBegin(GL_POLYGON);
        glVertex2f(7.4, 32.3);
        glVertex2f(7.74, 32.26);
        glVertex2f(7.73, 32.11);
        glVertex2f(7.66, 32.11);
        glVertex2f(7.67, 32.21);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(7.4, 32.3);
        glVertex2f(7.74, 32.26);
        glVertex2f(7.73, 32.11);
        glVertex2f(7.66, 32.11);
        glVertex2f(7.67, 32.21);
    glEnd();
    glColor3f(0.7, 0.25, 0.25);
    glBegin(GL_POLYGON);
        glVertex2f(1.4, 32.4);
        glVertex2f(1.05, 32.3);
        glVertex2f(1.05, 32.0);
        glVertex2f(1.2, 32.0);
        glVertex2f(1.2, 32.25);
        glVertex2f(1.4, 32.3);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(1.4, 32.4);
        glVertex2f(1.05, 32.3);
        glVertex2f(1.05, 32.0);
        glVertex2f(1.2, 32.0);
        glVertex2f(1.2, 32.25);
        glVertex2f(1.4, 32.3);
    glEnd();
    /* window and door lines */
    line(4.0, 33.59, 4.0, 32.59);
    line(4.0, 32.59, 4.0, 31.0);
    line(2.2, 30.97, 3.8, 30.98);
    line(5.0, 30.99, 6.6, 31.0);
}

/* Car 2 (left, in front of the glass building) */
void drawCar2()
{
    glColor3f(0.3, 0.38, 0.5);
    glBegin(GL_POLYGON);
        glVertex2f(-14.0, 23.0);
        glVertex2f(-13.5, 22.01);
        glVertex2f(-7.0, 22.0);
        glVertex2f(-6.6, 23.37);
        glVertex2f(-14.01, 23.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(-14.0, 23.0);
        glVertex2f(-13.5, 22.01);
        glVertex2f(-7.0, 22.0);
        glVertex2f(-6.6, 23.37);
        glVertex2f(-14.01, 23.4);
    glEnd();
    glColor3f(0.22, 0.3, 0.42);
    glBegin(GL_POLYGON);
        glVertex2f(-14.01, 23.4);
        glVertex2f(-11.01, 24.42);
        glVertex2f(-6.6, 23.37);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(-14.01, 23.4);
        glVertex2f(-11.01, 24.42);
        glVertex2f(-6.6, 23.37);
    glEnd();
    glColor3f(0.65, 0.8, 0.86);
    glBegin(GL_POLYGON);
        glVertex2f(-13.09, 23.57);
        glVertex2f(-11.15, 24.18);
        glVertex2f(-11.15, 23.57);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(-13.09, 23.57);
        glVertex2f(-11.15, 24.18);
        glVertex2f(-11.15, 23.57);
    glEnd();
    glColor3f(0.65, 0.8, 0.86);
    glBegin(GL_POLYGON);
        glVertex2f(-10.83, 24.18);
        glVertex2f(-9.2, 23.87);
        glVertex2f(-9.2, 23.56);
        glVertex2f(-10.82, 23.56);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(-10.83, 24.18);
        glVertex2f(-9.2, 23.87);
        glVertex2f(-9.2, 23.56);
        glVertex2f(-10.82, 23.56);
    glEnd();
    rect(-13.0, 21.8, -11.6, 22.2, 0.15, 0.15, 0.15);
    rect(-8.8, 21.8, -7.4, 22.2, 0.15, 0.15, 0.15);
    rect(-11.6, 23.2, -11.1, 23.3, 0.15, 0.15, 0.15);
    rect(-9.6, 23.2, -9.1, 23.3, 0.15, 0.15, 0.15);
    glColor3f(0.85, 0.8, 0.55);
    glBegin(GL_POLYGON);
        glVertex2f(-7.0, 23.28);
        glVertex2f(-6.73, 23.28);
        glVertex2f(-6.8, 23.0);
        glVertex2f(-6.93, 23.0);
        glVertex2f(-6.87, 23.2);
        glVertex2f(-7.2, 23.2);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(-7.0, 23.28);
        glVertex2f(-6.73, 23.28);
        glVertex2f(-6.8, 23.0);
        glVertex2f(-6.93, 23.0);
        glVertex2f(-6.87, 23.2);
        glVertex2f(-7.2, 23.2);
    glEnd();
    glColor3f(0.7, 0.25, 0.25);
    glBegin(GL_POLYGON);
        glVertex2f(-13.89, 23.3);
        glVertex2f(-13.11, 23.31);
        glVertex2f(-13.11, 23.19);
        glVertex2f(-13.71, 23.2);
        glVertex2f(-13.71, 23.0);
        glVertex2f(-13.88, 23.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(-13.89, 23.3);
        glVertex2f(-13.11, 23.31);
        glVertex2f(-13.11, 23.19);
        glVertex2f(-13.71, 23.2);
        glVertex2f(-13.71, 23.0);
        glVertex2f(-13.88, 23.0);
    glEnd();
    /* window and door lines */
    line(-11.01, 24.42, -11.0, 22.01);
    line(-8.98, 23.93, -8.98, 22.0);
}

/* Car 3 (right, above the glass building) */
void drawCar3()
{
    glColor3f(0.35, 0.45, 0.35);
    glBegin(GL_POLYGON);
        glVertex2f(31.5, 28.5);
        glVertex2f(31.0, 28.0);
        glVertex2f(31.5, 27.5);
        glVertex2f(36.0, 27.5);
        glVertex2f(36.2, 28.2);
        glVertex2f(35.8, 28.5);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(31.5, 28.5);
        glVertex2f(31.0, 28.0);
        glVertex2f(31.5, 27.5);
        glVertex2f(36.0, 27.5);
        glVertex2f(36.2, 28.2);
        glVertex2f(35.8, 28.5);
    glEnd();
    glColor3f(0.26, 0.36, 0.26);
    glBegin(GL_POLYGON);
        glVertex2f(32.5, 28.5);
        glVertex2f(33.2, 29.2);
        glVertex2f(35.2, 29.0);
        glVertex2f(35.59, 28.5);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(32.5, 28.5);
        glVertex2f(33.2, 29.2);
        glVertex2f(35.2, 29.0);
        glVertex2f(35.59, 28.5);
    glEnd();
    glColor3f(0.65, 0.8, 0.86);
    glBegin(GL_POLYGON);
        glVertex2f(32.66, 28.57);
        glVertex2f(33.22, 29.14);
        glVertex2f(34.25, 29.05);
        glVertex2f(34.25, 28.57);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(32.66, 28.57);
        glVertex2f(33.22, 29.14);
        glVertex2f(34.25, 29.05);
        glVertex2f(34.25, 28.57);
    glEnd();
    glColor3f(0.65, 0.8, 0.86);
    glBegin(GL_POLYGON);
        glVertex2f(34.3, 29.05);
        glVertex2f(35.16, 28.97);
        glVertex2f(35.48, 28.57);
        glVertex2f(34.3, 28.57);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(34.3, 29.05);
        glVertex2f(35.16, 28.97);
        glVertex2f(35.48, 28.57);
        glVertex2f(34.3, 28.57);
    glEnd();
    rect(32.1, 27.4, 33.3, 27.6, 0.15, 0.15, 0.15);
    rect(34.9, 27.4, 35.8, 27.6, 0.15, 0.15, 0.15);
    rect(34.2, 28.4, 33.95, 28.45, 0.15, 0.15, 0.15);
    rect(35.55, 28.4, 35.3, 28.45, 0.15, 0.15, 0.15);
    glColor3f(0.85, 0.8, 0.55);
    glBegin(GL_POLYGON);
        glVertex2f(36.01, 28.29);
        glVertex2f(36.16, 28.18);
        glVertex2f(36.08, 27.95);
        glVertex2f(36.03, 27.95);
        glVertex2f(36.11, 28.17);
        glVertex2f(35.98, 28.26);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(36.01, 28.29);
        glVertex2f(36.16, 28.18);
        glVertex2f(36.08, 27.95);
        glVertex2f(36.03, 27.95);
        glVertex2f(36.11, 28.17);
        glVertex2f(35.98, 28.26);
    glEnd();
    glColor3f(0.7, 0.25, 0.25);
    glBegin(GL_POLYGON);
        glVertex2f(31.1, 28.0);
        glVertex2f(31.53, 28.45);
        glVertex2f(31.7, 28.45);
        glVertex2f(31.7, 28.38);
        glVertex2f(31.56, 28.38);
        glVertex2f(31.2, 28.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(31.1, 28.0);
        glVertex2f(31.53, 28.45);
        glVertex2f(31.7, 28.45);
        glVertex2f(31.7, 28.38);
        glVertex2f(31.56, 28.38);
        glVertex2f(31.2, 28.0);
    glEnd();
    /* window and door lines */
    line(34.28, 29.09, 34.28, 28.5);
    line(34.28, 28.5, 34.28, 27.5);
}

/* Walls */
void drawWalls()
{
    glColor3f(0.62, 0.6, 0.56);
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
    glColor3f(0.62, 0.6, 0.56);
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

/* Glass entrance doors of the two new buildings */
void drawDoors()
{
    rect(-10.0, 1.4, -6.5, 5.5, 0.4, 0.58, 0.68);
    rect(31.0, 1.4, 35.0, 7.0, 0.4, 0.58, 0.68);
}

/* Ground */
void drawGround()
{
    rect(-15.0, 0.0, 40.0, 1.0, 0.3, 0.3, 0.32);
    rect(-15.0, 1.0, 40.0, 1.4, 0.6, 0.6, 0.58);
}

/* Metro Bridge */
void drawBridge()
{
    rect(2.0, 1.4, 3.5, 12.0, 0.55, 0.55, 0.55);
    rect(21.5, 1.4, 23.0, 12.0, 0.55, 0.55, 0.55);
    glColor3f(0.55, 0.55, 0.55);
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
    glColor3f(0.55, 0.55, 0.55);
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
    rect(-5.0, 13.5, 29.5, 14.0, 0.55, 0.55, 0.55);
    rect(-15.0, 14.0, 40.0, 15.0, 0.55, 0.55, 0.55);
    glColor3f(0.42, 0.42, 0.44);
    glBegin(GL_POLYGON);
        glVertex2f(-15.0, 13.5);
        glVertex2f(40.0, 13.5);
        glVertex2f(40.0, 14.0);
        glVertex2f(-15.0, 14.0);
    glEnd();
}

/* Metro Train on the bridge */
void drawTrain()
{
    rect(5.8, 15.0, 7.0, 17.4, 0.3, 0.34, 0.4);
    rect(12.0, 15.0, 13.0, 17.4, 0.3, 0.34, 0.4);
    rect(18.0, 15.0, 19.0, 17.4, 0.3, 0.34, 0.4);
    glColor3f(0.5, 0.56, 0.64);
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
    glColor3f(0.5, 0.56, 0.64);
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
    glColor3f(0.5, 0.56, 0.64);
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
    glColor3f(0.5, 0.56, 0.64);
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
    rect(2.4, 15.0, 3.4, 17.0, 0.3, 0.34, 0.4);
    rect(9.0, 15.0, 10.0, 17.0, 0.3, 0.34, 0.4);
    rect(15.0, 15.0, 16.0, 17.0, 0.3, 0.34, 0.4);
    rect(21.6, 15.0, 22.6, 17.0, 0.3, 0.34, 0.4);
    rect(4.0, 16.2, 5.8, 16.8, 0.3, 0.34, 0.4);
    rect(7.0, 16.2, 8.6, 16.8, 0.3, 0.34, 0.4);
    rect(10.4, 16.2, 12.0, 16.8, 0.3, 0.34, 0.4);
    rect(13.0, 16.2, 14.6, 16.8, 0.3, 0.34, 0.4);
    rect(16.4, 16.2, 18.0, 16.8, 0.3, 0.34, 0.4);
    rect(19.0, 16.2, 20.6, 16.8, 0.3, 0.34, 0.4);
    glColor3f(0.62, 0.78, 0.85);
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
    glColor3f(0.62, 0.78, 0.85);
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
    /* new inner windows of the two front triangles */
    glColor3f(0.55, 0.72, 0.78);
    glBegin(GL_POLYGON);
        glVertex2f(1.15, 16.05);
        glVertex2f(1.95, 16.85);
        glVertex2f(1.95, 16.05);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(1.15, 16.05);
        glVertex2f(1.95, 16.85);
        glVertex2f(1.95, 16.05);
    glEnd();
    glColor3f(0.55, 0.72, 0.78);
    glBegin(GL_POLYGON);
        glVertex2f(23.1, 16.05);
        glVertex2f(23.8, 16.05);
        glVertex2f(23.1, 16.8);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(23.1, 16.05);
        glVertex2f(23.8, 16.05);
        glVertex2f(23.1, 16.8);
    glEnd();
    rect(2.5, 16.1, 2.8, 16.9, 0.62, 0.78, 0.85);
    rect(3.0, 16.1, 3.3, 16.9, 0.62, 0.78, 0.85);
    rect(9.1, 16.1, 9.4, 16.9, 0.62, 0.78, 0.85);
    rect(9.6, 16.1, 9.9, 16.9, 0.62, 0.78, 0.85);
    rect(15.1, 16.1, 15.4, 16.9, 0.62, 0.78, 0.85);
    rect(15.6, 16.1, 15.9, 16.9, 0.62, 0.78, 0.85);
    rect(21.7, 16.1, 22.0, 16.9, 0.62, 0.78, 0.85);
    rect(22.2, 16.1, 22.5, 16.9, 0.62, 0.78, 0.85);
    rect(4.1, 16.3, 4.9, 16.7, 0.62, 0.78, 0.85);
    rect(5.1, 16.3, 5.7, 16.7, 0.62, 0.78, 0.85);
    rect(7.1, 16.3, 7.7, 16.7, 0.62, 0.78, 0.85);
    rect(7.9, 16.3, 8.5, 16.7, 0.62, 0.78, 0.85);
    rect(10.5, 16.3, 11.1, 16.7, 0.62, 0.78, 0.85);
    rect(11.3, 16.3, 11.9, 16.7, 0.62, 0.78, 0.85);
    rect(13.1, 16.3, 13.7, 16.7, 0.62, 0.78, 0.85);
    rect(13.9, 16.3, 14.5, 16.7, 0.62, 0.78, 0.85);
    rect(16.5, 16.3, 17.1, 16.7, 0.62, 0.78, 0.85);
    rect(17.3, 16.3, 17.9, 16.7, 0.62, 0.78, 0.85);
    rect(19.1, 16.3, 19.7, 16.7, 0.62, 0.78, 0.85);
    rect(19.9, 16.3, 20.5, 16.7, 0.62, 0.78, 0.85);
    /* window dividers and door lines */
    line(5.0, 16.82, 5.0, 16.21);
    line(7.8, 16.8, 7.8, 16.2);
    line(11.2, 16.8, 11.2, 16.2);
    line(13.8, 16.8, 13.8, 16.2);
    line(17.2, 16.8, 17.2, 16.2);
    line(19.8, 16.8, 19.8, 16.2);
    line(2.9, 17.01, 2.9, 15.0);
    line(9.5, 17.0, 9.5, 15.0);
    line(15.5, 17.0, 15.5, 15.0);
    line(22.1, 17.0, 22.1, 15.0);
}

/* Shop */
void drawShop()
{
    rect(8.0, 1.4, 17.0, 7.0, 0.68, 0.58, 0.48);
    rect(8.0, 1.4, 10.0, 7.0, 0.52, 0.42, 0.38);
    rect(15.0, 1.4, 17.0, 7.0, 0.52, 0.42, 0.38);
    rect(7.0, 7.0, 18.0, 9.0, 0.45, 0.36, 0.32);
    rect(7.2, 7.2, 17.8, 8.8, 0.33, 0.38, 0.42);
    rect(10.0, 1.4, 12.5, 7.0, 0.3, 0.3, 0.3);
    rect(12.5, 1.4, 15.0, 7.0, 0.3, 0.3, 0.3);
    rect(10.2, 1.6, 12.2, 6.8, 0.62, 0.78, 0.84);
    rect(12.8, 1.6, 14.8, 6.8, 0.62, 0.78, 0.84);
    rect(10.2, 1.6, 11.5, 5.5, 0.55, 0.72, 0.78);
    rect(13.5, 1.6, 14.8, 5.5, 0.55, 0.72, 0.78);
    rect(10.2, 1.6, 11.5, 1.8, 0.3, 0.3, 0.3);
    rect(13.5, 1.6, 14.8, 1.8, 0.3, 0.3, 0.3);
    rect(10.2, 2.5, 11.5, 2.7, 0.3, 0.3, 0.3);
    rect(13.5, 2.5, 14.8, 2.7, 0.3, 0.3, 0.3);
    rect(10.2, 3.5, 11.5, 3.7, 0.3, 0.3, 0.3);
    rect(13.5, 3.5, 14.8, 3.7, 0.3, 0.3, 0.3);
    rect(10.2, 4.5, 11.5, 4.7, 0.3, 0.3, 0.3);
    rect(13.5, 4.5, 14.8, 4.7, 0.3, 0.3, 0.3);
    rect(12.32, 4.04, 12.44, 4.57, 0.3, 0.3, 0.3);
    rect(12.56, 4.04, 12.68, 4.55, 0.3, 0.3, 0.3);
}

/* Power box beside the shop */
void drawPowerBox()
{
    rect(17.0, 1.4, 20.0, 1.8, 0.28, 0.38, 0.34);
    rect(17.0, 1.8, 20.0, 5.0, 0.38, 0.5, 0.44);
    rect(17.5, 2.5, 19.5, 5.0, 0.32, 0.43, 0.38);
}

/* Trees */
void drawTrees()
{
    rect(-3.0, 1.4, 0.0, 2.0, 0.45, 0.45, 0.42);
    rect(25.0, 1.4, 28.0, 2.0, 0.45, 0.45, 0.42);
    glColor3f(0.4, 0.3, 0.22);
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
    glColor3f(0.4, 0.3, 0.22);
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
    circle(-4.84, 8.14, 1.17, 0.3, 0.45, 0.3);
    circle(-3.62, 9.45, 1.27, 0.3, 0.45, 0.3);
    circle(-1.9, 9.45, 1.16, 0.3, 0.45, 0.3);
    circle(-0.27, 8.76, 1.13, 0.3, 0.45, 0.3);
    circle(0.0, 7.0, 1.26, 0.3, 0.45, 0.3);
    circle(-4.11, 6.4, 1.24, 0.3, 0.45, 0.3);
    circle(-3.0, 8.0, 1.27, 0.3, 0.45, 0.3);
    circle(-1.36, 7.79, 1.44, 0.3, 0.45, 0.3);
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
}

/* Bushes at the bottom (far left and far right) */
void drawBushes()
{
    /* left bush */
    rect(-14.0, 1.4, -11.0, 2.0, 0.45, 0.45, 0.42);
    circle(-13.97, 2.45, 0.59, 0.3, 0.45, 0.3);
    circle(-13.29, 2.51, 0.61, 0.3, 0.45, 0.3);
    circle(-12.54, 2.26, 0.45, 0.3, 0.45, 0.3);
    circle(-12.31, 2.9, 0.68, 0.3, 0.45, 0.3);
    circle(-11.72, 2.36, 0.46, 0.3, 0.45, 0.3);
    circle(-11.15, 2.55, 0.57, 0.3, 0.45, 0.3);
    /* right bush */
    rect(36.0, 1.4, 39.0, 2.0, 0.45, 0.45, 0.42);
    circle(38.85, 2.28, 0.46, 0.3, 0.45, 0.3);
    circle(38.19, 2.28, 0.42, 0.3, 0.45, 0.3);
    circle(38.43, 2.82, 0.4, 0.3, 0.45, 0.3);
    circle(37.56, 2.3, 0.42, 0.3, 0.45, 0.3);
    circle(37.79, 2.66, 0.31, 0.3, 0.45, 0.3);
    circle(37.0, 2.0, 0.37, 0.3, 0.45, 0.3);
    circle(37.0, 2.5, 0.47, 0.3, 0.45, 0.3);
    circle(36.37, 2.38, 0.51, 0.3, 0.45, 0.3);
    circle(37.29, 2.93, 0.44, 0.3, 0.45, 0.3);
}

/* Lamp posts */
void drawLamps()
{
    rect(4.4, 1.4, 5.6, 1.6, 0.25, 0.25, 0.27);
    glColor3f(0.25, 0.25, 0.27);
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
    rect(4.72, 2.0, 5.28, 2.2, 0.25, 0.25, 0.27);
    rect(4.8, 2.2, 5.2, 6.4, 0.25, 0.25, 0.27);
    glColor3f(0.25, 0.25, 0.27);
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
    rect(4.0, 7.2, 6.0, 7.4, 0.25, 0.25, 0.27);
    glColor3f(0.92, 0.88, 0.62);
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
    rect(21.2, 1.4, 22.4, 1.6, 0.25, 0.25, 0.27);
    glColor3f(0.25, 0.25, 0.27);
    glBegin(GL_POLYGON);
        glVertex2f(21.4, 1.6);
        glVertex2f(22.2, 1.6);
        glVertex2f(22.08, 2.0);
        glVertex2f(21.52, 2.0);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(21.4, 1.6);
        glVertex2f(22.2, 1.6);
        glVertex2f(22.08, 2.0);
        glVertex2f(21.52, 2.0);
    glEnd();
    rect(21.52, 2.0, 22.08, 2.2, 0.25, 0.25, 0.27);
    rect(21.6, 2.2, 22.0, 6.4, 0.25, 0.25, 0.27);
    glColor3f(0.25, 0.25, 0.27);
    glBegin(GL_POLYGON);
        glVertex2f(20.8, 7.4);
        glVertex2f(20.95, 7.7);
        glVertex2f(21.25, 7.95);
        glVertex2f(21.8, 8.1);
        glVertex2f(22.35, 7.95);
        glVertex2f(22.65, 7.7);
        glVertex2f(22.8, 7.4);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(20.8, 7.4);
        glVertex2f(20.95, 7.7);
        glVertex2f(21.25, 7.95);
        glVertex2f(21.8, 8.1);
        glVertex2f(22.35, 7.95);
        glVertex2f(22.65, 7.7);
        glVertex2f(22.8, 7.4);
    glEnd();
    rect(20.8, 7.2, 22.8, 7.4, 0.25, 0.25, 0.27);
    glColor3f(0.92, 0.88, 0.62);
    glBegin(GL_POLYGON);
        glVertex2f(21.4, 6.4);
        glVertex2f(22.2, 6.4);
        glVertex2f(22.6, 7.2);
        glVertex2f(21.0, 7.2);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);   /* border */
    glBegin(GL_LINE_LOOP);
        glVertex2f(21.4, 6.4);
        glVertex2f(22.2, 6.4);
        glVertex2f(22.6, 7.2);
        glVertex2f(21.0, 7.2);
    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawSky();
    drawBuildings();
    drawNewBuildings();
    drawBillboard();
    drawCar();
    drawCar2();
    drawCar3();
    drawWalls();
    drawDoors();
    drawGround();
    drawBridge();
    drawTrain();
    drawShop();
    drawPowerBox();
    drawTrees();
    drawBushes();
    drawLamps();

    glFlush();
}

void init()
{
    glClearColor(0.78, 0.84, 0.88, 1.0);

    /* needed for the see-through glass and the window marks */
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    gluOrtho2D(-15, 40, 0, 43);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1000, 780);
    glutInitWindowPosition(50, 30);
    glutCreateWindow("Shop, Metro and Buildings");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}