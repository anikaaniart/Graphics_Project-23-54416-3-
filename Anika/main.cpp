#include <GL/glut.h>
#include <cmath>

int currentScreen = 0;
int scenario = 1;

bool timer1Running = false;
bool timer2Running = false;

float fish1_1X = 0.0;
float fish1_2X = 0.0;
float planeX = 300;

float turbineAngle = 0.0;

float bubbleY1 = -0.9;
float bubbleY2 = -0.95;
float bubbleY3 = -1.0;


float subX = -0.8;
float subY = 0.2;


int subState = 0;
float shipX = 0;


float sunX = 0.78;
float sunY = 0.18;
bool sunMoving = false;
bool isNight = false;

// cloud
float cloud1X = -0.2;
float cloud2X = -0.8;
float cloud3X = 0.5;

float jellyX = 0.3;
float jellyY = -0.2;

float jellyWave = 0.0;
float birdX = 0.0;          // horizontal position
float birdY = 0.7;          // vertical position
float birdScale = 1.0;      // size of birds
float wingOffset = 0.02;    // wing flap amount
bool wingUp = true;         // wing direction

bool birdAnimating = false;


float boatX = 360;
float boatY = 345;
float netOffsetY = 0;


const float netMinY = 0;
const float netMaxY = 300;

// for fish
// Fish1
float fish1X = 400;
float fish1Y = 250;
float fish1Scale = 0.3;
bool fish1Caught = false;

// Fish2
float fish2X = 200;
float fish2Y = 300;
float fish2Scale = 0.3;
bool fish2Caught = false;

// Fish3
float fish3X = 650;
float fish3Y = 200;
float fish3Scale = 0.2;
bool fish3Caught = false;

// Fish4
float fish4X = 520;
float fish4Y = 260;
float fish4Scale = 0.4;
bool fish4Caught = false;

// Fish5
float fish5X = 100;
float fish5Y = 180;
float fish5Scale = 0.4;
bool fish5Caught = false;

float fish6X = 300;
float fish6Y = 150;
float fish6Scale = 0.35;
bool fish6Caught = false;

float fish7X = 600;
float fish7Y = 280;
float fish7Scale = 0.25;
bool fish7Caught = false;

float cruiseShipX = 50;
bool cruiseShipMoving = true;
bool rainMode = false;

float rainOffset = 0.0;

float turbineSpeed = 2.0f;


float jelly2X = 200;
float jelly2Y = 100;
float jelly2Wave = 0.0;

float jelly3X = 550;
float jelly3Y = 150;
float jelly3Wave = 1.0;

float jelly2DX = 0.5f, jelly2DY = 0.4f;
float jelly3DX = -0.4f, jelly3DY = 0.5f;

void circle(float cx, float cy, float r)
{
    glBegin(GL_POLYGON);
    for(int i = 0; i < 100; i++)
    {
        float angle = 2 * 3.1416 * i / 100;
        float x = r * cos(angle);
        float y = r * sin(angle);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}

void ellipse(float cx, float cy, float rx, float ry)
{
    glBegin(GL_POLYGON);
    for(int i = 0; i < 100; i++)
    {
        float angle = 2 * 3.1416 * i / 100;

        float x = rx * cos(angle);
        float y = ry * sin(angle);

        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}

void sun()
{
    if(isNight)
        return;


    glColor3f(1.0, 0.9, 0.0);
    circle(sunX, sunY, 0.08);

    glLineWidth(1);

    // Rays
    glColor3f(1.0, 0.8, 0.0);
    glBegin(GL_LINES);

    // up
    glVertex2f(sunX, sunY + 0.10);
    glVertex2f(sunX, sunY + 0.20);

    // down
    glVertex2f(sunX, sunY - 0.10);
    glVertex2f(sunX, sunY - 0.20);

    // left
    glVertex2f(sunX - 0.10, sunY);
    glVertex2f(sunX - 0.20, sunY);

    // right
    glVertex2f(sunX + 0.10, sunY);
    glVertex2f(sunX + 0.20, sunY);

    // upper-right diagonal
    glVertex2f(sunX + 0.05, sunY + 0.05);
    glVertex2f(sunX + 0.15, sunY + 0.15);

    // upper-left diagonal
    glVertex2f(sunX - 0.05, sunY + 0.05);
    glVertex2f(sunX - 0.15, sunY + 0.15);

    // lower-right diagonal
    glVertex2f(sunX + 0.05, sunY - 0.05);
    glVertex2f(sunX + 0.15, sunY - 0.15);

    // lower-left diagonal
    glVertex2f(sunX - 0.05, sunY - 0.05);
    glVertex2f(sunX - 0.15, sunY - 0.15);

    glEnd();
}

void moon()
{
    if(!isNight)
        return;


    glColor3f(1.0, 1.0, 0.9);
    circle(-0.75, 0.75, 0.06);


    glColor3f(0.0, 0.0, 0.0);
    circle(-0.78, 0.77, 0.06);
}

void cargoShip(float x, float y)
{
    glBegin(GL_POLYGON);
    glColor3f(1, 0, 0);
    glVertex2f(x + 0.032, y);
    glVertex2f(x + 0.037, y + 0.016);
    glVertex2f(x + 0.48, y + 0.016);
    glVertex2f(x + 0.485, y);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.015, 0, 0.297);
    glVertex2f(x + 0.036, y + 0.016);
    glVertex2f(x + 0.036, y + 0.07);
    glVertex2f(x + 0.48, y + 0.07);
    //glVertex2f(x + 0.46, y + 0.05);
    //glVertex2f(x + 0.44, y + 0.04);
    glVertex2f(x + 0.48, y + 0.016);
    glEnd();

    // middle building
    // 1st floor
    glBegin(GL_POLYGON);
    glColor3f(0.84, 0.91, 0.949);
    glVertex2f(x+0.2, y+0.07);
    glVertex2f(x+0.45, y+0.07);
    glVertex2f(x+0.45, y+0.13);
    glVertex2f(x+0.2, y+0.13);
    glEnd();
    glLineWidth(0.5);
    glBegin(GL_LINE_LOOP);
    glColor3f(0, 0, 0);
    glVertex2f(x+0.2, y+0.07);
    glVertex2f(x+0.45, y+0.07);
    glVertex2f(x+0.45, y+0.13);
    glVertex2f(x+0.2, y+0.13);
    glEnd();

    //window
    float a = x;
    for (int i = 0; i < 7; i++)
    {
        glBegin(GL_POLYGON);
        if(isNight)
            glColor3f(1, 1, 0);   // yellow
        else
            glColor3f(0, 0, 0);   // white
        glVertex2f(a+0.23, y+0.09);
        glVertex2f(a+0.24, y+0.09);
        glVertex2f(a+0.24, y+0.11);
        glVertex2f(a+0.23, y+0.11);
        glEnd();
        a += 0.03;
    }

    // 2nd floor
    glBegin(GL_POLYGON);
    glColor3f(0.84, 0.91, 0.949);
    glVertex2f(x+0.21, y+0.13);
    glVertex2f(x+0.44, y+0.13);
    glVertex2f(x+0.44, y+0.19);
    glVertex2f(x+0.21, y+0.19);
    glEnd();
    glBegin(GL_LINE_LOOP);
    glColor3f(0, 0, 0);
    glVertex2f(x+0.21, y+0.13);
    glVertex2f(x+0.44, y+0.13);
    glVertex2f(x+0.44, y+0.19);
    glVertex2f(x+0.21, y+0.19);
    glEnd();

    //window
    float b = x;
    for (int i = 0; i < 7; i++)
    {
        glBegin(GL_POLYGON);
        if(isNight)
            glColor3f(1, 1, 0);   // yellow
        else
            glColor3f(0, 0, 0);   // black
        glVertex2f(b+0.235, y+0.15);
        glVertex2f(b+0.245, y+0.15);
        glVertex2f(b+0.245, y+0.17);
        glVertex2f(b+0.235, y+0.17);
        glEnd();
        b += 0.03;
    }

    // middle top pillar
    glBegin(GL_POLYGON);
    glColor3f(1, 1, 1);
    glVertex2f(x+0.315, y+0.25);
    glVertex2f(x+0.323, y+0.45);
    glVertex2f(x+0.327, y+0.45);
    glVertex2f(x+0.335, y+0.25);
    glEnd();
    circle(x+0.325, y+0.45, 0.008);
    glBegin(GL_LINES);
    glVertex2f(x+0.323, y+0.4);
    glVertex2f(x+0.25, y+0.25);
    glVertex2f(x+0.327, y+0.4);
    glVertex2f(x+0.4, y+0.25);
    glEnd();

    // middle railing white
    glLineWidth(1);
    glBegin(GL_LINES);
    glColor3f(1, 1, 1);
    glVertex2f(x + 0.1, y + 0.08);
    glVertex2f(x + 0.48, y + 0.08);
    glEnd();
    glBegin(GL_LINES);
    glColor3f(1, 1, 1);
    glVertex2f(x+0.30, y + 0.08);
    glVertex2f(x+0.30, y + 0.07);
    glEnd();
    glBegin(GL_LINES);
    glColor3f(1, 1, 1);
    glVertex2f(x+0.25, y + 0.08);
    glVertex2f(x+0.25, y + 0.07);
    glEnd();
    glBegin(GL_LINES);
    glColor3f(1, 1, 1);
    glVertex2f(x+0.20, y + 0.08);
    glVertex2f(x+0.20, y + 0.07);
    glEnd();
    glBegin(GL_LINES);
    glColor3f(1, 1, 1);
    glVertex2f(x+0.15, y + 0.08);
    glVertex2f(x+0.15, y + 0.07);
    glEnd();

    //3rd floor
    glBegin(GL_POLYGON);
    glColor3f(0.84, 0.91, 0.949);
    glVertex2f(x+0.22, y+0.19);
    glVertex2f(x+0.43, y+0.19);
    glVertex2f(x+0.43, y+0.25);
    glVertex2f(x+0.22, y+0.25);
    glEnd();
    glBegin(GL_LINE_LOOP);
    glColor3f(0, 0, 0);
    glVertex2f(x+0.22, y+0.19);
    glVertex2f(x+0.43, y+0.19);
    glVertex2f(x+0.43, y+0.25);
    glVertex2f(x+0.22, y+0.25);
    glEnd();

    //window
    float c = x;
    for (int i = 0; i < 6; i++)
    {
        glBegin(GL_POLYGON);
        if(isNight)
            glColor3f(1, 1, 0);   // yellow
        else
            glColor3f(0, 0, 0);   // black
        glVertex2f(c+0.25, y+0.21);
        glVertex2f(c+0.26, y+0.21);
        glVertex2f(c+0.26, y+0.23);
        glVertex2f(c+0.25, y+0.23);
        glEnd();
        c += 0.03;
    }

    glBegin(GL_POLYGON);
    glColor3f(0.015, 0, 0.297);
    glVertex2f(x, y + 0.1);
    glVertex2f(x + 0.1025, y + 0.1);
    glVertex2f(x + 0.166, y + 0.016);
    glVertex2f(x + 0.036, y + 0.016);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.015, 0, 0.297);
    glVertex2f(x + 0.48, y + 0.05);
    glVertex2f(x + 0.55, y + 0.135);
    glVertex2f(x + 0.42, y + 0.135);
    glVertex2f(x + 0.35, y + 0.05);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.015, 0, 0.297);
    glVertex2f(x + 0.35, y + 0.03);
    glVertex2f(x + 0.4, y + 0.1);
    glVertex2f(x + 0.33, y + 0.1);
    glVertex2f(x + 0.28, y + 0.03);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.84, 0.91, 0.949);
    glVertex2f(x + 0.02, y + 0.1);
    glVertex2f(x + 0.0985, y + 0.1);
    glVertex2f(x + 0.0985, y + 0.2);
    glVertex2f(x + 0.13, y + 0.22);
    glVertex2f(x + 0.13, y + 0.25);
    glVertex2f(x + 0.02, y + 0.25);
    //glVertex2f(x - 0.0115, y + 0.25);
    //glVertex2f(x - 0.0115, y + 0.22);
    glVertex2f(x + 0.02, y + 0.2);
    glEnd();

    glLineWidth(1);
    glBegin(GL_LINES);
    glColor3f(1, 1, 1);
    glVertex2f(x + 0.021, y + 0.25);
    glVertex2f(x + 0.021, y + 0.26);
    glVertex2f(x + 0.021, y + 0.26);
    glVertex2f(x + 0.13, y + 0.26);
    glVertex2f(x + 0.13, y + 0.26);
    glVertex2f(x + 0.13, y + 0.25);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0, 0, 0);
    glVertex2f(x + 0.05, y + 0.16);
    glVertex2f(x + 0.06, y + 0.13);
    glVertex2f(x + 0.06, y + 0.13);
    glVertex2f(x + 0.05, y + 0.16);
    glEnd();

    // top stripe
    glLineWidth(4);
    glBegin(GL_LINES);
    glColor3f(0.39, 0.53, 0.586);
    glVertex2f(x + 0.02, y + 0.22);
    glVertex2f(x + 0.1, y + 0.19);
    glEnd();
    // left window
    if (!isNight)
        glColor3f(0, 0, 0);
    else
        glColor3f(1, 1, 0);
    circle(x + 0.04, y + 0.19, 0.01);
    circle(x + 0.08, y + 0.19, 0.01);

    // bottom stripe
    glLineWidth(4);
    glBegin(GL_LINES);
    glColor3f(0.39, 0.53, 0.586);
    glVertex2f(x + 0.02, y + 0.18);
    glVertex2f(x + 0.1, y + 0.15);
    glEnd();




}

// fishing boat
void drawShip2(float x, float y)
{
    // Roof
    glColor3f(0.32, 0.32, 0.324);
    glBegin(GL_QUADS);
    glVertex2f(x + 55,  y + 52);
    glVertex2f(x + 90, y + 52);
    glVertex2f(x + 90, y + 58);
    glVertex2f(x + 55,  y + 58);
    glEnd();

    // Chimni
    glColor3f(0.32, 0.32, 0.324);
    glBegin(GL_QUADS);
    glVertex2f(x + 95,  y + 52);
    glVertex2f(x + 103, y + 52);
    glVertex2f(x + 103, y + 63);
    glVertex2f(x + 95,  y + 63);
    glEnd();

    // Crane lines
    glLineWidth(3);
    glColor3f(0.32, 0.32, 0.324);

    glBegin(GL_LINES);
    glVertex2f(x + 118, y + 52);
    glVertex2f(x + 130, y + 87);

    glVertex2f(x + 130, y + 87);
    glVertex2f(x + 154, y + 79);
    glEnd();

    // net rope
    glLineWidth(1);
    glBegin(GL_LINES);
    glColor3f(0, 0, 0);
    glVertex2f(x + 118, y + 52);
    glVertex2f(x + 154, y + 79);

    glVertex2f(x + 154, y + 79);
    glVertex2f(x + 154, y + 65);
    glEnd();

    glColor3f(0.715, 0.715, 0.715);
    circle(x+130, y+87, 3);
    glColor3f(0, 0, 0);
    circle(x+130, y+87, 1.5);

    glColor3f(0.715, 0.715, 0.715);
    circle(x+154, y+79, 2.5);
    glColor3f(0, 0, 0);
    circle(x+154, y+79, 1);

    // hook pilar
    glColor3f(0.32, 0.32, 0.324);
    glBegin(GL_QUADS);
    glVertex2f(x+114, y+27);
    glVertex2f(x+122, y+27);
    glVertex2f(x+122, y+52);
    glVertex2f(x+114, y+52);
    glEnd();
    glColor3f(0.715, 0.715, 0.715);
    circle(x+118, y+51, 4);
    glColor3f(0, 0, 0);
    circle(x+118, y+51, 2);

    // Main cabin
    glColor3f(0.8, 0.8, 0.8);
    glBegin(GL_QUADS);
    glVertex2f(x + 34,  y + 27);
    glVertex2f(x + 34+80,  y + 27);
    glVertex2f(x + 34+80,  y + 52);
    glVertex2f(x + 34,  y + 52);
    glEnd();

    // Window
    for (int i = 0; i < 4; i++)
    {
        glBegin(GL_QUADS);
        glColor3f(0.76, 0.9, 0.97);
        glVertex2f(x + 35 + i * 14, y + 33);
        glVertex2f(x + 49 + i * 14, y + 33);
        glVertex2f(x + 49 + i * 14, y + 45);
        glVertex2f(x + 35 + i * 14, y + 45);
        glEnd();
        // border
        glBegin(GL_LINE_LOOP);
        glColor3f(0, 0, 0);
        glVertex2f(x + 35 + i * 14, y + 33);
        glVertex2f(x + 49 + i * 14, y + 33);
        glVertex2f(x + 49 + i * 14, y + 45);
        glVertex2f(x + 35 + i * 14, y + 45);
        glEnd();
    }

    // Door
    glColor3f(0.578, 0.574, 0.586);
    glBegin(GL_QUADS);
    glVertex2f(x + 96.5, y + 26);
    glVertex2f(x + 109.5, y + 26);
    glVertex2f(x + 109.5, y + 48);
    glVertex2f(x + 96.5, y + 48);
    glEnd();
    glColor3f(0, 0, 0);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x + 96.5, y + 26);
    glVertex2f(x + 109.5, y + 26);
    glVertex2f(x + 109.5, y + 48);
    glVertex2f(x + 96.5, y + 48);
    glEnd();

    // Porthole
    glColor3f(0, 0, 0);
    circle(x + 102.7, y + 40, 5);
    glColor3f(0.76, 0.9, 0.97);
    circle(x + 102.7, y + 40, 4);

    // Hull top
    glColor3f(0.297, 0.55, 0.711);
    glBegin(GL_POLYGON);
    glVertex2f(x, y + 32.5);
    glVertex2f(x + 215, y + 25);
    glVertex2f(x + 206, y + 8);
    glVertex2f(x + 32,  y + 8);
    glEnd();

    // Hull bottom
    glColor3f(0.129, 0.246, 0.348);
    glBegin(GL_POLYGON);
    glVertex2f(x + 14,  y + 21);
    glVertex2f(x + 210.5, y + 17);
    glVertex2f(x + 204.5, y);
    glVertex2f(x + 41,  y);
    glEnd();

    // Net rope
    glColor3f(0, 0, 0);
    glBegin(GL_LINES);
    glVertex2f(x + 154, y + 75);
    glVertex2f(x + 154, y + 65 - netOffsetY);
    glEnd();

    // Net
    glColor4f(0.85, 0.85, 0.85, 0.4);

    // Bag shape
    glBegin(GL_POLYGON);
    glVertex2f(x + 154, y + 65 - netOffsetY);
    glVertex2f(x + 172, y + 48 - netOffsetY);
    glVertex2f(x + 186, y + 28 - netOffsetY);
    glVertex2f(x + 170, y + 6  - netOffsetY);
    glVertex2f(x + 145, y + 6  - netOffsetY);
    glVertex2f(x + 129, y + 28 - netOffsetY);
    glVertex2f(x + 142, y + 48 - netOffsetY);
    glEnd();

    // Outer border
    glLineWidth(1);
    glColor3f(0, 0, 0);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x + 154, y + 65 - netOffsetY);
    glVertex2f(x + 172, y + 48 - netOffsetY);
    glVertex2f(x + 186, y + 28 - netOffsetY);
    glVertex2f(x + 170, y + 6  - netOffsetY);
    glVertex2f(x + 145, y + 6  - netOffsetY);
    glVertex2f(x + 129, y + 28 - netOffsetY);
    glVertex2f(x + 142, y + 48 - netOffsetY);
    glEnd();

    // Net mesh
    glBegin(GL_LINES);

    // diagonal lines
    // One direction
    glVertex2f(x + 130, y + 30 - netOffsetY);
    glVertex2f(x + 163, y + 58 - netOffsetY);
    glVertex2f(x + 136, y + 18 - netOffsetY);
    glVertex2f(x + 170, y + 50 - netOffsetY);
    glVertex2f(x + 141, y + 10 - netOffsetY);
    glVertex2f(x + 179, y + 40 - netOffsetY);
    glVertex2f(x + 145, y + 6  - netOffsetY);
    glVertex2f(x + 180, y + 20 - netOffsetY);

    // Another direction
    glVertex2f(x + 148, y + 58 - netOffsetY);
    glVertex2f(x + 184, y + 25 - netOffsetY);
    glVertex2f(x + 140, y + 45 - netOffsetY);
    glVertex2f(x + 180, y + 18 - netOffsetY);
    glVertex2f(x + 130, y + 30 - netOffsetY);
    glVertex2f(x + 170, y + 6  - netOffsetY);
    glEnd();
}

void drawStars()
{
    if(!isNight) return;

    glPointSize(2);
    glBegin(GL_POINTS);
    glColor3f(1, 1, 1);

    glVertex2f(-0.8, 0.8);
    glVertex2f(-0.6, 0.9);
    glVertex2f(-0.3, 0.7);
    glVertex2f(0.0, 0.85);
    glVertex2f(0.2, 0.75);
    glVertex2f(0.5, 0.9);
    glVertex2f(0.8, 0.8);
    glVertex2f(0.6, 0.65);
    glVertex2f(-0.1, 0.95);
    glVertex2f(-0.9, 0.6);

    glEnd();
}

void drawFish(float x, float y)
{
    //top wing
    glColor3f(1.0, 0.2, 0.0);
    ellipse(x + 0.165, y + 0.065, 0.07, 0.029);

    //bottom wing
    ellipse(x + 0.173, y - 0.0052, 0.04375, 0.0158);

    //tail wing
    glBegin(GL_TRIANGLES);
    glColor3f(1.0, 0.5, 0.0);
    glVertex2f(x + 0.2, y + 0.038);
    glVertex2f(x + 0.263 + 0.017, y + 0.038 + 0.06);
    glVertex2f(x + 0.26, y + 0.038 + 0.009);
    glEnd();
    glBegin(GL_TRIANGLES);
    glColor3f(1.0, 0.5, 0.0);
    glVertex2f(x + 0.2, y + 0.038);
    glVertex2f(x + 0.26, y + 0.038 - 0.009);
    glVertex2f(x + 0.263 + 0.017, y + 0.038 - 0.06);
    glEnd();

    // bottom triangle wing
    glBegin(GL_TRIANGLES);
    glColor3f(1.0, 0.2, 0.0);
    glVertex2f(x + 0.07875, y + 0.0254);
    glVertex2f(x + 0.0949, y - 0.013);
    glVertex2f(x + 0.07125, y - 0.018);
    glEnd();

    //body
    glColor3f(1.0, 0.5, 0.0);
    ellipse(x + 0.13, y + 0.0375, 0.13, 0.0375);

    //head
    //eyes
    glColor3f(0, 0, 0);
    circle(x + 0.015, y + 0.0446, 0.0044);
    //beak
    glBegin(GL_LINE_LOOP);
    glVertex2f(x + 0.002, y + 0.02835);
    glVertex2f(x + 0.0137, y + 0.030);
    glVertex2f(x + 0.0254, y + 0.02835);
    glEnd();
    //head shape
    glBegin(GL_LINE_STRIP);
    glVertex2f(x + 0.03875, y + 0.0637);
    glVertex2f(x + 0.04625, y + 0.0371);
    glVertex2f(x + 0.03875, y + 0.0104);
    glEnd();
}


void jellyFish(float x, float y)
{
    // Head
    glColor4f(1.0, 0.5, 0.9, 0.7);

    glBegin(GL_POLYGON);

    for(int i = 0; i <= 100; i++)
    {
        float angle = 3.1416 * i / 100;

        float dx = 0.06 * cos(angle);
        float dy = 0.05 * sin(angle);

        glVertex2f(x + dx, y + dy);
    }

    glVertex2f(x + 0.06, y);
    glVertex2f(x - 0.06, y);

    glEnd();


    // Inner glow
    glColor4f(1.0, 0.8, 1.0, 0.5);
    ellipse(x, y + 0.005, 0.035, 0.025);


    // Tentacles
    glColor3f(1.0, 0.7, 1.0);

    for(float i = -0.04; i <= 0.04; i += 0.02)
    {
        glBegin(GL_LINE_STRIP);

        for(int j = 0; j < 20; j++)
        {
            float ty = y - (j * 0.008);

            // Curvy movement
            float tx = x + i + sin(j * 0.6 + glutGet(GLUT_ELAPSED_TIME) * 0.005) * 0.008;

            glVertex2f(tx, ty);
        }

        glEnd();
    }
}

void drawFish(float x, float y, float r, float g, float b)
{
    //top wing
    glColor3f(r, g-0.1, b+0.1);
    ellipse(x - 0.165, y + 0.065, 0.07, 0.029);

    //bottom wing
    ellipse(x - 0.173, y - 0.0052, 0.04375, 0.0158);

    // bottom triangle wing
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 0.07875, y + 0.0254);
    glVertex2f(x - 0.0949, y - 0.013);
    glVertex2f(x - 0.07125, y - 0.018);
    glEnd();

    //tail wing (now LEFT side)
    glBegin(GL_TRIANGLES);
    glColor3f(r, g, b);
    glVertex2f(x - 0.2, y + 0.038);
    glVertex2f(x - (0.263 + 0.017), y + 0.038 + 0.06);
    glVertex2f(x - 0.26, y + 0.038 + 0.009);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.809, 0.809, 0.809);
    glVertex2f(x - 0.2, y + 0.038);
    glVertex2f(x - 0.26, y + 0.038 - 0.009);
    glVertex2f(x - (0.263 + 0.017), y + 0.038 - 0.06);
    glEnd();

    //body
    ellipse(x - 0.13, y + 0.0375, 0.13, 0.0375);

    //head (now RIGHT side)
    //eyes
    glColor3f(0, 0, 0);
    circle(x - 0.015, y + 0.0446, 0.0044);

    //beak
    glBegin(GL_LINE_LOOP);
    glVertex2f(x - 0.002, y + 0.02835);
    glVertex2f(x - 0.0137, y + 0.030);
    glVertex2f(x - 0.0254, y + 0.02835);
    glEnd();

    //head shape
    glBegin(GL_LINE_STRIP);
    glVertex2f(x - 0.03875, y + 0.0637);
    glVertex2f(x - 0.04625, y + 0.0371);
    glVertex2f(x - 0.03875, y + 0.0104);
    glEnd();
}

// draw fish
void drawFish2(float x, float y, float s)
{
    // Top Fin
    glColor3f(1, 0.2, 0);
    ellipse(x + 90*s, y + 35*s, 38*s, 16*s);

    // Bottom Fin
    ellipse(x + 94*s, y - 5*s, 24*s, 9*s);

    // Tail
    glColor3f(1, 0.5, 0);

    // Upper tail
    glBegin(GL_TRIANGLES);
    glVertex2f(x + 110*s, y + 20*s);
    glVertex2f(x + 155*s, y + 55*s);
    glVertex2f(x + 145*s, y + 25*s);
    glEnd();

    // Lower tail
    glBegin(GL_TRIANGLES);
    glVertex2f(x + 110*s, y + 20*s);
    glVertex2f(x + 145*s, y + 15*s);
    glVertex2f(x + 155*s, y - 15*s);
    glEnd();

    // Small Lower Fin
    glColor3f(1, 0.2, 0);
    glBegin(GL_TRIANGLES);
    glVertex2f(x + 43*s, y + 13*s);
    glVertex2f(x + 52*s, y - 10*s);
    glVertex2f(x + 38*s, y - 13*s);
    glEnd();

    // Body
    glColor3f(1, 0.5, 0);
    ellipse(x + 72*s, y + 20*s, 72*s, 20*s);

    // Eye
    glColor3f(0, 0, 0);
    circle(x + 8*s, y + 24*s, 2.5*s);

    // Mouth
    glBegin(GL_LINE_LOOP);
    glVertex2f(x + 1*s,  y + 15*s);
    glVertex2f(x + 8*s,  y + 16*s);
    glVertex2f(x + 15*s, y + 15*s);
    glEnd();

    // Gill
    glBegin(GL_LINE_STRIP);
    glVertex2f(x + 22*s, y + 34*s);
    glVertex2f(x + 26*s, y + 20*s);
    glVertex2f(x + 22*s, y + 6*s);
    glEnd();
}

void drawFish3(float x, float y, float s, float r, float g, float b)
{
    // Top Fin
    glColor3f(r, g - 0.1f, b + 0.1f);
    ellipse(x - 90*s, y + 35*s, 38*s, 16*s);

    // Bottom Fin
    ellipse(x - 94*s, y - 5*s, 24*s, 9*s);

    // Small Lower Fin
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 43*s, y + 13*s);
    glVertex2f(x - 52*s, y - 10*s);
    glVertex2f(x - 39*s, y - 13*s);
    glEnd();

    // Tail
    glColor3f(r, g, b);

    // Upper tail
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 110*s, y + 20*s);
    glVertex2f(x - 155*s, y + 55*s);
    glVertex2f(x - 143*s, y + 25*s);
    glEnd();

    // Lower tail
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 110*s, y + 20*s);
    glVertex2f(x - 143*s, y + 15*s);
    glVertex2f(x - 155*s, y - 15*s);
    glEnd();

    // Body
    glColor3f(r, g, b);
    ellipse(x - 72*s, y + 20*s, 72*s, 20*s);

    // Eye
    glColor3f(0.0f, 0.0f, 0.0f);
    circle(x - 8*s, y + 24*s, 2.5*s);

    // Mouth
    glBegin(GL_LINE_LOOP);
    glVertex2f(x - 1*s,  y + 15*s);
    glVertex2f(x - 8*s,  y + 16*s);
    glVertex2f(x - 15*s, y + 15*s);
    glEnd();

    // Gill
    glBegin(GL_LINE_STRIP);
    glVertex2f(x - 22*s, y + 34*s);
    glVertex2f(x - 26*s, y + 20*s);
    glVertex2f(x - 22*s, y + 6*s);
    glEnd();
}

void submarine(float x, float y)
{

    //  Body (
    glColor3f(1.0f, 0.0f, 0.0f);

    circle(x + 0.28, y - 0.78, 0.08);
    glBegin(GL_QUADS);
    glVertex2f(x + 0.28f, y -0.86f);
    glVertex2f(x + 0.52f, y -0.86f);
    glVertex2f(x + 0.52f, y -0.70f);
    glVertex2f(x + 0.28f, y -0.70f);
    glEnd();
    circle(x + 0.52, y - 0.78, 0.08);

    // Top Cabin
    glColor3f(1.0f, 0.8f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(x +0.32f, y -0.70f);
    glVertex2f(x +0.48f, y -0.70f);
    glVertex2f(x +0.48f, y -0.63f);
    glVertex2f(x +0.32f, y -0.63f);
    glEnd();



    // Periscope
    glColor3f(0.3, 0.3, 0.3);

    // Vertical part
    glBegin(GL_QUADS);
    glVertex2f(x + 0.40, y -0.63);
    glVertex2f(x + 0.42, y -0.63);
    glVertex2f(x + 0.42, y -0.54);
    glVertex2f(x + 0.40, y -0.54);
    glEnd();

    // turn
    glBegin(GL_QUADS);
    glVertex2f(x +0.40, y -0.53);
    glVertex2f(x +0.46, y -0.53);
    glVertex2f(x +0.46, y -0.55);
    glVertex2f(x +0.40, y -0.55);
    glEnd();

    // window border
    glColor3f(0.0f, 0.0f, 0.0f);
    circle(x +0.30, y -0.78, 0.026);
    circle(x +0.40, y -0.78, 0.026);
    circle(x +0.50, y -0.78, 0.026);
    // WINDOWS
    if(isNight)
        glColor3f(1.0f, 1.0f, 0.0f);   // yellow
    else
        glColor3f(0.0f, 0.6f, 1.0f);   // blue
    circle(x +0.30, y -0.78, 0.02);
    circle(x +0.40, y -0.78, 0.02);
    circle(x +0.50, y -0.78, 0.02);

}

void leftGround()
{
    //lower part
    glBegin(GL_POLYGON);
    if(!isNight)
        glColor3f(0.5, 0.29, 0);
    else
        glColor3f(0.2, 0.1, 0);
    glVertex2f(-0.32, 0.15);
    glVertex2f(-0.34, 0.10);
    glVertex2f(-0.35, 0.095);
    glVertex2f(-0.37, 0.09);
    glVertex2f(-0.4, 0.08);
    glVertex2f(-0.45, 0.085);
    glVertex2f(-0.5, 0.09);
    glVertex2f(-0.55, 0.08);
    glVertex2f(-0.6, 0.07);
    glVertex2f(-0.65, 0.06);
    glVertex2f(-0.7, 0.05);
    glVertex2f(-0.75, 0.06);
    glVertex2f(-0.8, 0.05);
    glVertex2f(-0.85, 0.055);
    glVertex2f(-0.9, 0.05);
    glVertex2f(-0.95, 0.055);
    glVertex2f(-1, 0.05);
    glVertex2f(-1, 0.15);
    glEnd();

    // upper part
    glBegin(GL_POLYGON);
    if(!isNight)
        glColor3f(0.2, 0.7, 0.2);
    else
        glColor3f(0.00, 0.15, 0.00);
    glVertex2f(-0.32, 0.15);
    glVertex2f(-0.35, 0.19);
    glVertex2f(-0.4, 0.2);
    glVertex2f(-0.45, 0.21);
    glVertex2f(-0.5, 0.22);
    glVertex2f(-0.55, 0.21);
    glVertex2f(-0.6, 0.22);
    glVertex2f(-0.65, 0.23);
    glVertex2f(-0.7, 0.24);
    glVertex2f(-0.75, 0.25);
    glVertex2f(-0.8, 0.24);
    glVertex2f(-0.85, 0.23);
    glVertex2f(-0.9, 0.22);
    glVertex2f(-0.95, 0.21);
    glVertex2f(-1, 0.25);
    glVertex2f(-1, 0.15);

    glEnd();

    circle(-1, 0.16, 0.03);
    circle(-0.95, 0.16, 0.03);
    circle(-0.9, 0.16, 0.03);
    circle(-0.85, 0.16, 0.03);
    circle(-0.8, 0.16, 0.03);
    circle(-0.75, 0.16, 0.03);
    circle(-0.7, 0.16, 0.03);
    circle(-0.65, 0.16, 0.03);
    circle(-0.6, 0.16, 0.03);
    circle(-0.55, 0.16, 0.03);
    circle(-0.5, 0.16, 0.03);
    circle(-0.45, 0.16, 0.03);
    circle(-0.4, 0.16, 0.03);
    circle(-0.35, 0.16, 0.03);
}

void cloud(float x, float y)
{
    if (isNight)
        return;
    else
        glColor3f(1, 1, 1);

    float r = 0.05;
    circle(x, y, r);
    circle(x+0.05, y+0.04, r);
    circle(x+0.10, y+0.02, r);
    circle(x+0.15, y, r);
    circle(x+0.10, y-0.04, r);
    circle(x+0.05, y-0.02, r);
}

void tree()
{
    if(!isNight)
        glColor3f(0.4, 0.2, 0.0);
    else
        glColor3f(0.2, 0.1, 0.0);
    glBegin(GL_POLYGON);
    glVertex2f(-0.7, 0.15);
    glVertex2f(-0.66, 0.15);
    glVertex2f(-0.66, 0.28);
    glVertex2f(-0.7, 0.28);
    glEnd();

    // Leaves
    if(!isNight)
        glColor3f(0.0, 0.6, 0.0);
    else
        glColor3f(0.0, 0.25, 0.0);

    circle(-0.68, 0.32, 0.07);
    circle(-0.73, 0.30, 0.06);
    circle(-0.63, 0.30, 0.06);
    circle(-0.68, 0.38, 0.06);
}

void flower ()
{
    glColor3f(1.0, 0.75, 0.8);
    circle(-0.4,0.5,0.01);
    circle(-0.41,0.51,0.01);
    circle(-0.415,0.50,0.01);
    glColor3f(0.9, 0.2, 0.6);

    circle(-0.6,0.55,0.01);
    circle(-0.585,0.55,0.01);
    circle(-0.59,0.54,0.01);
    glColor3f(1.0, 0.84, 0.0);
    circle(-0.5,0.6,0.01);
    circle(-0.485,0.6,0.01);
    circle(-0.49,0.59,0.01);

    glColor3f(0.5, 0.0, 1.0);
    circle(-0.60,0.4,0.01);
    circle(-0.585,0.4,0.01);
    circle(-0.59,0.39,0.01);
    glColor3f(0.8, 0.6, 1.0);
    circle(-0.38,0.42,0.01);
    circle(-0.365,0.42,0.01);
    circle(-0.37,0.41,0.01);

    glColor3f(1.0, 0.7, 0.0);
    circle(-0.52,0.43,0.01);
    circle(-0.505,0.43,0.01);
    circle(-0.51,0.42,0.01);
}

void bigTree()
{
    if(!isNight)
        glColor3f(0.4, 0.2, 0.0);
    else
        glColor3f(0.2, 0.1, 0.0);

    glBegin(GL_POLYGON);
    glVertex2f(-0.52, 0.15);
    glVertex2f(-0.46, 0.15);
    glVertex2f(-0.46, 0.38);
    glVertex2f(-0.52, 0.38);
    glEnd();

    // Big leaves
    if(!isNight)
        glColor3f(0.0, 0.55, 0.0);
    else
        glColor3f(0.0, 0.25, 0.0);

    circle(-0.49, 0.48, 0.11);
    circle(-0.58, 0.43, 0.09);
    circle(-0.40, 0.43, 0.09);
    circle(-0.49, 0.58, 0.09);
    circle(-0.55, 0.55, 0.08);
    circle(-0.43, 0.55, 0.08);

    flower();
}

void turbine()
{
    // Stand
    glColor3f(0.5, 0.5, 0.5);
    glBegin(GL_POLYGON);
    glVertex2f(-0.90, 0.15);
    glVertex2f(-0.88, 0.15);
    glVertex2f(-0.88, 0.40);
    glVertex2f(-0.90, 0.40);
    glEnd();

    // Center
    glColor3f(0.2, 0.2, 0.2);
    circle(-0.89, 0.42, 0.02);


    glPushMatrix();

    // move to center of turbine
    glTranslatef(-0.89, 0.42, 0);
    glRotatef(turbineAngle, 0, 0, 1);

    glColor3f(0.2, 0.2, 0.2);

    // TOP BLADE
    glBegin(GL_POLYGON);
    glVertex2f(0.0, 0.0);
    glVertex2f(0.01, 0.01);
    glVertex2f(0.02, 0.20);
    glVertex2f(-0.01, 0.18);
    glEnd();

    // LEFT BLADE
    glBegin(GL_POLYGON);
    glVertex2f(0.0, 0.0);
    glVertex2f(-0.01, 0.01);
    glVertex2f(-0.18, -0.10);
    glVertex2f(-0.15, -0.13);
    glEnd();

    // RIGHT BLADE
    glBegin(GL_POLYGON);
    glVertex2f(0.0, 0.0);
    glVertex2f(0.01, 0.0);
    glVertex2f(0.20, -0.08);
    glVertex2f(0.17, -0.14);
    glEnd();


    glPopMatrix();

}

void watertree(float x,float y)
{
    if(!isNight)
        glColor3f(0.0, 0.3, 0.0);
    else
        glColor3f(0.0, 0.1, 0.0);
    circle(-0.96,-0.98,0.035);
    circle(-0.93,-0.98,0.035);
    circle(-0.96,-0.94,0.035);
    circle(-0.93,-0.94,0.035);
    circle(-0.96,-0.90,0.035);
    circle(-0.93,-0.90,0.035);
    circle(-0.957,-0.86,0.034);
    circle(-0.937,-0.86,0.034);
    circle(-0.957,-0.82,0.034);
    circle(-0.937,-0.82,0.034);
    circle(-0.955,-0.78,0.033);
    circle(-0.935,-0.78,0.033);
    circle(-0.952,-0.74,0.029);
    circle(-0.932,-0.74,0.029);
    circle(-0.952,-0.70,0.027);
    circle(-0.931,-0.70,0.027);
    circle(-0.950,-0.66,0.027);
    circle(-0.928,-0.66,0.027);
    circle(-0.945,-0.62,0.027);
    circle(-0.925,-0.62,0.027);
    circle(-0.935,-0.58,0.027);
    circle(-0.935,-0.54,0.02);
    //2nd
    if(!isNight)
        glColor3f(0.0, 0.3, 0.0);
    else
        glColor3f(0.0, 0.1, 0.0);
    circle(-0.82,-0.98,0.035);
    circle(-0.78,-0.98,0.035);
    circle(-0.817,-0.94,0.035);
    circle(-0.787,-0.94,0.035);
    circle(-0.816,-0.90,0.035);
    circle(-0.787,-0.90,0.035);
    circle(-0.82,-0.86,0.034);
    circle(-0.78,-0.86,0.034);
    circle(-0.816,-0.82,0.033);
    circle(-0.78,-0.82,0.033);
    circle(-0.815,-0.78,0.031);
    circle(-0.78,-0.78,0.032);
    circle(-0.810,-0.74,0.03);
    circle(-0.778,-0.74,0.03);
    circle(-.809,-0.69,0.028);
    circle(-.78,-0.69,0.028);
    circle(-.809,-0.65,0.028);
    circle(-.78,-0.65,0.028);
    circle(-0.80,-0.62,0.028);
    circle(-0.80,-0.60,0.020);
    //last
    if(!isNight)
        glColor3f(0.0, 0.3, 0.0);
    else
        glColor3f(0.0, 0.1, 0.0);
    circle(0.96,-0.98,0.035);
    circle(0.93,-0.98,0.035);
    circle(0.96,-0.94,0.035);
    circle(0.93,-0.94,0.035);
    circle(0.96,-0.90,0.035);
    circle(0.93,-0.90,0.035);
    circle(0.957,-0.86,0.034);
    circle(0.937,-0.86,0.034);
    circle(0.957,-0.82,0.034);
    circle(0.937,-0.82,0.034);
    circle(0.955,-0.78,0.033);
    circle(0.935,-0.78,0.033);
    circle(0.952,-0.74,0.029);
    circle(0.932,-0.74,0.029);
    circle(0.952,-0.70,0.027);
    circle(0.931,-0.70,0.027);
    circle(0.950,-0.66,0.027);
    circle(0.928,-0.66,0.027);
    circle(0.945,-0.62,0.027);
    circle(0.925,-0.62,0.027);
    circle(0.935,-0.58,0.027);
    circle(0.935,-0.54,0.02);
    //2nd last
    if(!isNight)
        glColor3f(0.0, 0.3, 0.0);
    else
        glColor3f(0.0, 0.1, 0.0);
    circle(0.82,-0.98,0.035);
    circle(0.78,-0.98,0.035);
    circle(0.817,-0.94,0.035);
    circle(0.787,-0.94,0.035);
    circle(0.816,-0.90,0.035);
    circle(0.787,-0.90,0.035);
    circle(0.82,-0.86,0.034);
    circle(0.78,-0.86,0.034);
    circle(0.816,-0.82,0.033);
    circle(0.78,-0.82,0.033);
    circle(0.815,-0.78,0.031);
    circle(0.78,-0.78,0.032);
    circle(0.810,-0.74,0.03);
    circle(0.778,-0.74,0.03);
    circle(.809,-0.69,0.028);
    circle(.78,-0.69,0.028);
    circle(.809,-0.65,0.028);
    circle(.78,-0.65,0.028);
    circle(0.80,-0.62,0.028);
    circle(0.80,-0.60,0.020);
    //3rd last
    if(!isNight)
        glColor3f(0.0, 0.3, 0.0);
    else
        glColor3f(0.0, 0.1, 0.0);
    circle(0.58,-0.98,0.025);
    circle(0.56,-0.98,0.025);
    circle(0.589,-0.95,0.025);
    circle(0.558,-0.95,0.025);
    circle(0.589,-0.92,0.025);
    circle(0.558,-0.92,0.025);
    circle(0.589,-0.89,0.024);
    circle(0.558,-0.89,0.024);
    circle(0.581,-0.89,0.024);
    circle(0.599,-0.86,0.023);
    circle(0.558,-0.86,0.023);
    circle(0.57,-0.83,0.029);
    circle(0.575,-0.81,0.025);
    circle(0.576,-0.78,0.023);
    circle(0.578,-0.75,0.02);
}

void leftBottomStone(float x, float y)
{
    // Middle
    /*
        glBegin(GL_POLYGON);
        glColor3f(0.45, 0.45, 0.45);
        glVertex2f(x-0.88, y-0.98);
        glVertex2f(x-0.83, y-0.89);
        glVertex2f(x-0.73, y-0.75);
        glVertex2f(x-0.65, y-0.65);
        glVertex2f(x-0.60, y-0.68);
        glVertex2f(x-0.57, y-0.70);
        glVertex2f(x-0.50, y-0.78);
        glVertex2f(x-0.3, y-1.00);

        glEnd();


        glBegin(GL_POLYGON);
        glColor3f(0.35, 0.35, 0.35);

        glVertex2f(x-1.00, y-0.98);
        glVertex2f(x-0.97, y-0.89);
        glVertex2f(x-0.88, y-0.75);
        glVertex2f(x-0.79, y-0.79);
        glVertex2f(x-0.68, y-0.89);
        glVertex2f(x-0.59, y-0.94);
        glVertex2f(x-0.52, y-1.00);
        glVertex2f(x-1.00, y-1.00);glEnd();





        glBegin(GL_POLYGON);
        glColor3f(0.30, 0.30, 0.30);

        glVertex2f(x-0.62, y-0.92);
        glVertex2f(x-0.52, y-0.80);
        glVertex2f(x-0.40, y-0.78);
        glVertex2f(x-0.30, y-0.86);
        glVertex2f(x-0.28, y-1.00);
        glVertex2f(x-0.58, y-1.00);

        glEnd();
        */

    glBegin(GL_POLYGON);

    if(!isNight)
        glColor3f(0.45, 0.45, 0.45);
    else
        glColor3f(0.2, 0.2, 0.2);
    glVertex2f(x-0.66, y-0.74);
    glVertex2f(x-0.62, y-0.67);
    glVertex2f(x-0.55, y-0.56);
    glVertex2f(x-0.49, y-0.49);
    glVertex2f(x-0.45, y-0.51);
    glVertex2f(x-0.43, y-0.52);
    glVertex2f(x-0.38, y-0.58);
    glVertex2f(x-0.22, y-0.75);

    glEnd();


    glBegin(GL_POLYGON);

    if(!isNight)
        glColor3f(0.35, 0.35, 0.35);
    else
        glColor3f(0.15, 0.15, 0.15);
    glVertex2f(x-0.75, y-0.74);
    glVertex2f(x-0.73, y-0.67);
    glVertex2f(x-0.66, y-0.56);
    glVertex2f(x-0.59, y-0.59);
    glVertex2f(x-0.51, y-0.67);
    glVertex2f(x-0.44, y-0.71);
    glVertex2f(x-0.39, y-0.75);
    glVertex2f(x-0.75, y-0.75);

    glEnd();


    glBegin(GL_POLYGON);
    if(!isNight)
        glColor3f(0.30, 0.30, 0.30);
    else
        glColor3f(0.1, 0.1, 0.1);

    glVertex2f(x-0.47, y-0.69);
    glVertex2f(x-0.39, y-0.60);
    glVertex2f(x-0.30, y-0.58);
    glVertex2f(x-0.22, y-0.65);
    glVertex2f(x-0.21, y-0.75);
    glVertex2f(x-0.44, y-0.75);

    glEnd();
}

void smallStarFish()
{
    // Very small starfish (lower position)
    glColor3f(1.0f, 0.25f, 0.0f);

    // Top arm
    glBegin(GL_TRIANGLES);
    glVertex2f(0.78, -0.84);
    glVertex2f(0.79, -0.80);
    glVertex2f(0.80, -0.84);
    glEnd();

    // Right arm
    glBegin(GL_TRIANGLES);
    glVertex2f(0.80, -0.84);
    glVertex2f(0.83, -0.85);
    glVertex2f(0.80, -0.87);
    glEnd();

    // Bottom-right arm
    glBegin(GL_TRIANGLES);
    glVertex2f(0.80, -0.87);
    glVertex2f(0.81, -0.90);
    glVertex2f(0.79, -0.88);
    glEnd();

    // Bottom-left arm
    glBegin(GL_TRIANGLES);
    glVertex2f(0.79, -0.88);
    glVertex2f(0.76, -0.90);
    glVertex2f(0.78, -0.87);
    glEnd();

    // Left arm
    glBegin(GL_TRIANGLES);
    glVertex2f(0.78, -0.87);
    glVertex2f(0.75, -0.85);
    glVertex2f(0.78, -0.84);
    glEnd();

    // Center
    glBegin(GL_POLYGON);
    glVertex2f(0.78, -0.84);
    glVertex2f(0.80, -0.84);
    glVertex2f(0.80, -0.87);
    glVertex2f(0.79, -0.88);
    glVertex2f(0.78, -0.87);
    glEnd();
}

void birds(float x, float y)
{
    glPushMatrix();

    // Move and scale birds
    glTranslatef(birdX, 0.0, 0.0);
    glTranslatef(x, y, 0.0);
    glScalef(birdScale, birdScale, 1.0);

    glColor3f(0, 0, 0);
    glLineWidth(2);


    glBegin(GL_LINES);

    // left wing
    glVertex2f(0.03, 0.00);
    glVertex2f(0.00, wingOffset);

    // right wing
    glVertex2f(0.03, 0.00);
    glVertex2f(0.06, wingOffset);

    glEnd();



    glBegin(GL_LINES);

    // left wing
    glVertex2f(0.13, 0.05);
    glVertex2f(0.10, 0.05 + wingOffset);

    // right wing
    glVertex2f(0.13, 0.05);
    glVertex2f(0.16, 0.05 + wingOffset);

    glEnd();



    glBegin(GL_LINES);

    // left wing
    glVertex2f(-0.07, 0.03);
    glVertex2f(-0.10, 0.03 + wingOffset);

    // right wing
    glVertex2f(-0.07, 0.03);
    glVertex2f(-0.04, 0.03 + wingOffset);

    glEnd();
    glPopMatrix();
}

void bubbles(float x)
{
    glColor4f(1.0, 1.0, 1.0, 0.6);

    // Bubble 1
    circle(x, bubbleY1, 0.015);

    // Bubble 2
    circle(x + 0.03, bubbleY2, 0.02);

    // Bubble 3
    circle(x - 0.02, bubbleY3, 0.012);
}

void darkNight()
{
    glBegin(GL_POLYGON);
    glColor4f(0,0,0,0.6);
    glVertex2f(-1, 0.18);
    glVertex2f(1, 0.18);
    glVertex2f(1, -1);
    glVertex2f(-1, -1);
    glEnd();
}

void bg()
{
    if(isNight)
        glColor3f(0.0, 0.0, 0.0);
    else
        glColor3f(0.4, 0.8, 1.0);
    // Sky
    glBegin(GL_QUADS);
    glVertex2f(-1.0, -1.0);
    glVertex2f( 1.0, -1.0);
    glVertex2f( 1.0,  1.0);
    glVertex2f(-1.0,  1.0);
    glEnd();


    glColor3f(0.0, 0.0, 0.5);

    // Ocean
    glBegin(GL_QUADS);
    glVertex2f(-1.0, 0.15);
    glVertex2f( 1.0, 0.15);
    glVertex2f(1.0, -1.0);
    glVertex2f(-1.0, -1.0);
    glEnd();

    // light blue
    if(isNight)
        glColor3f(0.0, 0.0, 0.0);
    else
        glColor3f(0.4, 0.8, 1.0);
    circle(0.864, 0.24, 0.1);
    circle(0.66, 0.23, 0.1);
    circle(0.46, 0.24, 0.1);
    circle(0.23, 0.23, 0.1);
    circle(-0.036, 0.23, 0.1);
    circle(-0.27, 0.24, 0.1);

    sun();

    // dark blue
    glColor3f(0.0, 0.0, 0.5);
    circle(0.97, 0.07, 0.1);
    circle(0.77, 0.06, 0.1);
    circle(0.55, 0.06, 0.1);
    circle(0.35, 0.07, 0.1);
    circle(0.1, 0.08, 0.1);
    circle(-0.16, 0.07, 0.1);

    cargoShip(shipX, 0.13);

    glColor4f(0.0, 0.0, 0.5, 0.5);
    circle(0.35, 0.07, 0.1);
    circle(0.1, 0.08, 0.1);

    if(isNight)
        darkNight();
}

// background scenario 2
void drawBackground2()
{
    // Sky
    glColor3f(0.40f, 0.60f, 0.95f);
    glBegin(GL_QUADS);
    glVertex2f(0, 250);
    glVertex2f(800, 250);
    glVertex2f(800, 600);
    glVertex2f(0, 600);
    glEnd();

    // Sea
    glColor3f(0.00f, 0.00f, 0.60f);
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(800, 0);
    glVertex2f(800, 350);
    glVertex2f(0, 350);
    glEnd();
}
void drawSun2(float x, float y)
{
    // sun body
    glColor3f(1.0, 0.9, 0.0);
    glBegin(GL_POLYGON);
    for(int i = 0; i < 100; i++)
    {
        float angle = 2 * 3.1416 * i / 100;
        glVertex2f(x + cos(angle) * 22,   // 40 থেকে 22
                   y + sin(angle) * 22);
    }
    glEnd();

    // rays
    glLineWidth(2);
    glColor3f(1.0, 0.8, 0.0);
    glBegin(GL_LINES);

    glVertex2f(x, y + 30);   // 50 থেকে 30
    glVertex2f(x, y + 50);   // 80 থেকে 50

    glVertex2f(x, y - 30);
    glVertex2f(x, y - 50);

    glVertex2f(x - 30, y);
    glVertex2f(x - 50, y);

    glVertex2f(x + 30, y);
    glVertex2f(x + 50, y);

    glVertex2f(x + 20, y + 20);  // 35 থেকে 20
    glVertex2f(x + 38, y + 38);  // 60 থেকে 38

    glVertex2f(x - 20, y + 20);
    glVertex2f(x - 38, y + 38);

    glVertex2f(x + 20, y - 20);
    glVertex2f(x + 38, y - 38);

    glVertex2f(x - 20, y - 20);
    glVertex2f(x - 38, y - 38);

    glEnd();
}
float cloudA = 100;
float cloudB = 400;
float cloudC = 650;



float rainY[200];
float rainX[200];
bool heavyRain = false;

void initRain()
{
    for(int i=0; i<200; i++)
    {
        rainX[i] = rand() % 1000;
        rainY[i] = rand() % 700;
    }
}
void drawCloud(float x, float y)
{
    glColor3f(0.8, 0.8, 0.8);

    glBegin(GL_POLYGON);
    for(int i=0; i<100; i++)
    {
        float angle = 2 * 3.1416 * i / 100;
        glVertex2f(x + cos(angle)*35, y + sin(angle)*25);
    }
    glEnd();

    glBegin(GL_POLYGON);
    for(int i=0; i<100; i++)
    {
        float angle = 2 * 3.1416 * i / 100;
        glVertex2f(x+40 + cos(angle)*40, y+10 + sin(angle)*30);
    }
    glEnd();

    glBegin(GL_POLYGON);
    for(int i=0; i<100; i++)
    {
        float angle = 2 * 3.1416 * i / 100;
        glVertex2f(x+80 + cos(angle)*35, y + sin(angle)*25);
    }
    glEnd();
}
void drawRain()
{
    glColor3f(0.6, 0.8, 1.0);

    glBegin(GL_LINES);

    for(int i=0; i<200; i++)
    {
        glVertex2f(rainX[i], rainY[i]);
        glVertex2f(rainX[i]-5, rainY[i]-15);
    }

    glEnd();
}
void drawPlane(float x, float y)
{
    // front window
    glColor3f(0.76, 0.9, 0.97);
    ellipse(x + 46, y + 16.5, 30, 16.5);

    // front bottom ellipse
    glColor3f(1, 1, 1);
    ellipse(x + 39.5, y + 10, 39.5, 10);

    // tail circle
    glColor3f(1, 1, 1);
    ellipse(x + 250.5, y + 25, 12.5, 8);

    // Main body
    glColor3f(1, 1, 1);
    glBegin(GL_POLYGON);
    glVertex2f(x + 42,  y);
    glVertex2f(x + 42, y + 33);
    glVertex2f(x + 250.5, y + 33);
    glVertex2f(x + 253, y + 17);
    glVertex2f(x + 193, y);
    glEnd();

    // Tail wing
    glColor3f(0.0, 0.0, 0.25);
    glBegin(GL_POLYGON);
    glVertex2f(x + 200, y + 33);
    glVertex2f(x + 224, y + 48);
    glVertex2f(x + 256, y + 91);
    glVertex2f(x + 268, y + 91);
    glVertex2f(x + 253, y + 32.5);
    glEnd();

    // Tail white stripe
    glColor3f(1, 1, 1);
    glBegin(GL_POLYGON);
    glVertex2f(x + 241, y + 41);
    glVertex2f(x + 257, y + 85);
    glVertex2f(x + 266.5, y + 85);
    glVertex2f(x + 255, y + 41);
    glEnd();

    // Tail wing backward
    glColor3f(0.16, 0, 0.297);
    glBegin(GL_POLYGON);
    glVertex2f(x + 234, y + 21);
    glVertex2f(x + 234, y + 27);
    glVertex2f(x + 282, y + 26);
    glVertex2f(x + 282, y + 22);
    glEnd();
    circle(233, 24.5, 4);
    circle(283, 24.5, 3);

    // main body blue stripe
    glBegin(GL_POLYGON);
    glVertex2f(x + 8, y + 4);
    glVertex2f(x + 9, y + 3.5);
    glVertex2f(x + 11, y + 3);
    glVertex2f(x + 13, y + 2.5);
    glVertex2f(x + 18, y + 1.5);
    glVertex2f(x + 25, y + 0.8);
    glVertex2f(x + 33, y + 0);
    glVertex2f(x + 193, y);
    glVertex2f(x + 207, y + 4);
    glEnd();

    // Wing engine
    glColor3f(0,0,0);
    ellipse(x + 99.25, y, 3.25, 6);
    glColor3f(0.16, 0, 0.297);
    ellipse(x + 99.25, y, 2.25, 5);

    glColor3f(0,0,0);
    ellipse(x + 120.23, y, 3.25, 5);
    glColor3f(0.16, 0, 0.297);
    ellipse(x + 120.23, y, 2.25, 4);

    glBegin(GL_POLYGON);
    glColor3f(0.8, 0.8, 0.8);
    glVertex2f(x + 100, y + 6);
    glVertex2f(x + 100, y - 6);
    glVertex2f(x + 120, y - 5);
    glVertex2f(x + 120, y + 5);
    glEnd();
    glBegin(GL_LINE_LOOP);
    glColor3f(0, 0, 0);
    glVertex2f(x + 100, y + 6);
    glVertex2f(x + 100, y - 6);
    glVertex2f(x + 120, y - 5);
    glVertex2f(x + 120, y + 5);
    glEnd();

    // side wing
    glColor3f(0.8, 0.8, 0.8);
    glBegin(GL_POLYGON);
    glVertex2f(x + 85, y + 14);
    glVertex2f(x + 85, y + 9.5);
    glVertex2f(x + 105, y + 2.5);
    glVertex2f(x + 211, y + 11);
    glVertex2f(x + 211, y + 14);
    glEnd();
    glColor3f(0, 0, 0);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x + 85, y + 14);
    glVertex2f(x + 85, y + 9.5);
    glVertex2f(x + 105, y + 2.5);
    glVertex2f(x + 211, y + 11);
    glVertex2f(x + 211, y + 14);
    glEnd();

    // door
    glColor3f(0.8, 0.8, 0.8);
    glBegin(GL_POLYGON);
    glVertex2f(x + 50, y + 8);
    glVertex2f(x + 50, y + 28);
    glVertex2f(x + 60, y + 28);
    glVertex2f(x + 60, y + 8);
    glEnd();
    glColor3f(0, 0, 0);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x + 50, y + 8);
    glVertex2f(x + 50, y + 28);
    glVertex2f(x + 60, y + 28);
    glVertex2f(x + 60, y + 8);
    glEnd();

    ellipse(x + 53, y + 18, 3, 1);

    // windows
    for(int i = 0; i < 9; i++)
    {
        float wx = x + 72 + i * 16;

        glColor3f(0, 0, 0);
        circle(wx, y + 22, 4);

        glColor3f(0.76, 0.9, 0.97);
        circle(wx, y + 22, 3);
    }

}
void drawStone2(float x, float y)
{
    // Middle stone
    glBegin(GL_POLYGON);
    glColor3f(0.45, 0.45, 0.45);
    glVertex2f(x,        y);
    glVertex2f(x + 5,    y + 10);
    glVertex2f(x + 15,   y + 25);
    glVertex2f(x + 25,   y + 35);
    glVertex2f(x + 30,   y + 32);
    glVertex2f(x + 35,   y + 30);
    glVertex2f(x + 42,   y + 22);
    glVertex2f(x + 60,   y);
    glEnd();

    // Left stone
    glBegin(GL_POLYGON);
    glColor3f(0.35, 0.35, 0.35);
    glVertex2f(x,        y);
    glVertex2f(x + 3,    y + 10);
    glVertex2f(x + 12,   y + 25);
    glVertex2f(x + 21,   y + 22);
    glVertex2f(x + 30,   y + 13);
    glVertex2f(x + 38,   y + 7);
    glVertex2f(x + 45,   y);
    glEnd();

    // Right stone
    glBegin(GL_POLYGON);
    glColor3f(0.30, 0.30, 0.30);
    glVertex2f(x + 28,   y + 8);
    glVertex2f(x + 38,   y + 22);
    glVertex2f(x + 52,   y + 27);
    glVertex2f(x + 65,   y + 18);
    glVertex2f(x + 67,   y);
    glVertex2f(x + 44,   y);
    glEnd();
}
void drawWaterTree2(float x, float y)
{
    glColor3f(0.0, 0.3, 0.0);
    // bottom circles (wide)
    circle(x,      y,       15);
    circle(x + 18, y,       15);
    circle(x,      y + 22,  15);
    circle(x + 18, y + 22,  15);
    circle(x,      y + 44,  15);
    circle(x + 18, y + 44,  15);
    // middle circles (getting smaller)
    circle(x + 2,  y + 66,  12);
    circle(x + 16, y + 66,  12);
    circle(x + 2,  y + 88,  12);
    circle(x + 16, y + 88,  12);
    circle(x + 4,  y + 88, 12);
    circle(x + 14, y + 90, 12);
    circle(x + 6,  y + 92, 12);
    circle(x + 14, y + 95, 11);
    // top circles (smallest)
    circle(x + 8,  y + 100, 10);
    circle(x + 14, y + 103, 10);
    circle(x + 9,  y + 104, 6);
    circle(x + 9,  y + 106, 5);
}
void drawWaterTree3(float x, float y)
{
    glColor3f(0.0, 0.3, 0.0);
    // bottom circles (wide)
    circle(x,      y,       12);
    circle(x + 11, y,       12);
    circle(x,      y + 14,  12);
    circle(x + 11, y + 14,  12);
    circle(x,      y + 28,  12);
    circle(x + 11, y + 28,  12);
    // middle circles
    circle(x + 2,  y + 42,  10);
    circle(x + 9,  y + 42,  10);
    circle(x + 2,  y + 56,  10);
    circle(x + 9,  y + 56,  10);
    circle(x + 3,  y + 70,  8);
    circle(x + 8,  y + 70,  8);
    // top circles (smallest)
    circle(x + 5,  y + 83,  7);
    circle(x + 5,  y + 95,  6);
    circle(x + 5,  y + 106, 5);
}

void drawCruiseShip(float x, float y)
{
    // top chimnis
    for(int i = 0; i < 3; i++)
    {
        float cx = x + 72 + i * 50;

        // yellow
        glColor3f(1, 1, 0);
        glBegin(GL_POLYGON);
        glVertex2f(cx, y + 60);
        glVertex2f(cx, y + 83);
        glVertex2f(cx + 11, y + 83);
        glVertex2f(cx + 11, y + 60);
        glEnd();
        // black
        glColor3f(0, 0, 0);
        glBegin(GL_POLYGON);
        glVertex2f(cx, y + 77);
        glVertex2f(cx, y + 83);
        glVertex2f(cx + 11, y + 83);
        glVertex2f(cx + 11, y + 77);
        glEnd();
    }

    // 1st floor
    glColor3f(0.969, 0.883, 0.863);
    glBegin(GL_POLYGON);
    glVertex2f(x + 18, y + 9);
    glVertex2f(x + 27.5, y + 26);
    glVertex2f(x + 275, y + 26);
    glVertex2f(x + 287, y + 9);
    glEnd();
    // border
    glColor3f(0, 0, 0);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x + 18, y + 9);
    glVertex2f(x + 27.5, y + 26);
    glVertex2f(x + 275, y + 26);
    glVertex2f(x + 287, y + 9);
    glEnd();

    // windows
    for(int i = 0; i < 12; i++)
    {
        float wx = x + 33 + i * 16;
        glBegin(GL_POLYGON);
        glColor3f(0.758, 0.902, 0.969);
        glVertex2f(wx, y + 15);
        glVertex2f(wx, y + 21);
        glVertex2f(wx + 6, y + 21);
        glVertex2f(wx + 6, y + 15);
        glEnd();

        // border
        glBegin(GL_LINE_LOOP);
        glColor3f(0, 0, 0);
        glVertex2f(wx, y + 15);
        glVertex2f(wx, y + 21);
        glVertex2f(wx + 6, y + 21);
        glVertex2f(wx + 6, y + 15);
        glEnd();
    }

    // 2nd floor
    glColor3f(0.969, 0.883, 0.863);
    glBegin(GL_POLYGON);
    glVertex2f(x + 30, y + 26);
    glVertex2f(x + 38.5, y + 43);
    glVertex2f(x + 250, y + 43);
    glVertex2f(x + 276, y + 26);
    glEnd();
    // border
    glColor3f(0, 0, 0);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x + 30, y + 26);
    glVertex2f(x + 38.5, y + 43);
    glVertex2f(x + 250, y + 43);
    glVertex2f(x + 276, y + 26);
    glEnd();

    // windows
    for(int i = 0; i < 11; i++)
    {
        float wx = x + 44 + i * 16;
        glBegin(GL_POLYGON);
        glColor3f(0.758, 0.902, 0.969);
        glVertex2f(wx, y + 32);
        glVertex2f(wx, y + 38);
        glVertex2f(wx + 6, y + 38);
        glVertex2f(wx + 6, y + 32);
        glEnd();

        // border
        glBegin(GL_LINE_LOOP);
        glColor3f(0, 0, 0);
        glVertex2f(wx, y + 32);
        glVertex2f(wx, y + 38);
        glVertex2f(wx + 6, y + 38);
        glVertex2f(wx + 6, y + 32);
        glEnd();
    }

    // 3rd floor
    glColor3f(0.969, 0.883, 0.863);
    glBegin(GL_POLYGON);
    glVertex2f(x + 40, y + 43);
    glVertex2f(x + 47.5, y + 60);
    glVertex2f(x + 228, y + 60);
    glVertex2f(x + 250, y + 43);
    glEnd();
    // border
    glColor3f(0, 0, 0);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x + 40, y + 43);
    glVertex2f(x + 47.5, y + 60);
    glVertex2f(x + 228, y + 60);
    glVertex2f(x + 250, y + 43);
    glEnd();

    // windows
    for(int i = 0; i < 10; i++)
    {
        float wx = x + 52 + i * 16;
        glBegin(GL_POLYGON);
        glColor3f(0.758, 0.902, 0.969);
        glVertex2f(wx, y + 48);
        glVertex2f(wx, y + 54);
        glVertex2f(wx + 6, y + 54);
        glVertex2f(wx + 6, y + 48);
        glEnd();

        // border
        glBegin(GL_LINE_LOOP);
        glColor3f(0, 0, 0);
        glVertex2f(wx, y + 48);
        glVertex2f(wx, y + 54);
        glVertex2f(wx + 6, y + 54);
        glVertex2f(wx + 6, y + 48);
        glEnd();
    }

    // deck windows
    glColor3f(0.297, 0.773, 0.992);
    glBegin(GL_POLYGON);
    glVertex2f(x + 205, y + 57);
    glVertex2f(x + 211.5, y + 47);
    glVertex2f(x + 245, y + 47);
    glVertex2f(x + 231.8, y + 57);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(x + 214.5, y + 40);
    glVertex2f(x + 221, y + 30);
    glVertex2f(x + 270, y + 30);
    glVertex2f(x + 254.5, y + 40);
    glEnd();

    // hull top
    glColor3f(0.0156, 0.0, 0.297);
    glBegin(GL_POLYGON);
    glVertex2f(x + 205, y + 9);
    glVertex2f(x + 222.5, y + 22.5);
    glVertex2f(x + 328, y + 32);
    glVertex2f(x + 304, y + 9);
    glEnd();

    // hull
    glBegin(GL_POLYGON);
    glVertex2f(x, y + 19);
    glVertex2f(x + 4, y);
    glVertex2f(x + 304, y);
    glVertex2f(x + 304, y + 19);
    glEnd();

    // motor
    glColor3f(0, 0, 0);
    circle(x + 2, y + 1, 5);

    // hull bottom red stripe
    glColor3f(0.969, 0, 0);
    glBegin(GL_POLYGON);
    glVertex2f(x + 4, y);
    glVertex2f(x + 4, y + 6);
    glVertex2f(x + 304, y + 6);
    glVertex2f(x + 304, y);
    glEnd();

    float ty = y;
    // tires
    for(int i = 0; i < 12; i++)
    {
        float tx = x + 18 + i * 24;

        glColor3f(0, 0, 0);
        circle(tx, ty + 14, 4);
        glColor3f(1, 1, 1);
        circle(tx, ty + 14, 2);

        if (i > 7)
        {
            ty += 3;
        }
    }

}
void jellyFish2(float x, float y, float wave)
{
    glColor4f(1.0, 0.5, 0.9, 0.7);
    glBegin(GL_POLYGON);
    for(int i = 0; i <= 100; i++)
    {
        float angle = 3.1416 * i / 100;
        glVertex2f(x + 30 * cos(angle), y + 25 * sin(angle));
    }
    glVertex2f(x + 30, y);
    glVertex2f(x - 30, y);
    glEnd();

    glColor4f(1.0, 0.8, 1.0, 0.5);
    ellipse(x, y + 5, 18, 12);

    glColor3f(1.0, 0.7, 1.0);
    for(float i = -20; i <= 20; i += 10)
    {
        glBegin(GL_LINE_STRIP);
        for(int j = 0; j < 20; j++)
        {
            float ty = y - (j * 4);
            float tx = x + i + sin(j * 0.6 + wave) * 4;
            glVertex2f(tx, ty);
        }
        glEnd();
    }
}

void drawFrontPage()
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 1000, 0, 700);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glClear(GL_COLOR_BUFFER_BIT);

    // Background — গাঢ় নীল
    glColor3f(0.0, 0.05, 0.2);
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(1000, 0);
    glVertex2f(1000, 700);
    glVertex2f(0, 700);
    glEnd();


    glColor3f(0.0, 0.0, 0.5);
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(1000, 0);
    glVertex2f(1000, 200);
    glVertex2f(0, 200);
    glEnd();

    // Title
    glColor3f(0.0, 0.8, 1.0);
    glRasterPos2f(280, 620);
    const char* title = "----OCEAN TALES----";
    for(int i = 0; title[i] != '\0'; i++)
        glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, title[i]);

    // subtitle
    glColor3f(1.0, 1.0, 0.5);
    glRasterPos2f(380, 580);
    const char* sub = "Interactive OpenGL Project";
    for(int i = 0; sub[i] != '\0'; i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, sub[i]);

    // divider line
    glColor3f(0.0, 0.6, 0.8);
    glLineWidth(2);
    glBegin(GL_LINES);
    glVertex2f(50, 555);
    glVertex2f(950, 555);
    glEnd();


    glColor3f(0.3, 1.0, 0.3);
    glRasterPos2f(50, 525);
    const char* s1 = "[ SCENARIO 1 - Press '1' ]";
    for(int i = 0; s1[i] != '\0'; i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, s1[i]);

    // scenario 1 controls list
    glColor3f(1.0, 1.0, 1.0);
    const char* s1controls[] =
    {
        "  N       - Day to Night (Sun moves up)",
        "  D       - Night to Day (Reset to daytime)",
        "  A       - Move Cargo Ship Left",
        "  S       - Move Cargo Ship Right",
        "  B       - Start Bird Flying Animation",
        "  Shift+B - Reset Birds",
        "  Scroll Up   - Turbine Speed Increase",
        "  Scroll Down - Turbine Speed Decrease",
        "  Left Click (water) - Teleport Submarine",
    };

    int y1 = 500;
    for(int i = 0; i < 9; i++)
    {
        glRasterPos2f(50, y1);
        for(int j = 0; s1controls[i][j] != '\0'; j++)
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, s1controls[i][j]);
        y1 -= 22;
    }

    // divider
    glColor3f(0.0, 0.6, 0.8);
    glBegin(GL_LINES);
    glVertex2f(500, 555);
    glVertex2f(500, 270);
    glEnd();


    glColor3f(1.0, 0.5, 0.1);
    glRasterPos2f(530, 525);
    const char* s2 = "[ SCENARIO 2 - Press '2' ]";
    for(int i = 0; s2[i] != '\0'; i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, s2[i]);

    glColor3f(1.0, 1.0, 1.0);
    const char* s2controls[] =
    {
        "  Arrow Up    - Pull Net Up",
        "  Arrow Down  - Lower Net into Water",
        "  Arrow Left  - Move Fishing Boat Left",
        "  Arrow Right - Move Fishing Boat Right",
        "  R           - Release Caught Fish",
        "  Space       - Stop / Start Cruise Ship",
        "  Shift+R     - Toggle Rain Mode ON",
        "  N           - Toggle Rain Mode OFF",
        "  Left Click  - Heavy Rain ON",
        "  Right Click - Heavy Rain OFF",
    };

    int y2 = 500;
    for(int i = 0; i < 10; i++)
    {
        glRasterPos2f(530, y2);
        for(int j = 0; s2controls[i][j] != '\0'; j++)
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, s2controls[i][j]);
        y2 -= 22;
    }

    // divider line
    glColor3f(0.0, 0.6, 0.8);
    glBegin(GL_LINES);
    glVertex2f(50, 270);
    glVertex2f(950, 270);
    glEnd();

    // switch scenario note
    glColor3f(0.8, 0.8, 0.8);
    glRasterPos2f(50, 245);
    const char* note1 = "  '1' - Switch to Scenario 1 anytime";
    for(int i = 0; note1[i] != '\0'; i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, note1[i]);

    glRasterPos2f(50, 223);
    const char* note2 = "  '2' - Switch to Scenario 2 anytime";
    for(int i = 0; note2[i] != '\0'; i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, note2[i]);

    // start button area
    glColor3f(0.0, 0.5, 0.0);
    glBegin(GL_QUADS);
    glVertex2f(350, 50);
    glVertex2f(650, 50);
    glVertex2f(650, 100);
    glVertex2f(350, 100);
    glEnd();

    glColor3f(0.3, 1.0, 0.3);
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);
    glVertex2f(350, 50);
    glVertex2f(650, 50);
    glVertex2f(650, 100);
    glVertex2f(350, 100);
    glEnd();

    glColor3f(1.0, 1.0, 1.0);
    glRasterPos2f(390, 70);
    const char* startMsg = "Press ENTER to Start  |  '1' or '2' to Jump";
    for(int i = 0; startMsg[i] != '\0'; i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, startMsg[i]);

    glFlush();
}
void update1(int value)
{
    timer1Running = true;
    // fish 1 (right direction)
    fish1_1X -= 0.005;
    if(fish1_1X < -1.2)
        fish1_1X = 1.4;

    // fish 2 (left direction)
    fish1_2X += 0.01;
    if(fish1_2X > 1.2)
        fish1_2X = -1.4;


    // movement

    turbineAngle += turbineSpeed;
    if(turbineAngle > 360)
        turbineAngle -= 360;


    // bubbles move upward
    bubbleY1 += 0.01;
    bubbleY2 += 0.008;
    bubbleY3 += 0.012;

    // reset when reaching top of water
    if(bubbleY1 > 0.1) bubbleY1 = -1.0;
    if(bubbleY2 > 0.1) bubbleY2 = -1.0;
    if(bubbleY3 > 0.1) bubbleY3 = -1.0;


    // Submarine path movement

    if(subState == 0) // move upper-left
    {
        subX -= 0.002;
        subY += 0.001;

        if(subX < -0.95) // reached left limit
            subState = 1;
    }
    else if(subState == 1) // move down
    {
        subY -= 0.002;

        if(subY < -0.2)
            subState = 2;
    }
    else if(subState == 2) // move right
    {
        subX += 0.003;

        if(subX > 0.8)
            subState = 0;
    }

    if(sunMoving && !isNight)
    {
        sunY += 0.004;
        sunX -= 0.0015;

        // little curved
        sunX -= 0.0005 * sin(sunY * 10);

        if(sunY > 1.2)
        {
            isNight = true;
            sunMoving = false;
        }
    }

    // Cloud 1 movement
    cloud1X += 0.002;
    if(cloud1X > 1.2)
        cloud1X = -1.3;

    // Cloud 2 movement
    cloud2X += 0.002;
    if(cloud2X > 1.2)
        cloud2X = -1.3;

    // Cloud 3 movement
    cloud3X += 0.002;
    if(cloud3X > 1.2)
        cloud3X = -1.3;


    if(birdAnimating)
    {
        // Birds move to the right
        birdX += 0.0005;

        // Birds become smaller
        birdScale -= 0.002;

        // Wing flapping
        if(wingUp)
            wingOffset += 0.003;
        else
            wingOffset -= 0.003;

        if(wingOffset >= 0.03)
            wingUp = false;

        if(wingOffset <= -0.03)
            wingUp = true;

        // Stop when birds become invisible
        if(birdScale <= 0.02)
        {
            birdAnimating = false;
        }
    }
    jellyY -= 0.0008;      // slowly going downward

    jellyWave += 0.03;     // wave movement

    if(jellyY < -0.85)
    {
        jellyY = 0.05;     // restart from upper water
    }

    glutPostRedisplay();
    glutTimerFunc(30, update1, 0);
}

void update2(int value)
{
    timer2Running = true;
    // calculate net center
    float netX = boatX + 157;
    float netY = 345 + 35 - netOffsetY;

    // fish1 right to left
    if (!fish1Caught)
    {
        fish1X -= 1;
        if (fish1X < -100) fish1X = 850;

        if (fabs(fish1X - netX) < 30 && fabs(fish1Y - netY) < 30)
            fish1Caught = true;
    }
    else
    {
        fish1X = netX;
        fish1Y = netY;
    }

    // fish2 left to right
    if (!fish2Caught)
    {
        fish2X += 1.5;
        if (fish2X > 900) fish2X = -100;

        if (fabs(fish2X - netX) < 30 && fabs(fish2Y - netY) < 30)
            fish2Caught = true;
    }
    else
    {
        fish2X = netX;
        fish2Y = netY;
    }

    // fish3 left to right
    if (!fish3Caught)
    {
        fish3X += 0.8;
        if (fish3X > 900) fish3X = -100;

        if (fabs(fish3X - netX) < 30 && fabs(fish3Y - netY) < 30)
            fish3Caught = true;
    }
    else
    {
        fish3X = netX;
        fish3Y = netY;
    }

    // fish4 left to right
    if (!fish4Caught)
    {
        fish4X += 1.2;
        if (fish4X > 900)
            fish4X = -100;

        if (fabs(fish4X - netX) < 40 && fabs(fish4Y - netY) < 40)
            fish4Caught = true;
    }
    else
    {
        fish4X = netX;
        fish4Y = netY;
    }

    // fish5 right to left
    if (!fish5Caught)
    {
        fish5X -= 0.7;
        if (fish5X < -100) fish5X = 850;

        if (fabs(fish5X - netX) < 40 && fabs(fish5Y - netY) < 40)
            fish5Caught = true;
    }
    else
    {
        fish5X = netX;
        fish5Y = netY;
    }

// fish6 left to right
    if(!fish6Caught)
    {
        fish6X += 0.9f;
        if(fish6X > 900) fish6X = -100;
    }

// fish7 right to left
    if(!fish7Caught)
    {
        fish7X -= 0.6f;
        if(fish7X < -100) fish7X = 900;
    }


    // move plane only while it is visible
    if(planeX >-1500)
    {
        planeX -= 1.4;
    }




    // cloud movement
    cloudA += 0.4;
    cloudB += 0.3;
    cloudC += 0.5;

    if(cloudA > 900)
        cloudA = -80;

    if(cloudB > 900)
        cloudB = -80;

    if(cloudC > 900)
        cloudC = -80;

    if(rainMode)
    {
        rainOffset -= 5;

        if(rainOffset < -20)
            rainOffset = 0;
    }

    if (cruiseShipMoving)
    {
        cruiseShipX += 0.8f;
        if (cruiseShipX > 1100)
            cruiseShipX = -400;
    }

    if(rainMode)
    {
        jelly2X += jelly2DX;
        jelly2Y += jelly2DY;
        jelly2Wave += 0.03;
        if(jelly2X > 770) jelly2DX = -0.5f;
        if(jelly2X < 30)  jelly2DX =  0.5f;
        if(jelly2Y > 320) jelly2DY = -0.4f;
        if(jelly2Y < 10)  jelly2DY =  0.4f;

        jelly3X += jelly3DX;
        jelly3Y += jelly3DY;
        jelly3Wave += 0.03;
        if(jelly3X > 770) jelly3DX = -0.4f;
        if(jelly3X < 30)  jelly3DX =  0.4f;
        if(jelly3Y > 320) jelly3DY = -0.5f;
        if(jelly3Y < 10)  jelly3DY =  0.5f;
    }


    glutPostRedisplay();
    glutTimerFunc(30, update2, 0);
}

void updateRain(int value)
{
    for(int i=0; i<200; i++)
    {
        if(heavyRain)
            rainY[i] -= 20;
        else
            rainY[i] -= 8;

        if(rainY[i] < 0)
        {
            rainY[i] = 700;
            rainX[i] = rand() % 1000;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, updateRain, 0);
}

void keyboard(unsigned char key, int x, int y)
{

    if(currentScreen == 0)
    {
        if(key == 13) // ENTER key
        {
            currentScreen = 1;
            scenario = 1;
            return;
        }
        if(key == '1')
        {
            currentScreen = 1;
            scenario = 1;
            return;
        }
        if(key == '2')
        {
            currentScreen = 2;
            scenario = 2;
            return;
        }
        return;
    }




    if (scenario == 1)
    {
        if(key == 'n' || key == 'N')
        {
            if(!sunMoving && !isNight)
            {
                // night
                sunX = 0.78;
                sunY = 0.18;
                sunMoving = true;
            }
        }

        if(key == 'd' || key == 'D')
        {
            // reset to day
            isNight = false;
            sunMoving = false;
            sunX = 0.78;
            sunY = 0.18;
        }

        switch(key)
        {
        case 's':   // move right
            shipX += 0.01;
            break;

        case 'a':   // move left
            shipX -= 0.01;
            break;

        case 'b':
            birdAnimating = true;
            break;

        case 'B':
            // Reset birds to original state
            birdAnimating = false;
            birdX = 0.0;
            birdY = 0.7;
            birdScale = 1.0;
            wingOffset = 0.02;
            wingUp = true;
            break;
        }

        // scenario control
        if(key == '1')
        {
            scenario = 1;
        }

        if(key == '2')
        {
            scenario = 2;
        }

        glutPostRedisplay();
    }

    else if (scenario == 2)
    {
        switch(key)
        {
        case 'r':
            // drops a little bellow so that it does not get caught again
            if (fish1Caught)
            {
                fish1Caught = false;
                fish1Y -= 50;
            }

            if (fish2Caught)
            {
                fish2Caught = false;
                fish2Y -= 50;
            }

            if (fish3Caught)
            {
                fish3Caught = false;
                fish3Y -= 50;
            }

            if (fish4Caught)
            {
                fish4Caught = false;
                fish4Y -= 50;
            }

            if (fish5Caught)
            {
                fish5Caught = false;
                fish5Y -= 50;
            }
        case ' ':
            cruiseShipMoving = !cruiseShipMoving;
            break;
            break;
        }

        if(key == 'r' || key == 'R')
        {
            rainMode = true;
        }

        if(key == 'n' || key == 'N')
        {
            rainMode = false;
        }

        glutPostRedisplay();
    }

    if(key == '1')
    {
        scenario = 1;
        currentScreen = 1;
        if(!timer1Running)
            glutTimerFunc(30, update1, 0);
    }

    if(key == '2')
    {
        scenario = 2;
        currentScreen = 2;
        if(!timer2Running)
            glutTimerFunc(30, update2, 0);
    }

    if(key == 27)
    {
        currentScreen = 0;
    }
    glutPostRedisplay();
}

void specialKeyboard(int key, int x, int y)
{
    switch(key)
    {
    // Through the net
    case GLUT_KEY_DOWN:
        netOffsetY += 5.0f;
        if(netOffsetY > netMaxY)
            netOffsetY = netMaxY;
        break;

    // Pull the net up
    case GLUT_KEY_UP:
        netOffsetY -= 5.0f;
        if(netOffsetY < netMinY)
            netOffsetY = netMinY;
        break;

    // Move ship to left
    case GLUT_KEY_LEFT:
        boatX -= 10.0f;
        if(boatX < -220)
            boatX = 810;
        break;

    // move ship to right
    case GLUT_KEY_RIGHT:
        boatX += 10.0f;
        if(boatX > 800)
            boatX = 810;
        break;
    }

    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y)
{
    if(scenario == 1)
    {
        if(button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
        {
            float glX = (x / 500.0f) - 1.0f;
            float glY = 1.0f - (y / 350.0f);

            if(glY < 0.15f)
            {
                subX = glX - 0.4f;
                subY = glY + 0.1f;
                subState = 2;
            }
        }


        if(button == 3 && state == GLUT_DOWN)
        {
            turbineSpeed += 1.0f;
            if(turbineSpeed > 20.0f)
                turbineSpeed = 20.0f;
        }


        if(button == 4 && state == GLUT_DOWN)
        {
            turbineSpeed -= 1.0f;
            if(turbineSpeed < 0.0f)
                turbineSpeed = 0.0f;
        }
    }

    if(scenario == 2)
    {
        if(button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
        {
            heavyRain = true;
        }

        if(button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN)
        {
            heavyRain = false;
        }
    }

    glutPostRedisplay();
}
void displayScenario1()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1,1,-1,1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    bg();

    leftGround();

    moon();

    cloud(cloud1X, 0.5);
    cloud(cloud2X, 0.7);
    cloud(cloud3X, 0.6);

    birds(0.0, 0.7);

    bigTree();
    tree();

    turbine();

    watertree(0.0,0.0);
    leftBottomStone(1.3, -0.25);
    smallStarFish();

    if(!isNight)
    {
        drawFish(-0.4 + fish1_1X, -0.2);
        drawFish(0.26 + fish1_2X, -0.6, 0.75, 0.75, 0.75);
    }

    bubbles(0.0);    // middle
    bubbles(0.6);    // right side
    bubbles(-0.2);

    //submarine(-0.8, 0.2);
    submarine(subX, subY);
    drawStars();

    if(isNight)
    {
        jellyFish(
            jellyX + sin(jellyWave) * 0.08,
            jellyY
        );
    }
    glFlush();
}

void displayScenario2()
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,800,0,600);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glClear(GL_COLOR_BUFFER_BIT);

    // draw bg
    drawBackground2();

    if(rainMode)
    {

        drawFish2(fish1X, fish1Y, fish1Scale);
        drawFish3(fish3X, fish3Y, fish3Scale, 0.6f, 0.8f, 0.2f);
        drawFish3(fish4X, fish4Y, fish4Scale, 0.5f, 0.6f, 0.8f);
    }
    else
    {
        drawFish2(fish1X, fish1Y, fish1Scale);
        drawFish3(fish2X, fish2Y, fish2Scale, 0.75f, 0.75f, 0.75f);
        drawFish3(fish3X, fish3Y, fish3Scale, 0.6f, 0.8f, 0.2f);
        drawFish3(fish4X, fish4Y, fish4Scale, 0.5f, 0.6f, 0.8f);
        drawFish2(fish5X, fish5Y, fish5Scale);
        drawFish3(fish6X, fish6Y, fish6Scale, 0.9f, 0.5f, 0.1f);
        drawFish2(fish7X, fish7Y, fish7Scale);
    }

    if(!rainMode)
    {
        drawShip2(boatX, boatY);
        drawSun2(700, 520);
        drawPlane(planeX, 500);

        // white clouds
        glColor3f(1, 1, 1);
        circle(cloudA,      510, 22);
        circle(cloudA+28,   525, 28);
        circle(cloudA+60,   510, 22);

        circle(cloudB,      540, 20);
        circle(cloudB+25,   555, 25);
        circle(cloudB+55,   540, 20);

        circle(cloudC,      518, 18);
        circle(cloudC+22,   530, 23);
        circle(cloudC+48,   510, 18);
    }
    if(rainMode)
    {
        drawRain();
        drawCloud(cloudA, 550);
        drawCloud(cloudB, 520);
        drawCloud(cloudC, 560);
    }

    if(!rainMode)
    {
        drawShip2(boatX,boatY);
    }

    // cruise ship
    if(rainMode)
    {
        drawCruiseShip(cruiseShipX, 350);
    }

    // draw sun only when not raining
    if(!rainMode)
    {
        drawSun2(700, 520);
    }

    // draw plane
    if(!rainMode)
    {
        drawPlane(planeX,500);
    }

    // underwater trees
    drawWaterTree2(50,  0);
    drawWaterTree2(200, 0);
    drawWaterTree2(620, 0);
    drawWaterTree2(750, 0);

    // underwater trees
    drawWaterTree3(350, 0);
    drawWaterTree3(450, 0);
    drawWaterTree3(550, 0);
    drawWaterTree3(750, 0);

    // underwater stones
    drawStone2(500, 0);
    drawStone2(150, 0);
    drawStone2(700, 0);
    drawStone2(50,  0);
    drawStone2(250, 0);
    drawStone2(600, 0);

    if(rainMode)
    {
        drawRain();
        drawCloud(cloudA, 550);
        drawCloud(cloudB, 520);
        drawCloud(cloudC, 560);
        jellyFish2(jelly2X + sin(jelly2Wave) * 8, jelly2Y, jelly2Wave);
        jellyFish2(jelly3X + sin(jelly3Wave) * 8, jelly3Y, jelly3Wave);
    }
    glFlush();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    if(currentScreen == 0)
    {
        drawFrontPage();
    }

    else if(currentScreen == 1)
    {
        displayScenario1();
    }
    else if(currentScreen == 2)
    {
        displayScenario2();
    }
    glFlush();
}

void init()
{
    glClearColor(1,1,1,1);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitWindowSize(1000,700);
    glutCreateWindow("ocean");

    glutSpecialFunc(specialKeyboard);
    glutKeyboardFunc(keyboard);

    init();
    glutDisplayFunc(display);

    if (scenario == 1)
        glutTimerFunc(30, update1, 0);
    else if (scenario == 2)
        glutTimerFunc(30, update2, 0);
    initRain();

    glutMouseFunc(mouse);

    glutTimerFunc(16, updateRain, 0);
    glutMainLoop();
    return 0;
}
