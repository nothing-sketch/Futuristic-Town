#include <windows.h>
#include <GL/glut.h>
#include <cmath>
#include <cstdlib>

const float PI = 3.1415926f;

// ================= GLOBAL VARIABLES =================

bool nightMode = false;
bool powerOn = true;
bool lampsOn = true;

int billboardPage = 0;
// Animation positions
float car1X = 80;
float car2X = 610;
float car3X = 920;

float metroX = 305;

float cloud1X = 100;
float cloud2X = 330;
float cloud3X = 700;
float cloud4X = 850;
float cloud5X = 520;

// Hover animation
float hover1 = 0;
float hover2 = 0;
float hover3 = 0;

// Animation speed
float carSpeed1 = 1.5f;
float carSpeed2 = 2.0f;
float carSpeed3 = 1.2f;

float metroSpeed = 1.0f;
float cloudSpeed = 0.25f;

// ================= BASIC DRAWING FUNCTIONS =================

// Set color
void setColor(float r, float g, float b)
{
    glColor3f(r, g, b);
}

// Draw rectangle
void rect(float x, float y, float w, float h,
    float r, float g, float b)
{
    setColor(r, g, b);

    glBegin(GL_QUADS);

    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);

    glEnd();
}

// Draw polygon
void polygon(const float p[][2], int n,
    float r, float g, float b)
{
    setColor(r, g, b);

    glBegin(GL_POLYGON);

    for (int i = 0; i < n; i++)
    {
        glVertex2f(p[i][0], p[i][1]);
    }

    glEnd();
}

// Draw line
void line(float x1, float y1, float x2, float y2,
    float r, float g, float b,
    float width = 1.0f)
{
    setColor(r, g, b);

    glLineWidth(width);

    glBegin(GL_LINES);

    glVertex2f(x1, y1);
    glVertex2f(x2, y2);

    glEnd();
}

// Draw circle
void circle(float x, float y, float radius,
    float r, float g, float b)
{
    setColor(r, g, b);

    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(x, y);

    for (int i = 0; i <= 72; i++)
    {
        float angle = 2 * PI * i / 72;

        glVertex2f(
            x + cosf(angle) * radius,
            y + sinf(angle) * radius
        );
    }

    glEnd();
}

// Draw circle outline
void ring(float x, float y, float radius,
    float r, float g, float b,
    float width = 2.0f)
{
    setColor(r, g, b);

    glLineWidth(width);

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < 72; i++)
    {
        float angle = 2 * PI * i / 72;

        glVertex2f(
            x + cosf(angle) * radius,
            y + sinf(angle) * radius
        );
    }

    glEnd();
}

// Draw rectangle outline
void outline(float x, float y, float w, float h,
    float r, float g, float b,
    float width = 2.0f)
{
    setColor(r, g, b);

    glLineWidth(width);

    glBegin(GL_LINE_LOOP);

    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);

    glEnd();
}

// Display text
void text(float x, float y, const char* s,
    float r, float g, float b,
    void* font = GLUT_BITMAP_8_BY_13)
{
    setColor(r, g, b);

    glRasterPos2f(x, y);

    while (*s)
    {
        glutBitmapCharacter(font, *s);
        s++;
    }
}

// ================= SKY =================

void drawSky()
{
    if (!nightMode)
    {
        // Day sky: multiple shades of blue

        rect(0, 0, 1200, 700,
            0.35f, 0.68f, 0.91f);

        rect(0, 0, 1200, 250,
            0.48f, 0.78f, 0.88f);

        rect(0, 250, 1200, 170,
            0.40f, 0.73f, 0.90f);

        rect(0, 420, 1200, 280,
            0.27f, 0.58f, 0.86f);

        // Sun glow
        circle(1015, 575, 66,
            1.0f, 0.84f, 0.42f);

        // Sun
        circle(1015, 575, 54,
            1.0f, 0.91f, 0.58f);
    }
    else
    {
        // Night sky: multiple shades of dark blue

        rect(0, 0, 1200, 700,
            0.025f, 0.045f, 0.15f);

        rect(0, 0, 1200, 250,
            0.045f, 0.08f, 0.22f);

        rect(0, 250, 1200, 190,
            0.035f, 0.065f, 0.20f);

        rect(0, 440, 1200, 260,
            0.015f, 0.025f, 0.12f);

        // Moon
        circle(1015, 575, 49,
            0.82f, 0.89f, 1.0f);

        // Moon shadow
        circle(1033, 590, 43,
            0.025f, 0.045f, 0.15f);

        // Stars
        for (int i = 0; i < 95; i++)
        {
            float x = (i * 137) % 1190 + 5;
            float y = 350 + (i * 83) % 330;

            float size = (i % 4 == 0) ? 2.0f : 1.1f;

            circle(x, y, size,
                0.72f, 0.87f, 1.0f);
        }
    }

    // Soft sky haze
    if (nightMode)
    {
        rect(0, 220, 1200, 26,
            0.05f, 0.10f, 0.22f);
    }
    else
    {
        rect(0, 220, 1200, 26,
            0.58f, 0.78f, 0.86f);
    }
}

// ================= CLOUDS =================

void cloud(float x, float y)
{
    float r, g, b;

    if (nightMode)
    {
        r = 0.09f;
        g = 0.16f;
        b = 0.29f;
    }
    else
    {
        r = 0.70f;
        g = 0.84f;
        b = 0.94f;
    }

    circle(x, y, 20, r, g, b);
    circle(x + 25, y + 12, 27, r, g, b);
    circle(x + 54, y + 1, 22, r, g, b);

    rect(x - 10, y - 15, 76, 21, r, g, b);
}

// ================= BUILDING WINDOWS =================

void windowUnit(float x, float y,
    float w, float h, int tone)
{
    // Window border
    rect(x - 2, y - 2, w + 4, h + 4,
        0.025f, 0.045f, 0.10f);

    if (powerOn)
    {
        if (tone % 3 == 0)
        {
            if (nightMode)
            {
                rect(x, y, w, h, 1.0f, 0.30f, 0.70f);
            }
            else
            {
                rect(x, y, w, h, 0.25f, 0.82f, 0.98f);
            }
        }
        else if (tone % 3 == 1)
        {
            if (nightMode)
            {
                rect(x, y, w, h, 0.18f, 0.90f, 1.0f);
            }
            else
            {
                rect(x, y, w, h, 0.30f, 0.78f, 0.95f);
            }
        }
        else
        {
            if (nightMode)
            {
                rect(x, y, w, h, 1.0f, 0.68f, 0.22f);
            }
            else
            {
                rect(x, y, w, h, 0.28f, 0.82f, 0.96f);
            }
        }
    }
    else
    {
        rect(x, y, w, h,
            0.035f, 0.06f, 0.12f);
    }

    // Window divider
    line(x + w * 0.5f, y,
        x + w * 0.5f, y + h,
        0.05f, 0.12f, 0.20f);
}

// ================= MODERN BUILDINGS =================

void building(float x, float base,
    float w, float h,
    int style, int id)
{
    float bodyR, bodyG, bodyB;

    if (nightMode)
    {
        bodyR = 0.045f;
        bodyG = 0.065f;
        bodyB = 0.19f;
    }
    else
    {
        bodyR = 0.13f;
        bodyG = 0.25f;
        bodyB = 0.40f;
    }

    // Building side for 3D appearance
    float side[4][2] =
    {
        { x + w, base },
        { x + w + 18, base + 12 },
        { x + w + 18, base + h - 8 },
        { x + w, base + h }
    };

    polygon(side, 4,
        0.07f, 0.18f, 0.31f);

    // Main building body
    rect(x, base, w, h,
        bodyR, bodyG, bodyB);

    // Different building shapes
    if (style == 0)
    {
        rect(x + w * 0.22f, base + h,
            w * 0.56f, 25,
            bodyR, bodyG, bodyB);

        rect(x + w * 0.35f, base + h + 25,
            w * 0.30f, 18,
            bodyR, bodyG, bodyB);
    }

    if (style == 1)
    {
        float p[5][2] =
        {
            { x, base + h - 15 },
            { x + w * 0.12f, base + h + 12 },
            { x + w * 0.82f, base + h + 12 },
            { x + w, base + h - 15 },
            { x + w, base }
        };

        polygon(p, 5, bodyR, bodyG, bodyB);
    }

    if (style == 2)
    {
        rect(x + w * 0.15f, base + h,
            w * 0.70f, 34,
            bodyR, bodyG, bodyB);

        rect(x + w * 0.28f, base + h + 34,
            w * 0.44f, 22,
            bodyR, bodyG, bodyB);
    }

    // Neon colors
    float nr, ng, nb;

    if (nightMode)
    {
        nr = 0.0f;
        ng = 0.85f;
        nb = 1.0f;
    }
    else
    {
        nr = 0.08f;
        ng = 0.55f;
        nb = 0.72f;
    }

    // Different neon borders
    if (id % 3 == 0)
    {
        rect(x - 4, base + h - 5,
            w + 8, 5, nr, ng, nb);

        rect(x - 3, base + 5,
            3, h - 10, nr, ng, nb);
    }
    else if (id % 3 == 1)
    {
        rect(x + 5, base + h - 4,
            w - 10, 4,
            1.0f, 0.25f, 0.68f);

        rect(x + w - 5, base + 8,
            4, h - 12,
            1.0f, 0.25f, 0.68f);
    }
    else
    {
        rect(x + 5, base + h - 4,
            w - 10, 4,
            0.35f, 1.0f, 0.65f);

        rect(x + 5, base + 8,
            4, h - 12,
            0.35f, 1.0f, 0.65f);
    }

    // Window grid
    int cols = (int)((w - 20) / 23);
    int rows = (int)((h - 24) / 31);

    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < cols; col++)
        {
            if (style == 1 && col == cols / 2 && row % 2 == 0)
            {
                continue;
            }

            float wx = x + 10 + col * 23;
            float wy = base + 10 + row * 31;

            windowUnit(wx, wy, 13, 19, id + row + col);
        }
    }

    // Vertical facade details
    if (style != 2)
    {
        for (int k = 0; k < 3; k++)
        {
            rect(x + 8 + k * (w - 20) / 3,
                base + 8,
                2, h - 18,
                0.22f, 0.40f, 0.52f);
        }
    }

    // Rooftop antenna
    if (id % 2 == 0)
    {
        rect(x + w * 0.5f - 2,
            base + h + 18,
            4, 26,
            0.12f, 0.24f, 0.34f);

        circle(x + w * 0.5f,
            base + h + 46,
            4,
            1.0f, 0.20f, 0.24f);
    }
}

// ================= CITY SKYLINE =================

void skyline()
{
    building(5, 220, 90, 285, 1, 1);
    building(105, 245, 95, 310, 0, 2);
    building(210, 205, 115, 355, 2, 3);

    building(335, 275, 82, 285, 1, 4);
    building(430, 225, 105, 375, 0, 5);
    building(545, 260, 88, 310, 2, 6);

    building(645, 220, 110, 360, 1, 7);
    building(765, 275, 92, 285, 2, 8);
    building(865, 230, 105, 345, 0, 9);

    building(980, 260, 90, 310, 1, 10);
    building(1080, 210, 110, 360, 2, 11);
}

// ================= FLYING CAR 1 =================

void flyingCarA(float x, float y)
{
    // Streamlined teal hover coupe
    float body[8][2] =
    {
        { x, y + 10 },
        { x + 15, y + 24 },
        { x + 38, y + 28 },
        { x + 58, y + 43 },
        { x + 105, y + 43 },
        { x + 128, y + 26 },
        { x + 153, y + 18 },
        { x + 160, y + 10 }
    };

    polygon(body, 8,
        0.02f, 0.34f, 0.48f);

    outline(x, y + 10, 160, 20,
        0.0f, 0.88f, 1.0f, 2);

    // Glass cockpit
    float glass[4][2] =
    {
        { x + 49, y + 30 },
        { x + 64, y + 40 },
        { x + 101, y + 40 },
        { x + 117, y + 25 }
    };

    polygon(glass, 4,
        0.36f, 0.88f, 0.95f);

    // Headlights
    rect(x + 12, y + 7, 35, 5,
        0.0f, 0.92f, 1.0f);

    rect(x + 126, y + 7, 20, 5,
        1.0f, 0.22f, 0.25f);

    // Hover rings
    ring(x + 43, y + 1, 13,
        0.0f, 0.80f, 1.0f, 2);

    ring(x + 117, y + 1, 13,
        0.0f, 0.80f, 1.0f, 2);
}

// ================= FLYING CAR 2 =================

void flyingCarB(float x, float y)
{
    // Angular violet sport craft
    float body[7][2] =
    {
        { x, y + 14 },
        { x + 24, y + 32 },
        { x + 57, y + 38 },
        { x + 82, y + 55 },
        { x + 125, y + 43 },
        { x + 150, y + 20 },
        { x + 164, y + 14 }
    };

    polygon(body, 7,
        0.25f, 0.08f, 0.52f);

    outline(x, y + 14, 164, 18,
        0.95f, 0.28f, 0.88f, 2);

    // Cockpit
    float glass[4][2] =
    {
        { x + 48, y + 31 },
        { x + 72, y + 48 },
        { x + 111, y + 39 },
        { x + 126, y + 25 }
    };

    polygon(glass, 4,
        0.62f, 0.86f, 1.0f);

    // Lights
    rect(x + 7, y + 10, 28, 5,
        1.0f, 0.20f, 0.68f);

    rect(x + 132, y + 10, 23, 5,
        1.0f, 0.20f, 0.68f);

    line(x + 20, y + 2,
        x + 148, y + 2,
        0.65f, 0.25f, 1.0f, 2);
}

// ================= FLYING CAR 3 =================

void flyingCarC(float x, float y)
{
    // Gold-and-white capsule taxi
    circle(x + 28, y + 19, 19,
        0.90f, 0.48f, 0.10f);

    circle(x + 120, y + 19, 19,
        0.90f, 0.48f, 0.10f);

    rect(x + 25, y + 2, 100, 33,
        0.86f, 0.67f, 0.30f);

    // Rounded body
    circle(x + 28, y + 18, 16,
        0.86f, 0.67f, 0.30f);

    circle(x + 122, y + 18, 16,
        0.86f, 0.67f, 0.30f);

    // Roof
    rect(x + 48, y + 27, 55, 20,
        0.96f, 0.88f, 0.65f);

    circle(x + 48, y + 37, 10,
        0.96f, 0.88f, 0.65f);

    circle(x + 103, y + 37, 10,
        0.96f, 0.88f, 0.65f);

    // Glass
    rect(x + 53, y + 30, 45, 13,
        0.18f, 0.68f, 0.82f);

    // Lights
    rect(x + 8, y + 15, 15, 7,
        1.0f, 0.95f, 0.65f);

    rect(x + 132, y + 15, 15, 7,
        1.0f, 0.25f, 0.18f);

    // Hover rings
    ring(x + 43, y + 1, 12,
        1.0f, 0.75f, 0.25f, 2);

    ring(x + 108, y + 1, 12,
        1.0f, 0.75f, 0.25f, 2);
}

// ================= ELEVATED RAILWAY =================

void rail()
{
    // Railway track
    rect(0, 300, 1200, 18,
        0.045f, 0.12f, 0.20f);

    // Neon track line
    rect(0, 315, 1200, 5,
        0.35f, 0.78f, 0.85f);

    rect(0, 295, 1200, 4,
        0.0f, 0.80f, 0.95f);

    // Railway supports
    for (int x = 15; x < 1200; x += 48)
    {
        rect(x, 284, 9, 12,
            0.10f, 0.23f, 0.34f);
    }

    // Track details
    for (int x = 30; x < 1200; x += 110)
    {
        rect(x, 318, 36, 4,
            0.65f, 0.88f, 0.92f);
    }
}

// ================= METRO TRAIN =================

void metro()
{
    // Main train body
    rect(305, 326, 560, 62,
        0.025f, 0.15f, 0.25f);

    // Neon roof
    rect(320, 382, 530, 8,
        0.0f, 0.88f, 0.95f);

    // Front
    float front[5][2] =
    {
        { 305, 326 },
        { 330, 326 },
        { 345, 342 },
        { 345, 380 },
        { 305, 388 }
    };

    polygon(front, 5,
        0.08f, 0.38f, 0.54f);

    // Rear
    float rear[5][2] =
    {
        { 865, 326 },
        { 840, 326 },
        { 825, 342 },
        { 825, 380 },
        { 865, 388 }
    };

    polygon(rear, 5,
        0.08f, 0.38f, 0.54f);

    // Train windows
    for (int i = 0; i < 8; i++)
    {
        rect(355 + i * 61, 341, 50, 34,
            0.10f, 0.72f, 0.86f);

        rect(359 + i * 61, 345, 42, 26,
            0.035f, 0.17f, 0.30f);

        line(380 + i * 61, 345,
            380 + i * 61, 371,
            0.20f, 0.55f, 0.68f);
    }

    // Pink neon line
    rect(340, 332, 490, 4,
        0.95f, 0.25f, 0.65f);

    // Wheels
    for (int i = 0; i < 7; i++)
    {
        circle(365 + i * 65, 324, 8,
            0.025f, 0.035f, 0.08f);
    }

    // Headlights
    circle(318, 350, 5,
        1.0f, 0.88f, 0.45f);

    circle(850, 350, 5,
        1.0f, 0.88f, 0.45f);

    text(510, 360, "METROLINE",
        0.75f, 0.98f, 1.0f,
        GLUT_BITMAP_HELVETICA_18);
}

// ================= DETAILED TREES =================

void detailedTree(float x, float y, int variant)
{
    // Tree trunk
    float trunk[4][2] =
    {
        { x - 9, y },
        { x + 9, y },
        { x + 5, y + 70 },
        { x - 5, y + 70 }
    };

    polygon(trunk, 4,
        0.28f, 0.16f, 0.10f);

    // Branches
    line(x, y + 15,
        x - 20, y + 45,
        0.35f, 0.22f, 0.12f, 5);

    line(x + 2, y + 26,
        x + 23, y + 52,
        0.35f, 0.22f, 0.12f, 5);

    float leafR, leafG, leafB;

    if (nightMode)
    {
        leafR = 0.04f;
        leafG = 0.28f;
        leafB = 0.24f;
    }
    else
    {
        leafR = 0.05f;
        leafG = 0.48f;
        leafB = 0.35f;
    }

    // Tree design 1: Round canopy
    if (variant == 0)
    {
        circle(x, y + 88, 29,
            leafR, leafG, leafB);

        circle(x - 22, y + 77, 24,
            leafR, leafG, leafB);

        circle(x + 23, y + 77, 24,
            leafR, leafG, leafB);

        circle(x, y + 112, 21,
            leafR, leafG + 0.12f, leafB);
    }

    // Tree design 2: Layered canopy
    else if (variant == 1)
    {
        for (int i = 0; i < 5; i++)
        {
            float yy = y + 68 + i * 12;

            circle(x - 14 + (i % 2) * 27,
                yy,
                19 - i * 1.5f,
                leafR,
                leafG + i * 0.035f,
                leafB);
        }
    }

    // Tree design 3: Triangle-shaped canopy
    else
    {
        float p1[3][2] =
        {
            { x - 35, y + 65 },
            { x + 35, y + 65 },
            { x, y + 130 }
        };

        polygon(p1, 3,
            leafR, leafG, leafB);

        float p2[3][2] =
        {
            { x - 29, y + 88 },
            { x + 29, y + 88 },
            { x, y + 145 }
        };

        polygon(p2, 3,
            leafR, leafG + 0.10f, leafB);
    }

    // Small leaf details
    for (int i = 0; i < 7; i++)
    {
        circle(x - 22 + (i * 13) % 45,
            y + 75 + (i * 17) % 45,
            2.2f,
            nightMode ? 0.18f : 0.22f,
            nightMode ? 0.72f : 0.80f,
            nightMode ? 0.38f : 0.55f);
    }

    // Tree base
    rect(x - 18, y - 5, 36, 5,
        0.15f, 0.30f, 0.36f);
}

// ================= STREET LAMPS =================

void streetLamp(float x, float y)
{
    rect(x, y, 5, 118,
        0.08f, 0.16f, 0.24f);

    rect(x - 14, y + 112, 34, 5,
        0.08f, 0.16f, 0.24f);

    if (powerOn && lampsOn)
    {
        rect(x - 13, y + 101, 30, 12,
            1.0f, 0.82f, 0.38f);

        circle(x + 1, y + 106, 13,
            1.0f, 0.80f, 0.35f);
    }
    else
    {
        rect(x - 13, y + 101, 30, 12,
            0.12f, 0.18f, 0.25f);
    }
}

// ================= DIGITAL BILLBOARD =================

void billboard()
{
    // Billboard body
    rect(860, 465, 215, 78,
        0.025f, 0.07f, 0.14f);

    // Neon border
    outline(860, 465, 215, 78,
        0.0f, 0.90f, 1.0f, 3);

    // Screen
    rect(870, 475, 195, 58,
        0.06f, 0.18f, 0.30f);

    if (powerOn)
    {
        if (billboardPage == 0)
        {
            text(889, 510, "NOVA DISTRICT",
                0.25f, 0.95f, 1.0f,
                GLUT_BITMAP_HELVETICA_18);

            text(902, 488, "FUTURE IS NOW",
                1.0f, 0.75f, 0.35f);
        }
        else
        {
            text(889, 510, "GREEN ENERGY",
                0.35f, 1.0f, 0.65f,
                GLUT_BITMAP_HELVETICA_18);

            text(902, 488, "CLEAN CITY 24/7",
                0.75f, 0.92f, 1.0f);
        }
    }
    else
    {
        text(927, 498, "OFFLINE",
            0.4f, 0.5f, 0.6f);
    }
}

// ================= ROOFTOP LOGO =================

void rooftopLogo()
{
    // Logo panel
    rect(470, 615, 145, 42,
        0.025f, 0.08f, 0.16f);

    outline(470, 615, 145, 42,
        0.0f, 0.88f, 1.0f, 3);

    // Logo symbol
    circle(490, 636, 12,
        0.0f, 0.82f, 0.95f);

    circle(490, 636, 6,
        0.025f, 0.08f, 0.16f);

    // Logo text
    text(510, 631, "NOVA / 01",
        1.0f, 0.82f, 0.38f,
        GLUT_BITMAP_HELVETICA_18);
}

// ================= SMART POWER GRID =================

void powerGrid()
{
    // Main panel
    rect(24, 155, 150, 150,
        0.025f, 0.07f, 0.15f);

    outline(24, 155, 150, 150,
        0.0f, 0.82f, 0.95f, 3);

    // Panel header
    rect(34, 260, 130, 32,
        0.05f, 0.18f, 0.29f);

    text(45, 272, "SMART GRID",
        0.72f, 0.95f, 1.0f,
        GLUT_BITMAP_HELVETICA_18);

    text(42, 241, "CITY POWER",
        0.45f, 0.72f, 0.82f);

    // Live status indicator
    if (powerOn)
    {
        circle(48, 219, 8,
            0.1f, 0.95f, 0.55f);

        text(63, 215, "SYSTEM LIVE",
            0.30f, 1.0f, 0.70f);
    }
    else
    {
        circle(48, 219, 8,
            1.0f, 0.12f, 0.12f);

        text(63, 215, "SYSTEM OFF",
            1.0f, 0.28f, 0.28f);
    }

    // Grid schematic
    line(43, 190, 150, 190,
        0.0f, 0.75f, 0.92f, 2);

    line(58, 178, 58, 202,
        0.0f, 0.75f, 0.92f, 2);

    line(94, 178, 94, 202,
        0.0f, 0.75f, 0.92f, 2);

    line(130, 178, 130, 202,
        0.0f, 0.75f, 0.92f, 2);

    circle(58, 190, 4,
        1.0f, 0.70f, 0.25f);

    circle(94, 190, 4,
        powerOn ? 0.1f : 0.4f,
        powerOn ? 1.0f : 0.4f,
        powerOn ? 0.5f : 0.4f);

    circle(130, 190, 4,
        0.2f, 0.85f, 1.0f);

    // Power load meter
    for (int i = 0; i < 5; i++)
    {
        if (powerOn && i < 4)
        {
            rect(38 + i * 23, 164, 16, 4,
                0.1f, 0.9f, 0.7f);
        }
        else
        {
            rect(38 + i * 23, 164, 16, 4,
                0.12f, 0.18f, 0.25f);
        }
    }
}
// ================= ANIMATION =================

void animation()
{
    // Flying car 1
    car1X += carSpeed1;

    if (car1X > 1250)
    {
        car1X = -170;
    }

    // Flying car 2
    car2X += carSpeed2;

    if (car2X > 1250)
    {
        car2X = -180;
    }

    // Flying car 3
    car3X -= carSpeed3;

    if (car3X < -180)
    {
        car3X = 1250;
    }

    // Metro train
    metroX += metroSpeed;

    if (metroX > 1250)
    {
        metroX = -580;
    }

    // Clouds
    cloud1X += cloudSpeed;
    cloud2X += cloudSpeed;
    cloud3X += cloudSpeed;
    cloud4X += cloudSpeed;
    cloud5X += cloudSpeed;

    if (cloud1X > 1250) cloud1X = -100;
    if (cloud2X > 1250) cloud2X = -100;
    if (cloud3X > 1250) cloud3X = -100;
    if (cloud4X > 1250) cloud4X = -100;
    if (cloud5X > 1250) cloud5X = -100;

    // Hover animation
    hover1 = 5.0f * sinf(glutGet(GLUT_ELAPSED_TIME) * 0.003f);
    hover2 = 6.0f * sinf(glutGet(GLUT_ELAPSED_TIME) * 0.0025f);
    hover3 = 4.0f * sinf(glutGet(GLUT_ELAPSED_TIME) * 0.004f);

    // Refresh screen
    glutPostRedisplay();
}

// ================= MAIN SCENE =================

void drawScene()
{
    // Background
    drawSky();

    // Five clouds
    cloud(cloud1X, 600);
    cloud(cloud2X, 555);
    cloud(cloud3X, 625);
    cloud(cloud4X, 570);
    cloud(cloud5X, 650);

    // Buildings
    skyline();

    // Elevated railway and metro
    rail();

    // Move metro train
    glPushMatrix();

    glTranslatef(metroX - 305, 0, 0);

    metro();

    glPopMatrix();

    // Three different flying cars
// Flying car 1
    glPushMatrix();

    glTranslatef(car1X - 80, hover1, 0);

    flyingCarA(80, 495);

    glPopMatrix();


    // Flying car 2
    glPushMatrix();

    glTranslatef(car2X - 610, hover2, 0);

    flyingCarB(610, 535);

    glPopMatrix();


    // Flying car 3
    glPushMatrix();

    glTranslatef(car3X - 920, hover3, 0);

    flyingCarC(920, 435);

    glPopMatrix();

    // Four detailed trees
    detailedTree(195, 130, 0);
    detailedTree(300, 130, 1);
    detailedTree(900, 130, 2);
    detailedTree(1110, 130, 0);

    // Three street lamps
    streetLamp(245, 130);
    streetLamp(955, 130);
    streetLamp(1170, 130);

    // Billboard, logo and power grid
    billboard();
    rooftopLogo();
    powerGrid();

    // Scene title
    if (nightMode)
    {
        text(24, 680,
            "FUTURISTIC SMART CITY | NIGHT",
            0.65f, 0.92f, 1.0f,
            GLUT_BITMAP_HELVETICA_18);
    }
    else
    {
        text(24, 680,
            "FUTURISTIC SMART CITY | DAY",
            0.04f, 0.20f, 1.0f,
            GLUT_BITMAP_HELVETICA_18);
    }

    // Controls
    text(24, 22,
        "D: DAY   N: NIGHT   P: POWER   L: LAMPS   B: BILLBOARD   ESC: EXIT",
        0.65f, 0.82f, 0.92f);
}

// ================= DISPLAY =================

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glLoadIdentity();

    drawScene();

    glFlush();
}

// ================= KEYBOARD CONTROLS =================

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'd':
    case 'D':
        nightMode = false;
        break;

    case 'n':
    case 'N':
        nightMode = true;
        break;

    case 'p':
    case 'P':
        powerOn = !powerOn;
        break;

    case 'l':
    case 'L':
        lampsOn = !lampsOn;
        break;

    case 'b':
    case 'B':
        billboardPage = (billboardPage + 1) % 2;
        break;

    case 27:
        std::exit(0);
    }

    glutPostRedisplay();
}

// ================= MOUSE CONTROLS =================

void mouse(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN)
    {
        return;
    }

    float wx = x * 1200.0f / glutGet(GLUT_WINDOW_WIDTH);

    float wy =
        (glutGet(GLUT_WINDOW_HEIGHT) - y) *
        700.0f / glutGet(GLUT_WINDOW_HEIGHT);

    // Click power grid
    if (wx >= 24 && wx <= 174 &&
        wy >= 155 && wy <= 305)
    {
        powerOn = !powerOn;
    }

    // Click billboard
    else if (wx >= 860 && wx <= 1075 &&
        wy >= 465 && wy <= 543)
    {
        billboardPage = (billboardPage + 1) % 2;
    }

    // Click street lamp control area
    else if (wx >= 230 && wx <= 270 &&
        wy >= 230 && wy <= 270)
    {
        lampsOn = !lampsOn;
    }

    glutPostRedisplay();
}

// ================= INITIALIZATION =================

void init()
{
    glClearColor(0.35f, 0.68f, 0.91f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0, 1200, 0, 700);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);
}

// ================= MAIN FUNCTION =================

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    glutInitWindowSize(1200, 700);
    glutInitWindowPosition(80, 40);

    glutCreateWindow("Futuristic Smart City - Modern Design");

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutIdleFunc(animation);

    glutMainLoop();

    return 0;
}