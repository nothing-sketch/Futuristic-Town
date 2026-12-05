// =====================================================================
//  OpenGL (GLUT) 2D project - Shop street + metro rail bridge with train
//  Static drawing (no animation), basic colours only.
//
//  Every coordinate is taken from the GeoGebra file "Project (2).ggb".
//  The comment after each array = GeoGebra polygon name + point labels.
//
//  Scene :  behind  -> 3 BUILDINGS + BILLBOARD on the roof
//           middle  -> SHOP with glass doors (racks inside), sign board
//           right   -> POWER BOX beside the shop
//           sides   -> 2 LAMP POSTS, 2 TREES, 2 bridge PILLARS (walls)
//           top     -> METRO BRIDGE with a 4-car METRO TRAIN
//
//  Build (Linux)   : g++ metro_shop_scene.cpp -o scene -lGL -lGLU -lglut
//  Build (Windows) : Code::Blocks / Dev-C++ with freeglut (or GLUT)
//  Build (macOS)   : g++ metro_shop_scene.cpp -o scene -framework OpenGL -framework GLUT
// =====================================================================
#ifdef _WIN32
#include <windows.h>
#endif
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <cmath>
#include <vector>

struct P { float x, y; };

// visible part of the GeoGebra drawing
static const float WORLD_L = -6.2f, WORLD_R = 30.5f;
static const float WORLD_B =  0.0f, WORLD_T = 34.5f;

// =====================================================================
//  1. POINTS (from GeoGebra)
// =====================================================================

// ---------- 3 buildings behind (drawn in GeoGebra order) ----------
static const P building1[6] = {{-5.003f,1.4f},{-5.0f,26.0f},{-2.0f,27.0f},{2.0f,27.0f},{1.996f,17.394f},{2.001f,1.417f}};   // poly19 : K4 K18 L18 M18 V11 P9
static const P building2Tower[4] = {{6.499f,1.413f},{6.5f,23.0f},{8.5f,23.5f},{8.51f,1.428f}};   // q72 : O18 P18 Q18 R18
static const P building2Body[8] = {{7.5f,23.25f},{7.5f,26.0f},{9.5f,26.5f},{9.5f,28.5f},{12.5f,28.5f},{12.495f,1.408f},{8.51f,1.428f},{8.5f,23.5f}};   // poly20 : A19 B19 C19 D19 E19 H3 R18 Q18
static const P building2Front[4] = {{10.0f,25.0f},{14.0f,24.0f},{13.973f,1.464f},{10.008f,1.41f}};   // q73 : F19 G19 H19 C3
static const P building3Left[4] = {{15.991f,1.448f},{16.0f,22.0f},{20.0f,22.0f},{20.0f,1.402f}};   // q74 : I19 J19 K19 L19
static const P building3Centre[8] = {{18.0f,22.0f},{18.0f,28.0f},{26.0f,28.0f},{26.0f,22.0f},{24.0f,22.0f},{23.981f,1.399f},{20.0f,1.402f},{20.0f,22.0f}};   // poly21 : P19 Q19 R19 S19 N19 M19 L19 K19
static const P building3Right[4] = {{23.981f,1.399f},{24.0f,22.0f},{28.0f,22.0f},{27.964f,1.406f}};   // q75 : M19 N19 O19 V3
// thin vertical line on building 1 (GeoGebra segment)
static const P building1Line[2] = {{-2.0f,27.0f},{-1.983f,1.115f}};   // t22 : L18 N18

// ---------- billboard on the roof of the right building ----------
static const P postL[8] = {{18.8f,28.0f},{18.8f,30.2f},{18.4f,30.4f},{18.4f,30.6f},{19.6f,30.6f},{19.6f,30.4f},{19.2f,30.2f},{19.2f,28.0f}};   // poly22 : Z19 A20 B20 C20 D20 E20 F20 G20
static const P postR[8] = {{25.2f,28.0f},{25.2f,30.2f},{25.6f,30.4f},{25.6f,30.6f},{24.4f,30.6f},{24.4f,30.4f},{24.8f,30.2f},{24.8f,28.0f}};   // poly23 : H20 I20 J20 K20 L20 M20 N20 O20
static const P boardFrame[8] = {{18.4f,30.6f},{16.992f,30.596f},{17.0f,34.0f},{27.0f,34.0f},{27.003f,30.586f},{25.6f,30.6f},{24.4f,30.6f},{19.6f,30.6f}};   // poly24 : C20 P20 Q20 R20 S20 K20 L20 D20
static const P boardPanel[4] = {{26.6f,33.6f},{26.6f,31.0f},{17.4f,31.0f},{17.4f,33.6f}};   // q77 : T20 U20 V20 W20

// ---------- road, pavement, tree beds ----------
static const P roadMid[4] = {{0.0f,0.0f},{0.0f,1.0f},{25.0f,1.0f},{25.0f,0.0f}};   // q1 : A B C D
static const P roadLeft[4] = {{0.0f,1.0f},{-5.0f,1.0f},{-5.0f,0.0f},{0.0f,0.0f}};   // q25 : B I4 J4 A
static const P roadRight[4] = {{25.0f,1.0f},{25.0f,0.0f},{30.0f,0.0f},{30.0f,1.0f}};   // q27 : C D L4 M4
static const P walkMid[4] = {{0.0f,1.0f},{0.0f,1.418f},{24.994f,1.398f},{25.0f,1.0f}};   // q2 : B E F C
static const P walkLeft[4] = {{0.0f,1.418f},{-5.003f,1.4f},{-5.0f,1.0f},{0.0f,1.0f}};   // q26 : E K4 I4 B
static const P walkRight[4] = {{24.994f,1.398f},{25.0f,1.0f},{30.0f,1.0f},{29.979f,1.411f}};   // q28 : F C M4 N4
static const P bedLeft[4] = {{-2.988f,1.407f},{-3.0f,2.0f},{0.0f,2.0f},{0.0f,1.418f}};   // q19 : I3 J3 K3 E
static const P bedRight[4] = {{24.994f,1.398f},{25.0f,2.0f},{28.0f,2.0f},{27.964f,1.406f}};   // q22 : F L3 U3 V3

// ---------- shop ----------
static const P shopWall[7] = {{8.0f,7.0f},{7.98f,1.824f},{7.98f,1.412f},{17.0f,1.405f},{16.99f,1.794f},{17.0f,4.0f},{17.0f,7.0f}};   // poly1 : E1 M N V U W F1
static const P shopSign[6] = {{8.0f,7.0f},{7.0f,7.0f},{7.0f,9.0f},{18.0f,9.0f},{18.0f,7.0f},{17.0f,7.0f}};   // poly2 : E1 G1 H1 I1 J1 F1
static const P signBoard[4] = {{7.2f,8.8f},{7.2f,7.2f},{17.8f,7.2f},{17.8f,8.8f}};   // q14 : J2 K2 A3 B3
static const P windowL[4] = {{10.008f,1.41f},{10.0f,7.0f},{8.0f,7.0f},{7.98f,1.412f}};   // q15 : C3 D3 E1 N
static const P windowR[4] = {{17.0f,7.0f},{15.0f,7.0f},{14.999f,1.406f},{17.0f,1.405f}};   // q16 : F1 E3 F3 V
static const P frameL[4] = {{12.5f,7.0f},{12.495f,1.408f},{10.008f,1.41f},{10.0f,7.0f}};   // q17 : G3 H3 C3 D3
static const P frameR[4] = {{12.5f,7.0f},{15.0f,7.0f},{14.999f,1.406f},{12.495f,1.408f}};   // q18 : G3 E3 F3 H3
static const P doorL[4] = {{10.2f,6.8f},{12.2f,6.8f},{12.2f,1.6f},{10.2f,1.6f}};   // q20 : M3 N3 O3 P3
static const P doorR[4] = {{14.8f,6.8f},{14.8f,1.6f},{12.8f,1.6f},{12.8f,6.8f}};   // q21 : Q3 R3 S3 T3
static const P handleL[4] = {{12.317f,4.565f},{12.317f,4.038f},{12.443f,4.041f},{12.44f,4.559f}};   // q23 : A4 B4 C4 D4
static const P handleR[4] = {{12.563f,4.041f},{12.68f,4.037f},{12.674f,4.555f},{12.557f,4.555f}};   // q24 : E4 F4 G4 H4

// ---------- racks inside the glass doors (rack + 4 shelf boards) ----------
static const P rackL[4] = {{11.502f,1.6f},{11.5f,5.5f},{10.2f,5.501f},{10.2f,1.6f}};   // q29 : F8 G8 H8 P3
static const P rackL4[4] = {{10.2f,4.718f},{11.5f,4.718f},{11.501f,4.5f},{10.2f,4.507f}};   // q31 : L8 M8 N8 O8
static const P rackL3[4] = {{10.2f,3.504f},{11.501f,3.5f},{11.501f,3.715f},{10.2f,3.705f}};   // q32 : P8 Q8 R8 S8
static const P rackL2[4] = {{10.2f,2.512f},{11.5f,2.5f},{11.501f,2.702f},{10.2f,2.707f}};   // q33 : T8 U8 V8 W8
static const P rackL1[4] = {{10.2f,1.6f},{11.502f,1.6f},{11.502f,1.795f},{10.2f,1.795f}};   // q34 : P3 F8 Z8 A9
static const P rackR[4] = {{13.5f,5.5f},{14.8f,5.495f},{14.8f,1.6f},{13.502f,1.6f}};   // q30 : I8 J8 R3 K8
static const P rackR4[4] = {{14.8f,4.506f},{13.501f,4.5f},{13.5f,4.712f},{14.8f,4.712f}};   // q35 : B9 C9 D9 E9
static const P rackR3[4] = {{14.8f,3.515f},{13.5f,3.5f},{13.501f,3.705f},{14.8f,3.711f}};   // q36 : F9 G9 H9 I9
static const P rackR2[4] = {{14.8f,2.504f},{13.5f,2.5f},{13.501f,2.71f},{14.8f,2.699f}};   // q37 : J9 K9 L9 M9
static const P rackR1[4] = {{14.8f,1.6f},{13.502f,1.6f},{13.502f,1.802f},{14.8f,1.802f}};   // q38 : R3 K8 N9 O9

// ---------- power box ----------
static const P powerPlinth[4] = {{18.99f,1.403f},{18.99f,1.805f},{16.99f,1.794f},{17.0f,1.405f}};   // q6 : S T U V
static const P powerBody[4] = {{16.99f,1.794f},{17.0f,4.0f},{19.0f,4.0f},{18.99f,1.805f}};   // q7 : U W Z T
static const P powerDoor[4] = {{17.22f,4.0f},{17.21f,2.632f},{18.802f,2.622f},{18.822f,4.0f}};   // q8 : A1 B1 C1 D1

// ---------- lamp posts ----------
struct Lamp {
    P base[4], foot[4], collar[4], pole[4];   // metal parts
    P light[6], plate[6];                      // the MAIN LIGHT (polygons under the half circle)
    P arcA, arcM, arcB;                        // half circle (dome) = 3 points of the arc
};

static const Lamp lampLeft = {
    {{4.4f,1.415f},{4.4f,1.6f},{5.6f,1.6f},{5.6f,1.414f}},   // q9 : K1 L1 M1 N1
    {{4.6f,1.6f},{4.717f,1.997f},{5.28f,2.003f},{5.4f,1.6f}},   // q10 : O1 P1 Q1 R1
    {{4.717f,1.997f},{4.716f,2.199f},{5.291f,2.199f},{5.28f,2.003f}},   // q11 : P1 S1 T1 Q1
    {{4.8f,2.199f},{4.8f,6.4f},{5.2f,6.4f},{5.2f,2.2f}},   // q12 : U1 V1 W1 Z1
    {{4.8f,6.4f},{4.6f,6.4f},{4.2f,7.2f},{5.8f,7.2f},{5.4f,6.4f},{5.2f,6.4f}},   // poly3 : V1 A2 B2 C2 D2 W1
    {{4.2f,7.2f},{4.0f,7.2f},{4.0f,7.4f},{6.0f,7.4f},{6.0f,7.2f},{5.8f,7.2f}},   // poly4 : B2 E2 F2 G2 H2 C2
    {4.0f,7.4f}, {5.001f,8.108f}, {6.0f,7.4f}    // arc c_3 : F2 I2 G2
};

static const Lamp lampRight = {
    {{19.4f,1.403f},{19.4f,1.6f},{20.6f,1.6f},{20.6f,1.402f}},   // q3 : G H I J
    {{19.6f,1.6f},{19.721f,2.001f},{20.275f,2.001f},{20.4f,1.6f}},   // q4 : K L O P
    {{19.721f,2.001f},{19.718f,2.199f},{20.286f,2.196f},{20.275f,2.001f}},   // q5 : L Q R O
    {{19.8f,2.198f},{19.8f,6.4f},{20.2f,6.4f},{20.2f,2.196f}},   // q13 : L2 M2 N2 O2
    {{19.8f,6.4f},{19.6f,6.4f},{19.2f,7.2f},{20.8f,7.2f},{20.4f,6.4f},{20.2f,6.4f}},   // poly5 : M2 P2 Q2 R2 S2 N2
    {{19.2f,7.2f},{19.0f,7.2f},{19.0f,7.4f},{21.0f,7.4f},{21.0f,7.2f},{20.8f,7.2f}},   // poly6 : Q2 T2 U2 V2 W2 R2
    {19.0f,7.4f}, {19.999f,8.106f}, {21.0f,7.4f}    // arc c_4 : U2 Z2 V2
};

// ---------- trees ----------
// outline of trunk + branches (poly7 / poly8)
static const P crownL[29] = {{-2.5f,2.0f},{-2.324f,5.515f},{-3.0f,6.0f},{-3.236f,5.89f},{-3.793f,6.495f},{-3.553f,6.6f},{-3.284f,6.255f},{-3.129f,6.362f},{-3.727f,7.098f},{-3.516f,7.203f},{-2.315f,6.002f},{-2.309f,7.098f},{-2.608f,7.502f},{-2.381f,7.514f},{-2.11f,7.115f},{-2.0f,7.5f},{-1.811f,7.508f},{-1.894f,7.104f},{-1.9f,6.002f},{-0.903f,7.198f},{-0.798f,7.004f},{-1.202f,6.511f},{-1.102f,6.406f},{-0.704f,6.611f},{-0.792f,6.412f},{-1.158f,6.229f},{-1.296f,6.356f},{-1.628f,5.498f},{-1.0f,2.0f}};   // poly7 : W3 Z3 O4 P4 Q4 R4 S4 T4 U4 V4 W4 Z4 A5 B5 C5 D5 E5 F5 G5 H5 I5 J5 K5 L5 M5 N5 O5 P5 Q5
static const P crownR[27] = {{25.5f,2.0f},{25.974f,5.099f},{25.18f,5.327f},{24.687f,5.92f},{24.915f,6.085f},{25.308f,5.61f},{25.609f,5.528f},{25.171f,6.633f},{25.39f,6.605f},{25.992f,5.802f},{26.248f,6.678f},{25.883f,7.116f},{26.102f,7.317f},{26.467f,6.879f},{27.024f,7.336f},{27.088f,7.071f},{26.741f,6.77f},{26.294f,5.72f},{27.198f,6.094f},{27.526f,6.596f},{27.691f,6.505f},{27.535f,6.167f},{28.174f,6.532f},{28.165f,6.258f},{27.681f,5.984f},{26.823f,5.29f},{27.5f,2.0f}};   // poly8 : I6 J6 K6 L6 M6 N6 O6 P6 Q6 R6 S6 T6 U6 V6 W6 Z6 A7 B7 C7 D7 E7 F7 G7 H7 I7 J7 K7

struct Tree {
    const P* crown; int nCrown;     // trunk + branches
    int nLeaf;                      // number of leaf circles
    P ctr[10];                      // circle centre
    P rim[10];                      // a point ON the circle  (radius = distance centre -> rim)
};

static const Tree treeLeft = {
    crownL, 29, 8,
    // centres : R5 T5 V5 Z5 B6 D6 F6 H6
    {{-4.842f,8.139f},{-3.62f,9.454f},{-1.897f,9.454f},{-0.269f,8.765f},{0.0f,7.0f},{-4.106f,6.4f},{-3.0f,8.0f},{-1.365f,7.794f}},
    // point on circle : S5 U5 W5 A6 C6 E6 G6 O5
    {{-4.152f,7.199f},{-3.385f,8.201f},{-1.944f,8.295f},{-0.55f,7.669f},{0.0f,8.264f},{-3.667f,7.559f},{-2.68f,6.776f},{-1.296f,6.356f}}
};

static const Tree treeRight = {
    crownR, 27, 10,
    // centres : L7 N7 P7 R7 T7 V7 Z7 Z6 B8 D8
    {{24.238f,6.466f},{24.489f,8.086f},{26.034f,8.4f},{27.302f,8.739f},{28.0f,8.0f},{28.696f,6.855f},{25.581f,7.257f},{27.088f,7.071f},{25.066f,9.442f},{26.523f,9.719f}},
    // point on circle : M7 O7 Q7 S7 U7 W7 A8 F7 C8 E8
    {{24.652f,5.498f},{24.928f,7.144f},{25.946f,7.496f},{27.34f,7.998f},{27.817f,7.094f},{28.546f,5.875f},{25.908f,6.403f},{27.535f,6.167f},{25.431f,8.714f},{26.436f,8.927f}}
};

// ---------- metro bridge ----------
static const P pillarL[4] = {{2.001f,1.417f},{2.0f,12.0f},{3.5f,12.0f},{3.5f,1.416f}};   // q39 : P9 Q9 R9 S9
static const P pillarR[4] = {{23.015f,1.4f},{23.0f,12.0f},{21.5f,12.0f},{21.516f,1.401f}};   // q40 : T9 U9 V9 W9
static const P capL[8] = {{2.0f,12.0f},{1.0f,12.0f},{0.5f,12.5f},{0.5f,13.5f},{5.0f,13.5f},{5.0f,12.5f},{4.5f,12.0f},{3.5f,12.0f}};   // poly9 : Q9 Z9 A10 B10 C10 D10 E10 R9
static const P capR[8] = {{21.5f,12.0f},{20.5f,12.0f},{20.0f,12.5f},{20.0f,13.5f},{24.5f,13.5f},{24.5f,12.5f},{24.0f,12.0f},{23.0f,12.0f}};   // poly10 : V9 F10 G10 H10 I10 J10 K10 U9
static const P girder[8] = {{29.5f,13.5f},{29.5f,14.0f},{-5.0f,14.0f},{-5.0f,13.5f},{0.5f,13.5f},{5.0f,13.5f},{20.0f,13.5f},{24.5f,13.5f}};   // poly11 : L10 M10 N10 O10 B10 C10 H10 I10
static const P deck[4] = {{-5.0f,14.0f},{-5.0f,15.0f},{29.5f,15.0f},{29.5f,14.0f}};   // q41 : N10 P10 Q10 M10

// ---------- metro train ----------
// 4 cars + 3 joints
static const P car1[8] = {{6.0f,15.0f},{6.412f,15.403f},{6.401f,16.992f},{5.808f,17.394f},{1.996f,17.394f},{0.609f,16.399f},{0.609f,15.393f},{1.0f,15.0f}};   // poly17 : R11 S11 T11 U11 V11 W11 Z11 A12
static const P car2[8] = {{7.0f,15.0f},{6.594f,15.394f},{6.594f,16.987f},{7.007f,17.411f},{12.002f,17.399f},{12.369f,17.01f},{12.38f,15.383f},{12.0f,15.0f}};   // poly12 : R10 S10 T10 U10 V10 W10 Z10 A11
static const P car3[8] = {{13.0f,15.0f},{12.61f,15.394f},{12.598f,16.998f},{12.999f,17.411f},{18.006f,17.388f},{18.396f,17.01f},{18.396f,15.406f},{18.0f,15.0f}};   // poly13 : B11 C11 D11 E11 F11 G11 H11 I11
static const P car4[8] = {{19.0f,15.0f},{18.598f,15.408f},{18.609f,16.996f},{19.006f,17.393f},{22.997f,17.404f},{24.377f,16.411f},{24.377f,15.419f},{24.0f,15.0f}};   // poly15 : J11 K11 L11 M11 N11 O11 P11 Q11
static const P joint12[8] = {{5.808f,17.394f},{7.007f,17.411f},{6.594f,16.987f},{6.594f,15.394f},{7.0f,15.0f},{6.0f,15.0f},{6.412f,15.403f},{6.401f,16.992f}};   // poly18 : U11 U10 T10 S10 R10 R11 S11 T11
static const P joint23[8] = {{12.002f,17.399f},{12.369f,17.01f},{12.38f,15.383f},{12.0f,15.0f},{13.0f,15.0f},{12.61f,15.394f},{12.598f,16.998f},{12.999f,17.411f}};   // poly14 : V10 W10 Z10 A11 B11 C11 D11 E11
static const P joint34[8] = {{18.006f,17.388f},{18.396f,17.01f},{18.396f,15.406f},{18.0f,15.0f},{19.0f,15.0f},{18.598f,15.408f},{18.609f,16.996f},{19.006f,17.393f}};   // poly16 : F11 G11 H11 I11 J11 K11 L11 M11
// front / back glass
static const P noseL[3] = {{1.0f,16.0f},{2.0f,17.0f},{2.0f,16.0f}};   // t1 : B12 C12 D12
static const P noseR[3] = {{24.0f,16.0f},{23.0f,17.0f},{23.0f,16.0f}};   // t2 : W13 Z13 A14
static const P noseGlassL[3] = {{1.15f,16.05f},{1.95f,16.85f},{1.95f,16.05f}};   // t4 : V17 W17 Z17
static const P noseGlassR[3] = {{23.1f,16.05f},{23.8f,16.05f},{23.1f,16.8f}};   // t3 : R15 S15 T15
// passenger doors and door glass
static const P trainDoor1[4] = {{2.393f,17.001f},{2.405f,15.0f},{3.389f,15.0f},{3.377f,17.014f}};   // q42 : E12 F12 G12 H12
static const P trainDoor2[4] = {{9.0f,15.0f},{9.0f,17.0f},{10.0f,17.0f},{10.0f,15.0f}};   // q44 : O12 P12 Q12 R12
static const P trainDoor3[4] = {{15.0f,15.0f},{15.0f,17.0f},{16.0f,17.0f},{16.0f,15.0f}};   // q47 : G13 H13 I13 J13
static const P trainDoor4[4] = {{22.6f,17.0f},{22.6f,15.0f},{21.6f,15.0f},{21.594f,17.003f}};   // q51 : H14 I14 J14 K14
static const P pane1a[4] = {{2.5f,16.9f},{2.8f,16.9f},{2.8f,16.1f},{2.5f,16.1f}};   // q70 : C18 D18 E18 F18
static const P pane1b[4] = {{3.0f,16.9f},{3.3f,16.9f},{3.3f,16.1f},{3.0f,16.1f}};   // q71 : G18 H18 I18 J18
static const P pane2a[4] = {{9.1f,16.9f},{9.1f,16.1f},{9.4f,16.1f},{9.4f,16.9f}};   // q52 : R14 S14 T14 U14
static const P pane2b[4] = {{9.6f,16.9f},{9.9f,16.9f},{9.9f,16.1f},{9.6f,16.1f}};   // q53 : V14 W14 Z14 A15
static const P pane3a[4] = {{15.1f,16.9f},{15.4f,16.9f},{15.4f,16.1f},{15.1f,16.1f}};   // q54 : B15 C15 D15 E15
static const P pane3b[4] = {{15.6f,16.9f},{15.9f,16.9f},{15.9f,16.1f},{15.6f,16.1f}};   // q55 : F15 G15 H15 I15
static const P pane4a[4] = {{21.7f,16.9f},{22.0f,16.9f},{22.0f,16.1f},{21.7f,16.1f}};   // q56 : J15 K15 L15 M15
static const P pane4b[4] = {{22.2f,16.9f},{22.5f,16.9f},{22.5f,16.1f},{22.2f,16.1f}};   // q57 : N15 O15 P15 Q15
// windows and window glass
static const P win1[4] = {{4.004f,16.817f},{5.788f,16.817f},{5.8f,16.214f},{4.004f,16.202f}};   // q43 : I12 J12 K12 L12
static const P win2a[4] = {{7.0f,16.8f},{8.6f,16.8f},{8.6f,16.2f},{7.0f,16.2f}};   // q45 : S12 T12 U12 V12
static const P win2b[4] = {{10.4f,16.8f},{12.0f,16.8f},{12.0f,16.2f},{10.4f,16.2f}};   // q46 : A13 B13 C13 D13
static const P win3a[4] = {{13.0f,16.8f},{14.6f,16.8f},{14.6f,16.2f},{13.0f,16.2f}};   // q48 : K13 L13 M13 N13
static const P win3b[4] = {{16.4f,16.8f},{18.0f,16.8f},{18.0f,16.2f},{16.4f,16.2f}};   // q49 : O13 P13 Q13 R13
static const P win4[4] = {{19.0f,16.8f},{20.6f,16.8f},{20.6f,16.2f},{19.0f,16.2f}};   // q50 : B14 C14 D14 E14
static const P wp1a[4] = {{4.097f,16.737f},{4.897f,16.731f},{4.9f,16.3f},{4.1f,16.3f}};   // q69 : R17 S17 T17 U17
static const P wp1b[4] = {{5.102f,16.733f},{5.701f,16.733f},{5.7f,16.3f},{5.1f,16.3f}};   // q68 : N17 O17 P17 Q17
static const P wp2a[4] = {{7.7f,16.7f},{7.7f,16.3f},{7.1f,16.3f},{7.1f,16.7f}};   // q67 : J17 K17 L17 M17
static const P wp2b[4] = {{8.5f,16.7f},{8.5f,16.3f},{7.9f,16.3f},{7.9f,16.7f}};   // q66 : F17 G17 H17 I17
static const P wp2c[4] = {{10.5f,16.7f},{11.1f,16.7f},{11.1f,16.3f},{10.5f,16.3f}};   // q65 : B17 C17 D17 E17
static const P wp2d[4] = {{11.3f,16.7f},{11.9f,16.7f},{11.9f,16.3f},{11.3f,16.3f}};   // q64 : V16 W16 Z16 A17
static const P wp3a[4] = {{13.1f,16.7f},{13.7f,16.7f},{13.7f,16.3f},{13.1f,16.3f}};   // q62 : N16 O16 P16 Q16
static const P wp3b[4] = {{13.9f,16.7f},{14.5f,16.7f},{14.5f,16.3f},{13.9f,16.3f}};   // q63 : R16 S16 T16 U16
static const P wp3c[4] = {{16.5f,16.7f},{17.1f,16.7f},{17.1f,16.3f},{16.5f,16.3f}};   // q60 : E16 F16 G16 H16
static const P wp3d[4] = {{17.9f,16.3f},{17.3f,16.3f},{17.3f,16.7f},{17.9f,16.7f}};   // q61 : J16 K16 L16 M16
static const P wp4a[4] = {{19.1f,16.7f},{19.7f,16.7f},{19.7f,16.3f},{19.1f,16.3f}};   // q59 : A16 B16 C16 D16
static const P wp4b[4] = {{19.9f,16.7f},{20.5f,16.7f},{20.5f,16.3f},{19.9f,16.3f}};   // q58 : U15 V15 W15 Z15
// door / window dividers (GeoGebra segments)
static const P trainLines[10][2] = {
    {{5.001f,16.817f},{5.001f,16.209f}},   // b16 : M12 N12
    {{7.8f,16.8f},{7.8f,16.2f}},   // h17 : W12 Z12
    {{11.2f,16.8f},{11.2f,16.2f}},   // m17 : E13 F13
    {{17.2f,16.8f},{17.2f,16.2f}},   // f18 : S13 T13
    {{13.8f,16.8f},{13.8f,16.2f}},   // g18 : U13 V13
    {{19.8f,16.8f},{19.8f,16.2f}},   // m18 : F14 G14
    {{15.5f,17.0f},{15.5f,15.0f}},   // s18 : L14 M14
    {{22.1f,17.0f},{22.1f,15.0f}},   // t18 : N14 O14
    {{9.5f,17.0f},{9.5f,15.0f}},   // a18 : P14 Q14
    {{2.9f,17.008f},{2.9f,15.0f}},   // d21 : A18 B18
};

// =====================================================================
//  2. SMALL HELPERS
// =====================================================================
static void colour(float r, float g, float b) { glColor3f(r, g, b); }

// cross product, used to cut a polygon into triangles
static float cross(P a, P b, P c) { return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x); }

static bool inTriangle(P p, P a, P b, P c)
{
    float d1 = cross(a, b, p), d2 = cross(b, c, p), d3 = cross(c, a, p);
    bool neg = (d1 < 0) || (d2 < 0) || (d3 < 0);
    bool pos = (d1 > 0) || (d2 > 0) || (d3 > 0);
    return !(neg && pos);
}

// fill any simple polygon (works for convex AND concave shapes like the tree crowns)
static void fill(const P* v, int n)
{
    std::vector<int> id(n);
    float area = 0;
    for (int i = 0; i < n; i++) { int j = (i + 1) % n; area += v[i].x * v[j].y - v[j].x * v[i].y; }
    for (int i = 0; i < n; i++) id[i] = (area > 0) ? i : (n - 1 - i);

    glBegin(GL_TRIANGLES);
    bool again = true;
    while (id.size() > 3 && again) {
        again = false;
        int m = (int)id.size();
        for (int i = 0; i < m; i++) {
            int a = id[(i + m - 1) % m], b = id[i], c = id[(i + 1) % m];
            if (cross(v[a], v[b], v[c]) <= 0) continue;
            bool empty = true;
            for (int j = 0; j < m; j++) {
                int k = id[j];
                if (k != a && k != b && k != c && inTriangle(v[k], v[a], v[b], v[c])) { empty = false; break; }
            }
            if (!empty) continue;
            glVertex2f(v[a].x, v[a].y); glVertex2f(v[b].x, v[b].y); glVertex2f(v[c].x, v[c].y);
            id.erase(id.begin() + i);
            again = true;
            break;
        }
    }
    if (id.size() == 3) {
        glVertex2f(v[id[0]].x, v[id[0]].y); glVertex2f(v[id[1]].x, v[id[1]].y); glVertex2f(v[id[2]].x, v[id[2]].y);
    }
    glEnd();
}

static void outline(const P* v, int n)
{
    glColor3f(0, 0, 0);
    glLineWidth(1.5f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < n; i++) glVertex2f(v[i].x, v[i].y);
    glEnd();
}

// fill a polygon with colour (r,g,b) and draw a black border
static void paint(const P* v, int n, float r, float g, float b)
{
    colour(r, g, b);
    fill(v, n);
    outline(v, n);
}
#define SHAPE(a, r, g, b)   paint(a, (int)(sizeof(a) / sizeof(a[0])), r, g, b)

static float dist(P a, P b) { return std::sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y)); }

// filled circle (GeoGebra: Circle(centre, point on circle))
static void circle(P c, P rim)
{
    float r = dist(c, rim);
    colour(0.10f, 0.60f, 0.15f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(c.x, c.y);
    for (int i = 0; i <= 60; i++) {
        float t = 6.2831853f * i / 60;
        glVertex2f(c.x + r * std::cos(t), c.y + r * std::sin(t));
    }
    glEnd();
    colour(0.0f, 0.30f, 0.0f);
    glLineWidth(1.5f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 60; i++) {
        float t = 6.2831853f * i / 60;
        glVertex2f(c.x + r * std::cos(t), c.y + r * std::sin(t));
    }
    glEnd();
}

// half circle = GeoGebra CircumcircleArc(A, M, B) (arc from A through M to B), filled
static void halfCircle(P a, P m, P b)
{
    float d  = 2 * (a.x * (m.y - b.y) + m.x * (b.y - a.y) + b.x * (a.y - m.y));
    float a2 = a.x * a.x + a.y * a.y, m2 = m.x * m.x + m.y * m.y, b2 = b.x * b.x + b.y * b.y;
    P c = { (a2 * (m.y - b.y) + m2 * (b.y - a.y) + b2 * (a.y - m.y)) / d,
            (a2 * (b.x - m.x) + m2 * (a.x - b.x) + b2 * (m.x - a.x)) / d };
    float r  = dist(a, c);
    const float TWO_PI = 6.2831853f;
    float t0    = std::atan2(a.y - c.y, a.x - c.x);
    float sweep = std::atan2(b.y - c.y, b.x - c.x) - t0;
    float mid   = std::atan2(m.y - c.y, m.x - c.x) - t0;
    while (sweep < 0) sweep += TWO_PI;
    while (mid   < 0) mid   += TWO_PI;
    if (mid > sweep) sweep -= TWO_PI;           // choose the side of the circle where M is

    std::vector<P> pts;
    for (int i = 0; i <= 40; i++) {
        float t = t0 + sweep * i / 40.0f;
        P q = { c.x + r * std::cos(t), c.y + r * std::sin(t) };
        pts.push_back(q);
    }
    fill(&pts[0], (int)pts.size());
    outline(&pts[0], (int)pts.size());
}

// =====================================================================
//  3. DRAWING THE PARTS
// =====================================================================
static void drawBuildings()
{
    // building 1 (left)
    SHAPE(building1, 0.78f, 0.62f, 0.50f);
    glColor3f(0, 0, 0);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
    glVertex2f(building1Line[0].x, building1Line[0].y);
    glVertex2f(building1Line[1].x, building1Line[1].y);
    glEnd();

    // building 2 (middle, behind the shop)
    SHAPE(building2Tower, 0.62f, 0.66f, 0.78f);
    SHAPE(building2Body, 0.72f, 0.78f, 0.66f);
    SHAPE(building2Front, 0.88f, 0.82f, 0.62f);

    // building 3 (right)
    SHAPE(building3Left, 0.80f, 0.62f, 0.62f);
    SHAPE(building3Centre, 0.68f, 0.70f, 0.74f);
    SHAPE(building3Right, 0.62f, 0.72f, 0.80f);
}

static void drawBillboard()
{
    SHAPE(postL, 0.30f, 0.30f, 0.30f);          // two supports
    SHAPE(postR, 0.30f, 0.30f, 0.30f);
    SHAPE(boardFrame, 0.25f, 0.25f, 0.28f);     // frame
    SHAPE(boardPanel, 0.95f, 0.95f, 0.85f);     // board (empty, no text)
}

static void drawGround()
{
    SHAPE(roadMid, 0.25f, 0.25f, 0.25f);
    SHAPE(roadLeft, 0.25f, 0.25f, 0.25f);
    SHAPE(roadRight, 0.25f, 0.25f, 0.25f);

    SHAPE(walkMid, 0.70f, 0.70f, 0.70f);
    SHAPE(walkLeft, 0.70f, 0.70f, 0.70f);
    SHAPE(walkRight, 0.70f, 0.70f, 0.70f);

    SHAPE(bedLeft, 0.45f, 0.30f, 0.15f);
    SHAPE(bedRight, 0.45f, 0.30f, 0.15f);
}

static void drawTree(const Tree& t)
{
    paint(t.crown, t.nCrown, 0.45f, 0.28f, 0.10f);          // trunk + branches
    for (int i = 0; i < t.nLeaf; i++) circle(t.ctr[i], t.rim[i]);   // leaves
}

static void drawLamp(const Lamp& L)
{
    paint(L.base, 4, 0.2f, 0.2f, 0.2f);
    paint(L.foot, 4, 0.2f, 0.2f, 0.2f);
    paint(L.collar, 4, 0.2f, 0.2f, 0.2f);
    paint(L.pole, 4, 0.2f, 0.2f, 0.2f);

    paint(L.light, 6, 1.0f, 0.9f, 0.2f);                    // main light (yellow)
    paint(L.plate, 6, 1.0f, 0.9f, 0.2f);

    colour(0.2f, 0.2f, 0.2f);                               // half circle on top
    halfCircle(L.arcA, L.arcM, L.arcB);
}

static void drawShop()
{
    SHAPE(shopWall, 0.55f, 0.35f, 0.25f);
    SHAPE(shopSign, 0.50f, 0.10f, 0.10f);
    SHAPE(signBoard, 0.95f, 0.90f, 0.60f);

    SHAPE(windowL, 0.65f, 0.85f, 1.0f);                     // side windows (glass)
    SHAPE(windowR, 0.65f, 0.85f, 1.0f);

    SHAPE(frameL, 0.60f, 0.60f, 0.65f);                     // door frames
    SHAPE(frameR, 0.60f, 0.60f, 0.65f);

    SHAPE(doorL, 0.65f, 0.85f, 1.0f);                       // glass doors (middle)
    SHAPE(doorR, 0.65f, 0.85f, 1.0f);

    // racks seen through the glass
    SHAPE(rackL, 0.55f, 0.35f, 0.15f);
    SHAPE(rackL1, 0.30f, 0.18f, 0.08f);
    SHAPE(rackL2, 0.30f, 0.18f, 0.08f);
    SHAPE(rackL3, 0.30f, 0.18f, 0.08f);
    SHAPE(rackL4, 0.30f, 0.18f, 0.08f);
    SHAPE(rackR, 0.55f, 0.35f, 0.15f);
    SHAPE(rackR1, 0.30f, 0.18f, 0.08f);
    SHAPE(rackR2, 0.30f, 0.18f, 0.08f);
    SHAPE(rackR3, 0.30f, 0.18f, 0.08f);
    SHAPE(rackR4, 0.30f, 0.18f, 0.08f);

    SHAPE(handleL, 0.10f, 0.10f, 0.10f);                    // door handles
    SHAPE(handleR, 0.10f, 0.10f, 0.10f);
}

static void drawPowerBox()                                  // plain, no design
{
    SHAPE(powerPlinth, 0.55f, 0.55f, 0.55f);
    SHAPE(powerBody, 0.40f, 0.50f, 0.40f);
    SHAPE(powerDoor, 0.30f, 0.40f, 0.30f);
}

static void drawBridge()
{
    SHAPE(pillarL, 0.60f, 0.60f, 0.62f);                    // side pillars (walls)
    SHAPE(pillarR, 0.60f, 0.60f, 0.62f);
    SHAPE(capL, 0.50f, 0.50f, 0.52f);
    SHAPE(capR, 0.50f, 0.50f, 0.52f);
    SHAPE(girder, 0.45f, 0.45f, 0.47f);
    SHAPE(deck, 0.35f, 0.35f, 0.38f);                       // rail deck
}

static void drawTrain()
{
    // cars
    SHAPE(car1, 0.15f, 0.35f, 0.75f);
    SHAPE(car2, 0.15f, 0.35f, 0.75f);
    SHAPE(car3, 0.15f, 0.35f, 0.75f);
    SHAPE(car4, 0.15f, 0.35f, 0.75f);

    // joints between the cars
    SHAPE(joint12, 0.25f, 0.25f, 0.30f);
    SHAPE(joint23, 0.25f, 0.25f, 0.30f);
    SHAPE(joint34, 0.25f, 0.25f, 0.30f);

    // front and back window
    SHAPE(noseL, 0.15f, 0.15f, 0.20f);
    SHAPE(noseR, 0.15f, 0.15f, 0.20f);
    SHAPE(noseGlassL, 0.75f, 0.92f, 1.0f);
    SHAPE(noseGlassR, 0.75f, 0.92f, 1.0f);

    // doors
    SHAPE(trainDoor1, 0.10f, 0.20f, 0.50f);
    SHAPE(trainDoor2, 0.10f, 0.20f, 0.50f);
    SHAPE(trainDoor3, 0.10f, 0.20f, 0.50f);
    SHAPE(trainDoor4, 0.10f, 0.20f, 0.50f);
    SHAPE(pane1a, 0.75f, 0.92f, 1.0f);  SHAPE(pane1b, 0.75f, 0.92f, 1.0f);
    SHAPE(pane2a, 0.75f, 0.92f, 1.0f);  SHAPE(pane2b, 0.75f, 0.92f, 1.0f);
    SHAPE(pane3a, 0.75f, 0.92f, 1.0f);  SHAPE(pane3b, 0.75f, 0.92f, 1.0f);
    SHAPE(pane4a, 0.75f, 0.92f, 1.0f);  SHAPE(pane4b, 0.75f, 0.92f, 1.0f);

    // windows
    SHAPE(win1, 0.15f, 0.15f, 0.20f);
    SHAPE(win2a, 0.15f, 0.15f, 0.20f);
    SHAPE(win2b, 0.15f, 0.15f, 0.20f);
    SHAPE(win3a, 0.15f, 0.15f, 0.20f);
    SHAPE(win3b, 0.15f, 0.15f, 0.20f);
    SHAPE(win4, 0.15f, 0.15f, 0.20f);
    SHAPE(wp1a, 0.75f, 0.92f, 1.0f);  SHAPE(wp1b, 0.75f, 0.92f, 1.0f);
    SHAPE(wp2a, 0.75f, 0.92f, 1.0f);  SHAPE(wp2b, 0.75f, 0.92f, 1.0f);
    SHAPE(wp2c, 0.75f, 0.92f, 1.0f);  SHAPE(wp2d, 0.75f, 0.92f, 1.0f);
    SHAPE(wp3a, 0.75f, 0.92f, 1.0f);  SHAPE(wp3b, 0.75f, 0.92f, 1.0f);
    SHAPE(wp3c, 0.75f, 0.92f, 1.0f);  SHAPE(wp3d, 0.75f, 0.92f, 1.0f);
    SHAPE(wp4a, 0.75f, 0.92f, 1.0f);  SHAPE(wp4b, 0.75f, 0.92f, 1.0f);

    // dividers
    colour(0.0f, 0.0f, 0.0f);
    glLineWidth(2);
    glBegin(GL_LINES);
    for (int i = 0; i < 10; i++) {
        glVertex2f(trainLines[i][0].x, trainLines[i][0].y);
        glVertex2f(trainLines[i][1].x, trainLines[i][1].y);
    }
    glEnd();
}

// =====================================================================
//  4. GLUT
// =====================================================================
static void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    drawBuildings();
    drawBillboard();
    drawGround();
    drawTree(treeLeft);
    drawTree(treeRight);
    drawBridge();
    drawTrain();
    drawShop();
    drawPowerBox();
    drawLamp(lampLeft);
    drawLamp(lampRight);

    glutSwapBuffers();
}

static void reshape(int w, int h)
{
    // keep the proportion of the GeoGebra drawing
    float worldAspect = (WORLD_R - WORLD_L) / (WORLD_T - WORLD_B);
    int vw = w, vh = h;
    if ((float)w / h > worldAspect) vw = (int)(h * worldAspect);
    else                            vh = (int)(w / worldAspect);
    glViewport((w - vw) / 2, (h - vh) / 2, vw, vh);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(WORLD_L, WORLD_R, WORLD_B, WORLD_T, -1, 1);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(760, 714);
    glutInitWindowPosition(40, 40);
    glutCreateWindow("OpenGL Project - Shop, Buildings, Metro Bridge and Train");
    glClearColor(0.60f, 0.80f, 1.0f, 1.0f);                 // sky
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();
    return 0;
}