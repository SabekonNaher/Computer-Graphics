#include <windows.h>
#include <iostream>
#include <math.h>
#include <GL/gl.h>
#include <GL/glut.h>

using namespace std;
bool showDisplay1 = true;
bool redOn = false;
bool yellowOn = false;
bool greenOn = true;
float carX = 600.0f;
bool sirenToggle = true;   // start from right side
void drawWheel(float cx, float cy, float r)
{
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= 50; i++)
        {
            float a = i * 2.0f * 3.1416f / 50;
            glVertex2f(cx + cos(a) * r, cy + sin(a) * r);
        }
    glEnd();
}
void drawAmbulance(float x, float y)
{
    // ===== BODY (FRONT ON LEFT) =====
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_POLYGON);
        glVertex2f(x + 50, y - 20);   // rear bottom
        glVertex2f(x - 50, y - 20);   // front bottom
        glVertex2f(x - 50, y + 10);   // front slope
        glVertex2f(x - 20, y + 30);
        glVertex2f(x + 50, y + 30);   // rear top
        glEnd();
    // Siren
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(x -20, y + 30);   // front slope
    glVertex2f(x -5, y + 30);
    glVertex2f(x -5, y +35);
    glVertex2f(x -20, y + 35);   // rear top
    glEnd();
  if (sirenToggle)
    glColor3f(1.0f, 1.0f, 0.0f); // Pink when ON
else
    glColor3f(0.5f, 0.0f, 0.0f); // Dark red when OFF
    glBegin(GL_POLYGON);
    glVertex2f(x - 18, y + 35);  // bottom-left
    glVertex2f(x - 7,  y + 35);  // bottom-right
    glVertex2f(x - 10, y + 40);  // top-right
    glVertex2f(x - 15, y + 40);  // top-left
    glEnd();

    // ===== WHEELS =====
    glColor3f(0.0f, 0.0f, 0.0f);
    drawWheel(x - 25, y - 20, 10);   // front wheel
    drawWheel(x + 25, y - 20, 10);   // rear wheel

    // ===== WHEEL HUBS =====
    glColor3f(0.7f, 0.7f, 0.7f);
    drawWheel(x - 25, y - 20, 5);
    drawWheel(x + 25, y - 20, 5);

    // ===== RED CROSS =====
  glColor3f(1.0f, 0.0f, 0.0f);  // red color
  glBegin(GL_QUADS);
    glVertex2f(x - 10, y + 13);  // bottom-left
    glVertex2f(x + 10, y + 13);  // bottom-right
    glVertex2f(x + 10, y + 23);  // top-right
    glVertex2f(x - 10, y + 23);  // top-left
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(x - 5,  y + 8);   // bottom-left
    glVertex2f(x + 5,  y + 8);   // bottom-right
    glVertex2f(x + 5,  y + 28);  // top-right
    glVertex2f(x - 5,  y + 28);  // top-left
    glEnd();

// Red stripe
glColor3f(1.0f, 0.0f, 0.0f);
glBegin(GL_QUADS);
    glVertex2f(x - 50, y - 5);   // left
    glVertex2f(x + 50, y - 5);   // right
    glVertex2f(x + 50, y + 2);   // top-right
    glVertex2f(x - 50, y + 2);   // top-left
glEnd();

// Left side window
  glColor3f(0.6f, 0.9f, 1.0f);
    glBegin(GL_TRIANGLES);
        glVertex2f(x - 40, y + 8);
        glVertex2f(x - 20, y + 8);
        glVertex2f(x - 20, y + 24);

    glEnd();

    // Right side window
    glBegin(GL_QUADS);
        glVertex2f(x + 20, y + 7);
        glVertex2f(x + 40, y + 7);
        glVertex2f(x + 40, y + 22);
        glVertex2f(x + 20, y + 22);
    glEnd();
}

void updates(int value)
{
    // ===== TRAFFIC SIGNAL CONTROL =====
    if (greenOn)
    {
        carX -= 2.5f;     // normal speed
    }
    else if (yellowOn)
    {
        carX -= 1.0f;     // slow speed
    }
    else if (redOn)
    {
        carX -= 0.0f;     // stop
    }

    // Reset position
    if (carX < -150)
        carX = 800;

    // Siren blinking
    sirenToggle = !sirenToggle;

    glutPostRedisplay();
    glutTimerFunc(16, updates, 0);
}


void drawCloud(float x, float y)
{
    glColor3f(1.0f, 1.0f, 1.0f); // white cloud

    float r = 18;

    // Left puff
    glBegin(GL_POLYGON);
    for(int i = 0; i < 360; i++)
    {
        float a = i * 3.1416f / 180;
        glVertex2f(x - 20 + cos(a)*r, y + sin(a)*r);
    }
    glEnd();

    // Middle puff (bigger)
    glBegin(GL_POLYGON);
    for(int i = 0; i < 360; i++)
    {
        float a = i * 3.1416f / 180;
        glVertex2f(x + cos(a)*(r+5), y + 5 + sin(a)*(r+5));
    }
    glEnd();

    // Right puff
    glBegin(GL_POLYGON);
    for(int i = 0; i < 360; i++)
    {
        float a = i * 3.1416f / 180;
        glVertex2f(x + 20 + cos(a)*r, y + sin(a)*r);
    }
    glEnd();

    // Bottom base
    glBegin(GL_QUADS);
        glVertex2f(x - 40, y - 10);
        glVertex2f(x + 40, y - 10);
        glVertex2f(x + 40, y + 5);
        glVertex2f(x - 40, y + 5);
    glEnd();
}

float sunY = 200.0f;      // Start below the screen
float sunSpeed = 1.2f;   // Movement speed
bool sunStop = false;
bool isSunset = false;
bool isNight = false;
// Function to draw sun at top-left corner
void drawSun()
{

  if (isSunset || isNight) return;

    float centerX = 60;        // X position of sun
    float centerY = sunY;     // USE animated Y
    float radius = 25;
    int numSegments = 100;

    glColor3f(1.0f, 0.85f, 0.1f);
    //glColor3f(1.0f, 0.9f, 0.1f); // Bright yellow
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(centerX, centerY);  // center
        for (int i = 0; i <= numSegments; i++)
        {
            float angle = 2.0f * 3.1415926f * i / numSegments;
            float x = centerX + cos(angle) * radius;
            float y = centerY + sin(angle) * radius;
            glVertex2f(x, y);
        }
    glEnd();
}

void sunAnimation(int value)
{
    if (!sunStop)
    {
        sunY += sunSpeed;

        if (sunY >= 550)   // Final top position
        {
            sunY = 550;
            sunStop = true;   // Run only once
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, sunAnimation, 0); // ~60 FPS
}

void drawTree(float x, float y)
{
    // ---------- TRUNK ----------
    glColor3f(0.45f, 0.25f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(x - 4, y);
        glVertex2f(x + 4, y);
        glVertex2f(x + 4, y + 40);
        glVertex2f(x - 4, y + 40);
    glEnd();

    // ---------- CLOUD-LIKE LEAVES ----------
    //glColor3f(0.55f, 0.75f, 0.25f);  // leaf color

    float r = 20;   // radius of each puff
 if (isNight)
        glColor3f(0.35f, 0.5f, 0.15f);  // darker green at night
    else
        glColor3f(0.55f, 0.75f, 0.25f); // normal green for day
    // Left puff
    glBegin(GL_POLYGON);
    for(int i = 0; i < 360; i += 5)
    {
        float angle = i * 3.1416f / 180.0f;
        glVertex2f(x - 20 + cos(angle) * r, y + 50 + sin(angle) * r);
    }
    glEnd();

    // Center puff
    glBegin(GL_POLYGON);
    for(int i = 0; i < 360; i += 5)
    {
        float angle = i * 3.1416f / 180.0f;
        glVertex2f(x + cos(angle) * r, y + 60 + sin(angle) * r);
    }
    glEnd();

    // Right puff
    glBegin(GL_POLYGON);
    for(int i = 0; i < 360; i += 5)
    {
        float angle = i * 3.1416f / 180.0f;
        glVertex2f(x + 20 + cos(angle) * r, y + 50 + sin(angle) * r);
    }
    glEnd();
}


//================ STREET LAMP =================

void drawLamp(float x, float y)
{
    // ----- BASE -----
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
        glVertex2f(x - 10, y);
        glVertex2f(x + 10, y);
        glVertex2f(x + 10, y + 6);
        glVertex2f(x - 10, y + 6);
    glEnd();

    // ----- POLE -----
    glColor3f(0.45f, 0.45f, 0.45f);
    glBegin(GL_QUADS);
        glVertex2f(x - 3, y + 6);
        glVertex2f(x + 3, y + 6);
        glVertex2f(x + 3, y + 120);
        glVertex2f(x - 3, y + 120);
    glEnd();

    // ----- ARM -----
     glColor3f(0.45f, 0.45f, 0.45f);
    glBegin(GL_QUADS);
        glVertex2f(x,y + 114);
        glVertex2f(x + 30, y + 114);
        glVertex2f(x + 30, y + 108);
        glVertex2f(x,y + 108);
    glEnd();

// ----- ARM END

glColor3f(0.45f, 0.45f, 0.45f);
glBegin(GL_QUADS);
    glVertex2f(x + 25, y + 114);
    glVertex2f(x + 30, y + 114);
    glVertex2f(x + 30, y + 100);
    glVertex2f(x + 25, y + 100);
glEnd();

// ----- CIRCULAR LAMP HEAD (ATTACHED) -----
if (isNight)
    glColor3f(1.0f, 1.0f, 0.6f);   // glowing yellow (ON at night)
else
    glColor3f(1.0f, 1.0f, 1.0f);

float r  = 7;
float cx = (x + 25 + x + 30) / 2;  // center of arm
float cy = (y + 100) - r;          // touch arm bottom

glBegin(GL_POLYGON);
for(int i = 0; i < 360; i++)
{
    float angle = i * 3.1416f / 180.0f;
    glVertex2f(cx + cos(angle) * r,
               cy + sin(angle) * r);
}
glEnd();

}

//for rounded bushes

void drawCircle(float cx, float cy, float r)
{
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for(int i = 0; i <= 100; i++)
        {
            float angle = 2.0f * 3.1416f * i / 100;
            glVertex2f(cx + cos(angle) * r, cy + sin(angle) * r);
        }
    glEnd();
}
void drawFootpathBush(float x, float y)
{
    // Dark green base
    glColor3f(0.35f, 0.5f, 0.2f);
    drawCircle(x,     y,     12);
    drawCircle(x + 15, y + 4, 14);
    drawCircle(x + 30, y,     12);

    // Light green highlight
    glColor3f(0.55f, 0.7f, 0.3f);
    drawCircle(x + 10, y + 6, 8);
    drawCircle(x + 22, y + 6, 7);
}

float carX1 = 100;     // First car (left → right)
float carX2 = 800;   // Second car (right → left)
float carX3 = -100;
float speed1 = 2.2f; // Speed of first car
float speed2 = 2.5f;
float speed3= 1.7f;

// Draw filled circle (used for wheels, hubs, headlights)
void drawCircle(float cx, float cy, float r, int segments) {
    glBegin(GL_POLYGON);
    for(int i = 0; i < segments; i++) {
        float theta = 2.0f * 3.1415926f * i / segments;
        float x = r * cos(theta);
        float y = r * sin(theta);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}

// Draw car function
void drawCar(float x, float y, float r, float g, float b) {
       // ==== Car Body ====
   glColor3f(r, g, b); // blue body
    glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + 150, y);
        glVertex2f(x + 150, y + 25);
        glVertex2f(x, y + 25);
    glEnd();

      // blue body
    glBegin(GL_QUADS);
        glVertex2f(x, y+25);
        glVertex2f(x + 150, y+25);
        glVertex2f(x + 110, y + 55);
        glVertex2f(x+45, y + 55);
    glEnd();

    // ==== Windows ====
glColor3f(0.6f, 0.9f, 1.0f); // light blue
glBegin(GL_QUADS);
    glVertex2f(x + 40, y + 32);
    glVertex2f(x + 70, y + 32);
    glVertex2f(x + 70, y + 50);
    glVertex2f(x + 55, y + 50);
glEnd();

glColor3f(0.6f, 0.9f, 1.0f); // light blue
glBegin(GL_QUADS);
    glVertex2f(x + 75, y + 32);
    glVertex2f(x + 115, y + 32);
    glVertex2f(x + 105, y + 50);
    glVertex2f(x + 75, y + 50);
glEnd();

   // ==== Wheels ====
glColor3f(0.0f, 0.0f, 0.0f);
drawCircle(x + 35, y - 6, 12, 50);   // front wheel smaller
drawCircle(x + 115, y - 6, 12, 50);  // rear wheel smaller

// ==== Wheel Hubs ====
glColor3f(0.7f, 0.7f, 0.7f);
drawCircle(x + 35, y - 6, 5, 50);   // front hub
drawCircle(x + 115, y - 6, 5, 50);  // rear hub

// ==== Headlights ====
// Left headlight
glColor3f(1.0f, 0.0f, 0.0f); // yellow
glBegin(GL_QUADS);
    glVertex2f(x , y + 25);
    glVertex2f(x , y + 19);
    glVertex2f(x + 5, y + 19);
    glVertex2f(x+5 , y + 25);
glEnd();

// Right headlight
glColor3f(1.0f, 1.0f, 0.0f); // yellow
glBegin(GL_QUADS);
    glVertex2f(x + 150, y + 25);
    glVertex2f(x + 150, y + 19);
    glVertex2f(x + 145, y + 19);
    glVertex2f(x + 145, y + 25);
glEnd();

}
// Timer for animation
void update(int value) {
    //carX += speed;
    //if(carX > 800) carX = -150; // reset car
    carX1 += speed1; // left → right
    carX2 -= speed2;
    carX3 += speed3;// right → left

    if(carX1 > 800) carX1 = -150;
    if(carX2 < -150) carX2 = 800;
    if(carX1 < -150) carX3 = -300;


    glutPostRedisplay();
    glutTimerFunc(16, update, 0); // ~60 FPS
}
   // Stop after reaching top



void setWindowColorRandom(int on)
{
    if (isNight && on)
        glColor3f(1.0f, 0.9f, 0.5f);
    else
        glColor3f(0.3f, 0.5f, 0.7f);
}


void display1()
{
    glClear(GL_COLOR_BUFFER_BIT);

  if (isNight)
    {
        // Dark blue sky
        glColor3f(0.05f, 0.05f, 0.2f);
        glBegin(GL_QUADS);
            glVertex2f(0, 50);
            glVertex2f(800, 50);
            glVertex2f(800, 600);
            glVertex2f(0, 600);
        glEnd();
        // Moon
          glColor3f(1.0f, 1.0f, 0.9f);
          drawCircle(550, 530, 30);

        // Stars
        glPointSize(2.0f);
        glColor3f(1.0f, 1.0f, 1.0f);
        glBegin(GL_POINTS);
            glVertex2f(200, 550);
            glVertex2f(50, 500);
            glVertex2f(300, 520);
            glVertex2f(400, 510);
            glVertex2f(500, 560);
            glVertex2f(600, 530);
            glVertex2f(700, 570);
            glVertex2f(650, 480);
            glVertex2f(250, 570);
            glVertex2f(70, 570);
            glVertex2f(120, 570);
            glVertex2f(350, 480);
            glVertex2f(740, 580);
            glVertex2f(780, 520);

        glEnd();
    }

    // 🌇 SUNSET SKY
    else if (isSunset)
    {
        glColor3f(1.0f, 0.80f, 0.6f);
        glBegin(GL_QUADS);
            glVertex2f(0, 50);
            glVertex2f(800, 50);
            glVertex2f(800, 600);
            glVertex2f(0, 600);
        glEnd();
    }

    // ☀️ DAY SKY
    else
    {
        glColor3f(0.7f, 0.9f, 1.0f);
        glBegin(GL_QUADS);
            glVertex2f(0, 50);
            glVertex2f(800, 50);
            glVertex2f(800, 600);
            glVertex2f(0, 600);
        glEnd();
    }

    drawSun();

    // ================= BACKGROUND BELOW SKY =================
    glColor3f(0.85f, 0.93f, 1.00f);
    glBegin(GL_QUADS);
        glVertex2f(0, 0);
        glVertex2f(800, 0);
        glVertex2f(800, 100);
        glVertex2f(0, 100);
    glEnd();

glColor3f(0.6, 0.6, 0.6);//below footpath
    glBegin(GL_QUADS);
        glVertex2f(0, 0);
        glVertex2f(800,0);
        glVertex2f(800, 50);
        glVertex2f(0, 50);
    glEnd();

    // ================= ROAD =================
    glColor3f(0.2, 0.2, 0.2);
    glBegin(GL_QUADS);
        glVertex2f(0, 50);
        glVertex2f(800,50);
        glVertex2f(800, 200);
        glVertex2f(0, 200);
    glEnd();





    // ================= LANE MARKINGS =================
    glColor3f(1, 1, 1);
for(int i = 0; i < 600; i += 120)
{
    glBegin(GL_QUADS);
        glVertex2f(i+20, 115);
        glVertex2f(i+80, 115);
        glVertex2f(i+80, 135);
        glVertex2f(i+20, 135);
    glEnd();
}
 // zebra crossing

glColor3f(1.0f, 1.0f, 1.0f);   // White stripes
float x1 = 640;   // start more left
float x2 = 760;   // end more right
float y  = 60;

for (int i = 0; i < 6; i++) {
    glBegin(GL_QUADS);
        glVertex2f(x1, y);
        glVertex2f(x2, y);
        glVertex2f(x2, y + 20);
        glVertex2f(x1, y + 20);
    glEnd();
    y += 25;
}
    // ================= RED-WHITE DIVIDER =================
    for(int i = 0; i < 800; i += 50)
    {
        if(i % 100 == 0) glColor3f(1, 0, 0);
        else glColor3f(1, 1, 1);

        glBegin(GL_QUADS);
            glVertex2f(i, 200);
            glVertex2f(i+50, 200);
            glVertex2f(i+50, 220);
            glVertex2f(i, 220);
        glEnd();
    }

    // ================= FOOTPATH =================
    glColor3f(0.6, 0.6, 0.6);
    glBegin(GL_QUADS);
        glVertex2f(0, 220);
        glVertex2f(800, 220);
        glVertex2f(800, 260);
        glVertex2f(0, 260);
    glEnd();

    // ================= WALL =================
    glColor3f(0.7, 0.5, 0.3);
    glBegin(GL_QUADS);
        glVertex2f(0,260);
        glVertex2f(800,260);
        glVertex2f(800, 320);
        glVertex2f(0, 320);
    glEnd();

    // ================= WALL BRICK LINES =================
    glColor3f(0.4, 0.3, 0.2);
    for(int i = 0; i < 800; i += 100)
    {
        glBegin(GL_LINES);
            glVertex2f(i,260);
            glVertex2f(i,320);
        glEnd();
    }
// LEFT SMALL BACKGROUND BUILDING

  glColor3f(0.75, 0.75, 0.75);
  glBegin(GL_QUADS);
    glVertex2f(20, 320);
    glVertex2f(90, 320);
    glVertex2f(90, 440);
    glVertex2f(20, 440);
    glEnd();

// Right side face (slightly darker for 3D effect)
glColor3f(0.6f, 0.6f, 0.6f);  // slightly darker than front
glBegin(GL_QUADS);
    glVertex2f(90, 320);   // bottom-right of front
    glVertex2f(110, 320);  // bottom-right shifted for side
    glVertex2f(110, 410);  // top-right shifted for side
    glVertex2f(90, 440);   // top-right of front
glEnd();

// Windows
setWindowColorRandom(1);   // Glass color

for(int y = 340; y <= 400; y += 30)
{
    // Left window
    glBegin(GL_QUADS);
        glVertex2f(30, y);
        glVertex2f(45, y);
        glVertex2f(45, y + 20);
        glVertex2f(30, y + 20);
    glEnd();

    // Right window
    glBegin(GL_QUADS);
        glVertex2f(55, y);
        glVertex2f(70, y);
        glVertex2f(70, y + 20);
        glVertex2f(55, y + 20);
    glEnd();
}

//WHITE MID-RISE BUILDING
glColor3f(0.9, 0.9, 0.9);
glBegin(GL_QUADS);
    glVertex2f(100, 320);
    glVertex2f(190, 320);
    glVertex2f(190, 500);
    glVertex2f(100, 500);
glEnd();

// Right side face (slightly darker for 3D effect)
glColor3f(0.8f, 0.8f, 0.8f);
glBegin(GL_QUADS);
    glVertex2f(190, 320);  // bottom-right of front
    glVertex2f(210, 320);  // bottom-right shifted for side
    glVertex2f(210, 470);  // top-right shifted for side
    glVertex2f(190, 500);  // top-right of front
glEnd();

//windows
setWindowColorRandom(1);

for(int y = 350; y <= 470; y += 40)
{
    glBegin(GL_QUADS);
        glVertex2f(115, y);
        glVertex2f(140, y);
        glVertex2f(140, y+25);
        glVertex2f(115, y+25);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(150, y);
        glVertex2f(175, y);
        glVertex2f(175, y+25);
        glVertex2f(150, y+25);
    glEnd();
}
//buiding
glColor3f(0.82f, 0.7f, 0.55f);
glBegin(GL_QUADS);
    glVertex2f(210, 320);
    glVertex2f(220, 320);
    glVertex2f(220, 450);
    glVertex2f(210, 450);
glEnd();

//CLOCK TOWER

glColor3f(0.95, 0.85, 0.55);
glBegin(GL_QUADS);
    glVertex2f(220, 320);
    glVertex2f(270, 320);
    glVertex2f(270, 540);
    glVertex2f(220, 540);
glEnd();


glColor3f(1.0, 1.0, 1.0);   // White clock face
glBegin(GL_POLYGON);
for(int i = 0; i < 360; i++)
{
    glVertex2f(
        245 + 18 * cos(i * 3.1416 / 180),   // Center X
        500 + 18 * sin(i * 3.1416 / 180)    // Center Y
    );
}
glEnd();

glColor3f(0.0, 0.0, 0.0);   // clock Black border
glBegin(GL_LINE_LOOP);
for(int i = 0; i < 360; i++)
{
    glVertex2f(
        245 + 18 * cos(i * 3.1416 / 180),
        500 + 18 * sin(i * 3.1416 / 180)
    );
}
glEnd();

// Hour hand
glColor3f(0.0, 0.0, 0.0);
glBegin(GL_LINES);
    glVertex2f(245, 500);
    glVertex2f(245, 510);
glEnd();

// Minute hand
glBegin(GL_LINES);
    glVertex2f(245, 500);
    glVertex2f(255, 500);
glEnd();

// ================= CLOCK TOWER WINDOWS =================
 glColor3f(0.3, 0.5, 0.7);   // Window glass color

 glColor3f(0.3, 0.5, 0.7);   // Glass color
setWindowColorRandom(0);
glBegin(GL_QUADS);
    glVertex2f(232, 420);   // bottom-left
    glVertex2f(258, 420);   // bottom-right
    glVertex2f(258, 470);   // top-right
    glVertex2f(232, 470);   // top-left
glEnd();

setWindowColorRandom(1);
glBegin(GL_QUADS);
    glVertex2f(232, 350);   // bottom-left
    glVertex2f(258, 350);   // bottom-right
    glVertex2f(258, 410);   // top-right
    glVertex2f(232, 410);   // top-left
glEnd();

// 4th building
glColor3f(0.95f, 0.9f, 0.75f);
glBegin(GL_POLYGON);
    glVertex2f(272, 320);  // shifted on X-axis
    glVertex2f(330, 320);
    glVertex2f(330, 500);
    glVertex2f(272, 500);
glEnd();

glColor3f(0.85f, 0.8f, 0.65f);// darker shade
glBegin(GL_POLYGON);
    glVertex2f(330, 320); // front bottom-right
    glVertex2f(350, 320); // shifted bottom-right for side
    glVertex2f(350, 480); // shifted top-right for side
    glVertex2f(330, 500); // front top-right
glEnd();
// -------- WINDOWS (4th BUILDING | NO LOOP) --------
setWindowColorRandom(1);

// Row 1
glBegin(GL_QUADS);
    glVertex2f(282, 340);  glVertex2f(296, 340);
    glVertex2f(296, 358);  glVertex2f(282, 358);

    glVertex2f(305, 340);  glVertex2f(319, 340);
    glVertex2f(319, 358);  glVertex2f(305, 358);
glEnd();

setWindowColorRandom(0);
glBegin(GL_QUADS);
    glVertex2f(282, 375);  glVertex2f(296, 375);
    glVertex2f(296, 393);  glVertex2f(282, 393);

    glVertex2f(305, 375);  glVertex2f(319, 375);
    glVertex2f(319, 393);  glVertex2f(305, 393);
glEnd();

// Row 3
glBegin(GL_QUADS);
    glVertex2f(282, 410);  glVertex2f(296, 410);
    glVertex2f(296, 428);  glVertex2f(282, 428);

    glVertex2f(305, 410);  glVertex2f(319, 410);
    glVertex2f(319, 428);  glVertex2f(305, 428);
glEnd();

setWindowColorRandom(1);
glBegin(GL_QUADS);
    glVertex2f(282, 445);  glVertex2f(296, 445);
    glVertex2f(296, 463);  glVertex2f(282, 463);

    glVertex2f(305, 445);  glVertex2f(319, 445);
    glVertex2f(319, 463);  glVertex2f(305, 463);
glEnd();


//back building(diff structure)
glColor3f(0.4f, 0.6f, 0.9f);
glBegin(GL_QUADS);
    glVertex2f(350, 320);
    glVertex2f(450, 320);
    glVertex2f(450, 520);
    glVertex2f(350, 520);
glEnd();

glColor3f(0.4f, 0.6f, 0.9f);
glBegin(GL_QUADS);
    glVertex2f(330, 500);
    glVertex2f(330, 520);
    glVertex2f(350, 500);
    glVertex2f(350, 480);
glEnd();

//CENTRAL TALL GREY BUILDING
glColor3f(0.65, 0.65, 0.65);
glBegin(GL_QUADS);
    glVertex2f(370, 320);
    glVertex2f(450, 320);
    glVertex2f(450, 560);
    glVertex2f(370, 560);
glEnd();

glColor3f(0.55f, 0.65f, 0.75f);  // slightly darker than front
glBegin(GL_QUADS);
    glVertex2f(450, 320);  // bottom-right of front
    glVertex2f(460, 320);  // bottom-right shifted for side
    glVertex2f(460, 560);  // top-right shifted for side
    glVertex2f(450, 560);  // top-right of front
glEnd();

glColor3f(0.55f, 0.65f, 0.75f);  // slightly darker than front
glBegin(GL_QUADS);
    glVertex2f(460, 470);
    glVertex2f(480, 470);
    glVertex2f(480, 555);
    glVertex2f(460, 560);
glEnd();

glColor3f(0.4f, 0.4f, 0.4f);  // Light blue glass color

glBegin(GL_QUADS);

// Row 1
setWindowColorRandom(1);
glVertex2f(385, 520);  glVertex2f(410, 520);
glVertex2f(410, 540);  glVertex2f(385, 540);
setWindowColorRandom(1);
glVertex2f(420, 520);  glVertex2f(445, 520);

glVertex2f(445, 540);  glVertex2f(420, 540);

setWindowColorRandom(1);
glVertex2f(385, 480);  glVertex2f(410, 480);
glVertex2f(410, 500);  glVertex2f(385, 500);
setWindowColorRandom(0);
glVertex2f(420, 480);  glVertex2f(445, 480);
glVertex2f(445, 500);  glVertex2f(420, 500);

// Row 3
glVertex2f(385, 440);  glVertex2f(410, 440);
glVertex2f(410, 460);  glVertex2f(385, 460);

glVertex2f(420, 440);  glVertex2f(445, 440);
glVertex2f(445, 460);  glVertex2f(420, 460);

setWindowColorRandom(1);
glVertex2f(385, 400);  glVertex2f(410, 400);
glVertex2f(410, 420);  glVertex2f(385, 420);

glVertex2f(420, 400);  glVertex2f(445, 400);
glVertex2f(445, 420);  glVertex2f(420, 420);

glEnd();


//GLASS OFFICE BUILDING

glColor3f(0.6, 0.75, 0.85);
glBegin(GL_QUADS);
    glVertex2f(460, 320);
    glVertex2f(610, 320);
    glVertex2f(610, 470);
    glVertex2f(460, 470);
glEnd();

//glassline
glColor3f(1,1,1);
for(int x = 470; x <= 600; x += 20)
{
    glBegin(GL_LINES);
        glVertex2f(x, 320);
        glVertex2f(x, 470);
    glEnd();
}

for(int y = 350; y <= 450; y += 30)
{
    glBegin(GL_LINES);
        glVertex2f(460, y);
        glVertex2f(610, y);
    glEnd();
}

//purple building

glColor3f(0.9f, 0.8f, 0.95f);
glBegin(GL_QUADS);
    glVertex2f(610, 320);  // bottom-left
    glVertex2f(630, 320);  // bottom-right
    glVertex2f(630, 510);  // top-right
    glVertex2f(610, 510);  // top-left
glEnd();

glColor3f(0.9f, 0.8f, 0.95f);
glBegin(GL_QUADS);
    glVertex2f(630, 485);
    glVertex2f(650, 485);
    glVertex2f(650, 510);
    glVertex2f(630, 510);
glEnd();


//RIGHT CLASSIC YELLOW BUILDING
glColor3f(0.95, 0.85, 0.6);
glBegin(GL_QUADS);
    glVertex2f(630, 320);
    glVertex2f(770, 320);
    glVertex2f(770, 485);
    glVertex2f(630, 485);
glEnd();
// -------- WINDOWS (RIGHT YELLOW BUILDING)
glColor3f(0.35f, 0.55f, 0.45f);

// ===== Row 1 =====
glBegin(GL_QUADS);
    glVertex2f(650, 340);  glVertex2f(670, 340);
    glVertex2f(670, 360);  glVertex2f(650, 360);

    glVertex2f(690, 340);  glVertex2f(710, 340);
    glVertex2f(710, 360);  glVertex2f(690, 360);

    glVertex2f(730, 340);  glVertex2f(750, 340);
    glVertex2f(750, 360);  glVertex2f(730, 360);
glEnd();

// ===== Row 2 =====
glBegin(GL_QUADS);
    glVertex2f(650, 380);  glVertex2f(670, 380);
    glVertex2f(670, 400);  glVertex2f(650, 400);

    glVertex2f(690, 380);  glVertex2f(710, 380);
    glVertex2f(710, 400);  glVertex2f(690, 400);

    glVertex2f(730, 380);  glVertex2f(750, 380);
    glVertex2f(750, 400);  glVertex2f(730, 400);
glEnd();

// ===== Row 3 =====
glBegin(GL_QUADS);
    glVertex2f(650, 420);  glVertex2f(670, 420);
    glVertex2f(670, 440);  glVertex2f(650, 440);

    glVertex2f(690, 420);  glVertex2f(710, 420);
    glVertex2f(710, 440);  glVertex2f(690, 440);

    glVertex2f(730, 420);  glVertex2f(750, 420);
    glVertex2f(750, 440);  glVertex2f(730, 440);
glEnd();

// side building of classic yellow
glColor3f(0.85f, 0.75f, 0.55f);
glBegin(GL_QUADS);
    glVertex2f(770, 320);
    glVertex2f(810, 320);
    glVertex2f(810, 460);
    glVertex2f(770, 485);
glEnd();

//trafic signal

// -------- TRAFFIC SIGNAL POLE --------
glColor3f(0.2f, 0.2f, 0.2f);
glBegin(GL_QUADS);
    glVertex2f(705, 220);   // bottom on footpath
    glVertex2f(710, 220);
    glVertex2f(710, 280);   // reduced height
    glVertex2f(705, 280);
glEnd();

// -------- SIGNAL BOX (LOWER & SMALLER) --------
glColor3f(0.1f, 0.1f, 0.1f);
glBegin(GL_QUADS);
    glVertex2f(695, 280);
    glVertex2f(720, 280);
    glVertex2f(720, 330);
    glVertex2f(695, 330);
glEnd();

// -------- RED LIGHT --------
glColor3f(1.0f, 0.0f, 0.0f);
float cx = 707, cy = 315, r = 5;
glColor3f(redOn ? 1.0f : 0.3f, 0.0f, 0.0f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 360; i++) {
        float a = i * 3.1416f / 180;
        glVertex2f(cx + r * cos(a), cy + r * sin(a));
    }
glEnd();

// -------- YELLOW LIGHT --------
glColor3f(1.0f, 1.0f, 0.0f);
cy = 300;
glColor3f(yellowOn ? 1.0f : 0.3f, yellowOn ? 1.0f : 0.3f, 0.0f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 360; i++) {
        float a = i * 3.1416f / 180;
        glVertex2f(cx + r * cos(a), cy + r * sin(a));
    }
glEnd();

// -------- GREEN LIGHT --------
glColor3f(0.0f, 1.0f, 0.0f);
cy = 285;
glColor3f(0.0f, greenOn ? 1.0f : 0.3f, 0.0f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 360; i++) {
        float a = i * 3.1416f / 180;
        glVertex2f(cx + r * cos(a), cy + r * sin(a));
    }
glEnd();

//tree
drawTree(760,320);
drawTree(354, 320);
drawTree(30, 320);

//lamp
drawLamp(300, 220);
drawLamp(520, 220);
drawLamp(100, 220);

// cloud icon
if (!isNight)
{
    drawCloud(150, 530);
    drawCloud(550, 500);
    drawCloud(700, 545);
    drawCloud(320, 555);
}

//footpath bush
drawFootpathBush(10, 05);
drawFootpathBush(40, 05);
drawFootpathBush(80, 05);
drawFootpathBush(130, 05);
drawFootpathBush(55, 20);
drawFootpathBush(105, 20);
drawFootpathBush(180, 5);
drawFootpathBush(230, 5);
drawFootpathBush(200, 20);
drawFootpathBush(280, 5);
drawFootpathBush(330, 5);
drawFootpathBush(240, 20);
drawFootpathBush(380, 5);
drawFootpathBush(430, 5);
drawFootpathBush(400, 20);
drawFootpathBush(440, 20);
drawFootpathBush(470, 5);
drawFootpathBush(520, 5);
drawFootpathBush(515, 20);
drawFootpathBush(570, 5);
drawFootpathBush(620, 5);
drawFootpathBush(595, 20);
drawFootpathBush(670, 5);
drawFootpathBush(720, 5);
drawFootpathBush(695, 20);
drawFootpathBush(770, 5);
drawFootpathBush(820, 5);
drawFootpathBush(785, 20);


//car
  drawCar(carX1, 80, 0.0f, 0.5f, 1.0f);   // blue car
  drawCar(carX2, 180, 1.0f, 1.0f, 0.0f);  // red car (opposite)
  drawCar(carX3, 90, 0.5f, 0.0f, 0.0f);
  drawAmbulance(carX,180);
  glutSwapBuffers();
  glFlush();

}
float waterOffset = 0.0f; // global

void drawWater()
{
     // Top color (far horizon)
    if (isNight)
       glColor3f(0.15f, 0.25f, 0.55f);
    else if (isSunset)
        glColor3f(0.4f, 0.6f, 0.8f);
    else
        glColor3f(0.3f, 0.7f, 0.9f);
    // Base water rectangle
    glBegin(GL_QUADS);
        glVertex2f(0, 0);
        glVertex2f(800, 0);
        glVertex2f(800, 220);
        glVertex2f(0, 220);
    glEnd();

    // Flowing waves
    if (!isNight)
        glColor3f(0.4f, 0.7f, 1.0f);   // lighter waves
    else
        glColor3f(0.2f, 0.4f, 0.6f);   // darker waves at night

    glLineWidth(1.5f);
    glBegin(GL_LINES);
    for(float y = 10; y <= 210; y += 15)
    {
        float wave = sin((y + waterOffset)/10.0f) * 20; // wave movement
        glVertex2f(0 + wave, y);
        glVertex2f(800 + wave, y);
    }
    glEnd();


  }
void drawBridge() {
    // --------- Bridge Deck ---------
    glColor3f(0.5f, 0.5f, 0.5f); // grey deck
    glBegin(GL_QUADS);
        glVertex2f(0, 330);  // left bottom (was 250)
        glVertex2f(800, 330);  // right bottom (was 250)
        glVertex2f(800, 350);  // right top (was 270)
        glVertex2f(0, 350);  // left top (was 270)
    glEnd();

    // --------- Bridge Pylons ---------
    glColor3f(0.4f, 0.4f, 0.4f); // darker grey pylons

    // Left Pylon

    glBegin(GL_QUADS);
        glVertex2f(250, 180); // bottom left (was 270)
        glVertex2f(280, 180); // bottom right
        glVertex2f(280, 330); // top right (was 400)
        glVertex2f(250, 330); // top left
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(250, 350); // bottom left (was 270)
        glVertex2f(260, 350); // bottom right
        glVertex2f(260, 450); // top right (was 400)
        glVertex2f(250, 450); // top left
    glEnd();

    // Right Pylon

    glBegin(GL_QUADS);
        glVertex2f(530, 180); // bottom left
        glVertex2f(560, 180); // bottom right
        glVertex2f(560, 330); // top right
        glVertex2f(530, 330); // top left
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(530, 350); // bottom left
        glVertex2f(540, 350); // bottom right
        glVertex2f(540, 450); // top right
        glVertex2f(530, 450); // top left
    glEnd();

    // --------- Suspension Cables ---------
    glColor3f(0.0f, 0.0f, 0.0f); // black cables
    glLineWidth(1.0f);

    // Left pylon cables
    glBegin(GL_LINES);
    for(int i = 0; i <= 8; i++) {
        float x = 100 + i * (150.0/8); // interpolate across left half of deck
        glVertex2f(250, 450); // top of left pylon (was 400)
        glVertex2f(x, 350);   // deck point (was 270)
    }
    glEnd();

    // Right pylon cables
    glBegin(GL_LINES);
    for(int i = 0; i <= 8; i++) {
        float x = 550 + i * (150.0/8); // interpolate across right half of deck
        glVertex2f(540, 450); // top of right pylon
        glVertex2f(x, 350);   // deck point
    }
    glEnd();
}

float car11X = 0.0f;
float car21X = 400.0f;
float car11Speed = 0.8f;
float car21Speed = 0.6f;
void drawACircle(float cx, float cy, float r, int num_segments) {
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= num_segments; i++) {
        float theta = 2.0f * 3.14159f * float(i) / float(num_segments);
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}
void drawCarSmall(float x, float y, float r, float g, float b) {
    // ==== Car Body ====
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + 105, y);
        glVertex2f(x + 105, y + 18);
        glVertex2f(x, y + 18);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(x, y + 18);
        glVertex2f(x + 105, y + 18);
        glVertex2f(x + 77, y + 38);
        glVertex2f(x + 31, y + 38);
    glEnd();

    // ==== Windows ====
    glColor3f(0.6f, 0.9f, 1.0f);
    glBegin(GL_QUADS);
        glVertex2f(x + 28, y + 22);
        glVertex2f(x + 49, y + 22);
        glVertex2f(x + 49, y + 35);
        glVertex2f(x + 39, y + 35);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(x + 53, y + 22);
        glVertex2f(x + 81, y + 22);
        glVertex2f(x + 74, y + 35);
        glVertex2f(x + 53, y + 35);
    glEnd();

    // ==== Wheels ====
    glColor3f(0.0f, 0.0f, 0.0f);
    drawACircle(x + 25, y - 4, 8, 50);
    drawACircle(x + 81, y - 4, 8, 50);

    // ==== Wheel Hubs ====
    glColor3f(0.7f, 0.7f, 0.7f);
    drawACircle(x + 25, y - 4, 3, 50);
    drawACircle(x + 81, y - 4, 3, 50);

    glColor3f(1.0f, 1.0f, 0.0f);   // yellow
glBegin(GL_QUADS);
    glVertex2f(x + 100, y + 6);   // right front
    glVertex2f(x + 105, y + 6);
    glVertex2f(x + 105, y + 10);
    glVertex2f(x + 100, y + 10);
glEnd();
}

void updateCars(int value) {
    car11X += car11Speed;
    car21X += car21Speed;

    if(car11X > 800) car11X = -105; // car width
    if(car21X > 800) car21X = -105;

    glutPostRedisplay();
    glutTimerFunc(16, updateCars, 0); // ~60 FPS
}
float boatX = 800.0f;  // start from the right
float boatSpeed = 1.8f; // speed of the boat

void drawboat(float boatX)
{
    //Speedboat bottom
    glColor3f(0.05f, 0.1f, 0.35f);
    glBegin(GL_POLYGON);
        glVertex2f(280 + boatX, 105);
        glVertex2f(500 + boatX, 105);
        glVertex2f(490 + boatX, 95);
        glVertex2f(480 + boatX, 85);
        glVertex2f(300 + boatX, 82);
    glEnd();

    // Deck
 glColor3f(0.9f, 0.9f, 0.9f);
    glBegin(GL_POLYGON);
        glVertex2f(300 + boatX, 105);
        glVertex2f(470 + boatX, 105);
        glVertex2f(455 + boatX, 120);
        glVertex2f(320 + boatX, 120);
    glEnd();

    // Windshield
    glColor3f(0.2f, 0.5f, 0.7f);
    glBegin(GL_POLYGON);
        glVertex2f(340 + boatX, 120);
        glVertex2f(440 + boatX, 120);
        glVertex2f(430 + boatX, 135);
        glVertex2f(350 + boatX, 135);
    glEnd();

    // -Water Splash
    glColor3f(0.8f, 0.9f, 1.0f);
    glBegin(GL_TRIANGLES);
        glVertex2f(500 + boatX, 100); glVertex2f(520 + boatX, 110); glVertex2f(520 + boatX, 90);
        glVertex2f(500 + boatX, 95);  glVertex2f(520 + boatX, 105); glVertex2f(520 + boatX, 85);
    glEnd();
}
void updateBoat(int value)
{
    boatX -= boatSpeed; // move left
    if(boatX < -600) boatX = 800; // reset to right once off-screen

    glutPostRedisplay();           // redraw scene
    glutTimerFunc(16, updateBoat, 0); // ~60 FPS
}

void display2()
{
    glClear(GL_COLOR_BUFFER_BIT);



    // SKY
    if(isNight)
    {
        glColor3f(0.05f,0.05f,0.2f);
        glBegin(GL_QUADS);
            glVertex2f(0,0); glVertex2f(800,0);
            glVertex2f(800,600); glVertex2f(0,600);
        glEnd();
        glColor3f(1,1,0.9); drawCircle(550,530,30);
        glColor3f(1,1,1); glPointSize(2);
        glBegin(GL_POINTS);
            glVertex2f(200,550); glVertex2f(50,500);
            glVertex2f(300,520); glVertex2f(400,510);
            glVertex2f(500,560); glVertex2f(600,530);
        glEnd();
    }
    else if(isSunset)
    {
        glColor3f(1.0f,0.8f,0.6f);
        glBegin(GL_QUADS);
            glVertex2f(0,0); glVertex2f(800,0);
            glVertex2f(800,600); glVertex2f(0,600);
        glEnd();
    }
    else
    {
        glColor3f(0.7f,0.9f,1.0f);
        glBegin(GL_QUADS);
            glVertex2f(0,0); glVertex2f(800,0);
            glVertex2f(800,600); glVertex2f(0,600);
        glEnd();
    }

    drawSun();

   waterOffset += 0.2f;
if(waterOffset > 1000) waterOffset = 0;
drawWater();


    // ================== BUILDINGS ==================
    // Example: first building
    glColor3f(0.75f,0.75f,0.75f);
    glBegin(GL_QUADS);
        glVertex2f(20,320); glVertex2f(90,320);
        glVertex2f(90,440); glVertex2f(20,440);
    glEnd();

    glColor3f(0.6f,0.6f,0.6f); // right side
    glBegin(GL_QUADS);
        glVertex2f(90,320); glVertex2f(110,320);
        glVertex2f(110,410); glVertex2f(90,440);
    glEnd();

    // Windows
    for(int y=340;y<=400;y+=30)
    {
        setWindowColorRandom(1);
        glBegin(GL_QUADS);
            glVertex2f(30,y); glVertex2f(45,y);
            glVertex2f(45,y+20); glVertex2f(30,y+20);
        glEnd();
        glBegin(GL_QUADS);
            glVertex2f(55,y); glVertex2f(70,y);
            glVertex2f(70,y+20); glVertex2f(55,y+20);
        glEnd();
    }
// ================= FOOTPATH =================
    glColor3f(0.6, 0.6, 0.6);
    glBegin(GL_QUADS);
        glVertex2f(0, 220);
        glVertex2f(800, 220);
        glVertex2f(800, 260);
        glVertex2f(0, 260);
    glEnd();



    // ================= WALL =================
    glColor3f(0.7, 0.5, 0.3);
    glBegin(GL_QUADS);
        glVertex2f(0,260);
        glVertex2f(800,260);
        glVertex2f(800, 320);
        glVertex2f(0, 320);
    glEnd();

    // ================= WALL BRICK LINES =================
    glColor3f(0.4, 0.3, 0.2);
    for(int i = 0; i < 800; i += 100)
    {
        glBegin(GL_LINES);
            glVertex2f(i,260);
            glVertex2f(i,320);
        glEnd();
    }
// LEFT SMALL BACKGROUND BUILDING

  glColor3f(0.75, 0.75, 0.75);
  glBegin(GL_QUADS);
    glVertex2f(20, 320);
    glVertex2f(90, 320);
    glVertex2f(90, 440);
    glVertex2f(20, 440);
    glEnd();

// Right side face (slightly darker for 3D effect)
glColor3f(0.6f, 0.6f, 0.6f);  // slightly darker than front
glBegin(GL_QUADS);
    glVertex2f(90, 320);   // bottom-right of front
    glVertex2f(110, 320);  // bottom-right shifted for side
    glVertex2f(110, 410);  // top-right shifted for side
    glVertex2f(90, 440);   // top-right of front
glEnd();

// Windows
setWindowColorRandom(1);   // Glass color

for(int y = 340; y <= 400; y += 30)
{
    // Left window
    glBegin(GL_QUADS);
        glVertex2f(30, y);
        glVertex2f(45, y);
        glVertex2f(45, y + 20);
        glVertex2f(30, y + 20);
    glEnd();

    // Right window
    glBegin(GL_QUADS);
        glVertex2f(55, y);
        glVertex2f(70, y);
        glVertex2f(70, y + 20);
        glVertex2f(55, y + 20);
    glEnd();
}


//WHITE MID-RISE BUILDING
glColor3f(0.9, 0.9, 0.9);
glBegin(GL_QUADS);
    glVertex2f(100, 320);
    glVertex2f(190, 320);
    glVertex2f(190, 500);
    glVertex2f(100, 500);
glEnd();

// Right side face (slightly darker for 3D effect)
glColor3f(0.8f, 0.8f, 0.8f);
glBegin(GL_QUADS);
    glVertex2f(190, 320);  // bottom-right of front
    glVertex2f(210, 320);  // bottom-right shifted for side
    glVertex2f(210, 470);  // top-right shifted for side
    glVertex2f(190, 500);  // top-right of front
glEnd();

//windows


setWindowColorRandom(1);

for(int y = 350; y <= 470; y += 40)
{
    glBegin(GL_QUADS);
        glVertex2f(115, y);
        glVertex2f(140, y);
        glVertex2f(140, y+25);
        glVertex2f(115, y+25);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(150, y);
        glVertex2f(175, y);
        glVertex2f(175, y+25);
        glVertex2f(150, y+25);
    glEnd();
}
//buiding
glColor3f(0.82f, 0.7f, 0.55f);
glBegin(GL_QUADS);
    glVertex2f(210, 320);
    glVertex2f(220, 320);
    glVertex2f(220, 450);
    glVertex2f(210, 450);
glEnd();

//CLOCK TOWER

glColor3f(0.95, 0.85, 0.55);
glBegin(GL_QUADS);
    glVertex2f(220, 320);
    glVertex2f(270, 320);
    glVertex2f(270, 540);
    glVertex2f(220, 540);
glEnd();


glColor3f(1.0, 1.0, 1.0);   // White clock face
glBegin(GL_POLYGON);
for(int i = 0; i < 360; i++)
{
    glVertex2f(
        245 + 18 * cos(i * 3.1416 / 180),   // Center X
        500 + 18 * sin(i * 3.1416 / 180)    // Center Y
    );
}
glEnd();

glColor3f(0.0, 0.0, 0.0);   // clock Black border
glBegin(GL_LINE_LOOP);
for(int i = 0; i < 360; i++)
{
    glVertex2f(
        245 + 18 * cos(i * 3.1416 / 180),
        500 + 18 * sin(i * 3.1416 / 180)
    );
}
glEnd();

// Hour hand
glColor3f(0.0, 0.0, 0.0);
glBegin(GL_LINES);
    glVertex2f(245, 500);
    glVertex2f(245, 510);
glEnd();

// Minute hand
glBegin(GL_LINES);
    glVertex2f(245, 500);
    glVertex2f(255, 500);
glEnd();

// ================= CLOCK TOWER WINDOWS =================
 glColor3f(0.3, 0.5, 0.7);   // Window glass color

 glColor3f(0.3, 0.5, 0.7);   // Glass color

setWindowColorRandom(0);
glBegin(GL_QUADS);
    glVertex2f(232, 420);   // bottom-left
    glVertex2f(258, 420);   // bottom-right
    glVertex2f(258, 470);   // top-right
    glVertex2f(232, 470);   // top-left
glEnd();

setWindowColorRandom(1);
glBegin(GL_QUADS);
    glVertex2f(232, 350);   // bottom-left
    glVertex2f(258, 350);   // bottom-right
    glVertex2f(258, 410);   // top-right
    glVertex2f(232, 410);   // top-left
glEnd();

// 4th building
glColor3f(0.95f, 0.9f, 0.75f);
glBegin(GL_POLYGON);
    glVertex2f(272, 320);  // shifted on X-axis
    glVertex2f(330, 320);
    glVertex2f(330, 500);
    glVertex2f(272, 500);
glEnd();

glColor3f(0.85f, 0.8f, 0.65f);// darker shade
glBegin(GL_POLYGON);
    glVertex2f(330, 320);
    glVertex2f(350, 320);
    glVertex2f(350, 480);
    glVertex2f(330, 500);
glEnd();

setWindowColorRandom(1);

// Row 1
glBegin(GL_QUADS);
    glVertex2f(282, 340);  glVertex2f(296, 340);
    glVertex2f(296, 358);  glVertex2f(282, 358);

    glVertex2f(305, 340);  glVertex2f(319, 340);
    glVertex2f(319, 358);  glVertex2f(305, 358);
glEnd();

setWindowColorRandom(0);
glBegin(GL_QUADS);
    glVertex2f(282, 375);  glVertex2f(296, 375);
    glVertex2f(296, 393);  glVertex2f(282, 393);

    glVertex2f(305, 375);  glVertex2f(319, 375);
    glVertex2f(319, 393);  glVertex2f(305, 393);
glEnd();

// Row 3
glBegin(GL_QUADS);
    glVertex2f(282, 410);  glVertex2f(296, 410);
    glVertex2f(296, 428);  glVertex2f(282, 428);

    glVertex2f(305, 410);  glVertex2f(319, 410);
    glVertex2f(319, 428);  glVertex2f(305, 428);
glEnd();

setWindowColorRandom(1);
glBegin(GL_QUADS);
    glVertex2f(282, 445);  glVertex2f(296, 445);
    glVertex2f(296, 463);  glVertex2f(282, 463);

    glVertex2f(305, 445);  glVertex2f(319, 445);
    glVertex2f(319, 463);  glVertex2f(305, 463);
glEnd();


//back building(diff structure)
glColor3f(0.4f, 0.6f, 0.9f);
glBegin(GL_QUADS);
    glVertex2f(350, 320);
    glVertex2f(450, 320);
    glVertex2f(450, 520);
    glVertex2f(350, 520);
glEnd();

glColor3f(0.4f, 0.6f, 0.9f);
glBegin(GL_QUADS);
    glVertex2f(330, 500);
    glVertex2f(330, 520);
    glVertex2f(350, 500);
    glVertex2f(350, 480);
glEnd();

//CENTRAL TALL GREY BUILDING
glColor3f(0.65, 0.65, 0.65);
glBegin(GL_QUADS);
    glVertex2f(370, 320);
    glVertex2f(450, 320);
    glVertex2f(450, 560);
    glVertex2f(370, 560);
glEnd();

glColor3f(0.55f, 0.65f, 0.75f);  // slightly darker than front
glBegin(GL_QUADS);
    glVertex2f(450, 320);
    glVertex2f(460, 320);
    glVertex2f(460, 560);
    glVertex2f(450, 560);
glEnd();

glColor3f(0.55f, 0.65f, 0.75f);  // slightly darker than front
glBegin(GL_QUADS);
    glVertex2f(460, 470);
    glVertex2f(480, 470);
    glVertex2f(480, 555);
    glVertex2f(460, 560);
glEnd();

glColor3f(0.4f, 0.4f, 0.4f);  // Light blue glass color

glBegin(GL_QUADS);

// Row 1
setWindowColorRandom(1);
glVertex2f(385, 520);  glVertex2f(410, 520);
glVertex2f(410, 540);  glVertex2f(385, 540);
setWindowColorRandom(1);
glVertex2f(420, 520);  glVertex2f(445, 520);

glVertex2f(445, 540);  glVertex2f(420, 540);

setWindowColorRandom(1);
glVertex2f(385, 480);  glVertex2f(410, 480);
glVertex2f(410, 500);  glVertex2f(385, 500);
setWindowColorRandom(0);
glVertex2f(420, 480);  glVertex2f(445, 480);
glVertex2f(445, 500);  glVertex2f(420, 500);

// Row 3
glVertex2f(385, 440);  glVertex2f(410, 440);
glVertex2f(410, 460);  glVertex2f(385, 460);

glVertex2f(420, 440);  glVertex2f(445, 440);
glVertex2f(445, 460);  glVertex2f(420, 460);

setWindowColorRandom(1);
glVertex2f(385, 400);  glVertex2f(410, 400);
glVertex2f(410, 420);  glVertex2f(385, 420);

glVertex2f(420, 400);  glVertex2f(445, 400);
glVertex2f(445, 420);  glVertex2f(420, 420);

glEnd();


//GLASS OFFICE BUILDING

glColor3f(0.6, 0.75, 0.85);
glBegin(GL_QUADS);
    glVertex2f(460, 320);
    glVertex2f(610, 320);
    glVertex2f(610, 470);
    glVertex2f(460, 470);
glEnd();

//glassline

glColor3f(1,1,1);
for(int x = 470; x <= 600; x += 20)
{
    glBegin(GL_LINES);
        glVertex2f(x, 320);
        glVertex2f(x, 470);
    glEnd();
}

for(int y = 350; y <= 450; y += 30)
{
    glBegin(GL_LINES);
        glVertex2f(460, y);
        glVertex2f(610, y);
    glEnd();
}

//purple building

glColor3f(0.9f, 0.8f, 0.95f);
glBegin(GL_QUADS);
    glVertex2f(610, 320);
    glVertex2f(630, 320);
    glVertex2f(630, 510);
    glVertex2f(610, 510);
glEnd();

glColor3f(0.9f, 0.8f, 0.95f);
glBegin(GL_QUADS);
    glVertex2f(630, 485);
    glVertex2f(650, 485);
    glVertex2f(650, 510);
    glVertex2f(630, 510);
glEnd();


//RIGHT YELLOW BUILDING
glColor3f(0.95, 0.85, 0.6);
glBegin(GL_QUADS);
    glVertex2f(630, 320);
    glVertex2f(770, 320);
    glVertex2f(770, 485);
    glVertex2f(630, 485);
glEnd();
//  WINDOWS (RIGHT YELLOW BUILDING)
glColor3f(0.35f, 0.55f, 0.45f);

// Row 1
glBegin(GL_QUADS);
    glVertex2f(650, 340);  glVertex2f(670, 340);
    glVertex2f(670, 360);  glVertex2f(650, 360);

    glVertex2f(690, 340);  glVertex2f(710, 340);
    glVertex2f(710, 360);  glVertex2f(690, 360);

    glVertex2f(730, 340);  glVertex2f(750, 340);
    glVertex2f(750, 360);  glVertex2f(730, 360);
glEnd();

// Row 2
glBegin(GL_QUADS);
    glVertex2f(650, 380);  glVertex2f(670, 380);
    glVertex2f(670, 400);  glVertex2f(650, 400);

    glVertex2f(690, 380);  glVertex2f(710, 380);
    glVertex2f(710, 400);  glVertex2f(690, 400);

    glVertex2f(730, 380);  glVertex2f(750, 380);
    glVertex2f(750, 400);  glVertex2f(730, 400);
glEnd();

//  Row 3
glBegin(GL_QUADS);
    glVertex2f(650, 420);  glVertex2f(670, 420);
    glVertex2f(670, 440);  glVertex2f(650, 440);

    glVertex2f(690, 420);  glVertex2f(710, 420);
    glVertex2f(710, 440);  glVertex2f(690, 440);

    glVertex2f(730, 420);  glVertex2f(750, 420);
    glVertex2f(750, 440);  glVertex2f(730, 440);
glEnd();

// side building of classic yellow
glColor3f(0.85f, 0.75f, 0.55f);
glBegin(GL_QUADS);
    glVertex2f(770, 320);
    glVertex2f(810, 320);
    glVertex2f(810, 460);
    glVertex2f(770, 485);
glEnd();
   //tree
    drawTree(760,320);
    drawTree(354,320);
    drawTree(30,320);

    // CLOUDS
    if(!isNight)
    {
        drawCloud(150,530); drawCloud(550,500);
        drawCloud(700,545); drawCloud(320,555);
    }

    // FOOTPATH BUSHES
    drawFootpathBush(10,5); drawFootpathBush(40,5);
    drawFootpathBush(80,5); drawFootpathBush(130,5);
    drawFootpathBush(55,20); drawFootpathBush(105,20);

glEnd();

drawCarSmall(car11X, 350, 1.0f, 0.0f, 0.0f); // red car
drawCarSmall(car21X, 350, 0.0f, 0.0f, 1.0f); // blue car
drawBridge();
drawboat(boatX);
    glutSwapBuffers();
}
void keyboardCombined(unsigned char key, int x, int y)
{
    switch (key)
    {
        // Toggle displays
        case 'x': case 'X':
            showDisplay1 = !showDisplay1;
            break;

        // Day / Sunset / Night
        case 's': case 'S': isSunset = true; isNight = false; break;
        case 'n': case 'N': isNight = true; isSunset = false; break;
        case 'd': case 'D': isNight = false; isSunset = false; break;

        // Traffic signals
        case 'r': case 'R':
            redOn = true; yellowOn = false; greenOn = false;
            speed1 = speed2 = speed3 = 0.0f; break;
        case 'y': case 'Y':
            redOn = false; yellowOn = true; greenOn = false;
            speed1 = speed2 = speed3 = 0.5f; break;
        case 'g': case 'G':
            redOn = false; yellowOn = false; greenOn = true;
            speed1 = speed2 = speed3 = 2.0f; break;
    }

    glutPostRedisplay();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    if (showDisplay1)
        display1();
    else
        display2();  // You will create display2 similarly

    glFlush();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitWindowSize(800, 600);     // SAME WINDOW SIZE
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Urban Road Scene ");

    glClearColor(1, 1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, 800, 0, 600);       // SAME VIEWPORT

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboardCombined);

    glutTimerFunc(0, update, 0);
    glutTimerFunc(0, sunAnimation, 0);
    glutTimerFunc(0, updates, 0);
    glutTimerFunc(0, updateCars, 0);
    glutTimerFunc(0, updateBoat, 0);
    glutMainLoop();
    return 0;

}
