// ============================================================
// AFTER US - COMPUTER GRAPHICS PROJECT
// Organized by scene number. Existing scene drawing code kept.
// ============================================================

// ==========================================
// HEADER FILES
// ==========================================
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <string.h>
#include <GL/glut.h>

#define PI 3.1416

#include<math.h>

// Shared sun position for scenes after Scene 2.
// Scene 2 ends at (-0.41, 0.77): (-0.82 + 0.41, 0.50 + 0.27).
GLfloat laterSunX = -0.41;
GLfloat laterSunY = 0.77;

// Retained for existing building-light conditions in the contributed scenes.
GLfloat sunX = -1.1;
GLfloat moonX = -1.1;
int dayNight = 0;
int laterSunInitialized = 0;


//SCENE 1 AND 2 - Nature untouched and start of civilizations

int rstart=1;
GLfloat sun=-0.3;
GLfloat birdx=0;
GLfloat wingUp=1;
GLfloat wing=0;
GLfloat birdy =0;
GLfloat c1x=0;
GLfloat c2x=0;
GLfloat smoke=0;
GLfloat p1=0, p2=0, p3=0;           //how far each puff has travelled (0 to 1)
GLfloat sr1=1, sr2=1, sr3=1;        //scale of each puff (used by glScalef)
int sc1=150, sc2=150, sc3=150;      //grey of each puff
int scene=1;
GLfloat sun3=0;
// SCENE 5 AND 6 - Metro and road vehicle movement
GLfloat tx = 0.0;
GLfloat ty = 0.0;


GLfloat tx1 = 0.0;
GLfloat ty1 = 0.0;


GLfloat tx2 = 0.0;
GLfloat ty2 = 0.0;

//signal scaling
GLfloat signalSize = 1.0;

// SCENE 5 - Smoke movement and scaling
GLfloat cx = 0.0;
GLfloat cy = 0.0;

GLfloat cx1 = 0.0;
GLfloat cy1 = 0.0;

// Smoke scaling controls
GLfloat sx = 1;
GLfloat sy = 1;
int sstart = 0;
int zoom = 1;

int tstart = 0;

//fan rotation
GLfloat angle1 = 0.0;

//scene 3 and 4
// SCENE 3 AND 4 - Construction / road animations
GLfloat angle = 0;
//int rstart = 0;

GLfloat loadY = 0;
GLfloat cloudx = 0;
GLfloat sunScale = 1;
GLfloat handAngle = 0;


int cloudStart = 0;
int loadDirection = 1;

int currentDisplay = 1;


//scene 9/10

// SCENE 9 - Tree growth and moss
GLfloat treeSize = 0.05;
GLfloat moss = 0.0;
int start = 0;


//compile
int currentScene = 0;
int previousScene = 0;
int showTitleCard = 0;
int titleScene = 1;
int filmStarted = 0;
int scene1SoundTime = 0;
int scene1SoundStarted = 0;
int scene1SoundOpened = 0;

int startTime = 0;
int elapsedTime = 0;
int filmPaused = 0;
int pauseStartTime = 0;
int manualSceneJump = 0;
int showEnding = 0;
int endingStage = 0;

// ==========================================
// SCENE 7 AND 8 - CITY ATTACK / AFTERMATH
// ==========================================

GLfloat s78CarX = -0.5f, s78CarSpeed = 0.01f, s78Car2X = 0.6f;
GLfloat s78MetroX = -1.0f;
int s78Frame = 0;
int s78BombStarted = 0;
// THREE BOMBS FOR SCENE 7
GLfloat s78BombX[3] = {-0.70f, -0.30f, 0.38f};
GLfloat s78BombY[3] = {0.78f, 0.78f, 0.78f};

GLfloat s78BombTargetY[3] = {0.56f, 0.11f, 0.52f};
GLfloat s78FireY[3] = {0.36f, 0.0f, 0.26f};

int s78BombState[3] = {0, 0, 0};
int s78BombTimer[3] = {0, 0, 0};

// SCENE 8 - Aftermath (static wreckage, only the smoke moves)
GLfloat s8Smoke = 0;
int s8FireTimer = 0;
int previewScene8 = 0;


void drawCircle(GLfloat p1, GLfloat q1, GLfloat r1, int r, int g, int b){
    int i;
    int tringle2=40;

    GLfloat tp2 =2.0f * PI;

    glBegin (GL_TRIANGLE_FAN);
    glColor3ub (r,g,b);
    glVertex2f (p1,q1);

    for(i= 0;i<=tringle2+1; i++)
    {
        glVertex2f (p1+(r1*cos(i*tp2/tringle2)), q1+(r1*sin(i*tp2/tringle2)));
    }
    glEnd ();

}


void drawCircleAlpha(GLfloat p1, GLfloat q1, GLfloat r1, int r, int g, int b, GLfloat alpha) {

    int i;
    int tringle2 = 40;

    GLfloat tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);

    glColor4f(r, g , b, alpha);

    glVertex2f(p1, q1);

    for(i = 0; i <= tringle2 ; i++) {

        glVertex2f(p1 + (r1 * cos(i * tp2 / tringle2)), q1 + (r1 * sin(i * tp2 / tringle2)));
    }

    glEnd();
}

void startScene1Sound()
{
    char exePath[MAX_PATH];
    char command[MAX_PATH + 100];

    GetModuleFileNameA(NULL, exePath, MAX_PATH);

    char* lastSlash = strrchr(exePath, '\\');

    if(lastSlash != NULL)
    {
        *(lastSlash + 1) = '\0';
    }

    sprintf(command,
            "open \"%sSounds\\scene.wav\" type waveaudio alias scene1",
            exePath);

    MCIERROR result = mciSendStringA(command, NULL, 0, NULL);

    if(result == 0)
    {
        scene1SoundOpened = 1;
        mciSendStringA("play scene1", NULL, 0, NULL);
    }
    else
    {
        char error[256];
        mciGetErrorStringA(result, error, 256);
        MessageBoxA(NULL, error, "Audio Error", MB_OK);
    }
}

void updateScene1Sound()
{
    int currentTime = glutGet(GLUT_ELAPSED_TIME);

    if(scene1SoundOpened == 1)
    {
        if(currentTime - scene1SoundTime >= 6000)
        {
            mciSendStringA("stop scene1", NULL, 0, NULL);
            mciSendStringA("play scene1", NULL, 0, NULL);

            scene1SoundTime = currentTime;
        }
    }
}

// Bombs are visible before the film starts (for testing) and during Scene 7
int bombsVisible()
{
    return (filmStarted == 0) || (currentScene == 7 && !showTitleCard);
}

// Draw bomb: grey tail fins on top, dark body, red band, pointed nose (nose points down)
void drawBombShape(GLfloat x, GLfloat y)
{
    // Tail fins (grey trapezoid)
    glColor3ub(105, 108, 120);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.034f, y + 0.075f);
    glVertex2f(x + 0.034f, y + 0.075f);
    glVertex2f(x + 0.020f, y + 0.045f);
    glVertex2f(x - 0.020f, y + 0.045f);
    glEnd();

    // Two small fin spikes on top
    glColor3ub(150, 152, 160);
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 0.030f, y + 0.075f);
    glVertex2f(x - 0.016f, y + 0.075f);
    glVertex2f(x - 0.026f, y + 0.092f);

    glVertex2f(x + 0.016f, y + 0.075f);
    glVertex2f(x + 0.030f, y + 0.075f);
    glVertex2f(x + 0.026f, y + 0.092f);
    glEnd();

    // Dark body
    glColor3ub(42, 44, 60);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.022f, y + 0.045f);
    glVertex2f(x + 0.022f, y + 0.045f);
    glVertex2f(x + 0.022f, y - 0.040f);
    glVertex2f(x - 0.022f, y - 0.040f);
    glEnd();

    // Red band
    glColor3ub(220, 55, 45);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.022f, y + 0.028f);
    glVertex2f(x + 0.022f, y + 0.028f);
    glVertex2f(x + 0.022f, y + 0.008f);
    glVertex2f(x - 0.022f, y + 0.008f);
    glEnd();

    // Pointed nose
    glColor3ub(42, 44, 60);
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 0.022f, y - 0.040f);
    glVertex2f(x + 0.022f, y - 0.040f);
    glVertex2f(x, y - 0.072f);
    glEnd();
}

// bomb
void drawBomb(GLfloat x, GLfloat y)
{
    glPushMatrix();
    glTranslatef(x, y, 0);
    glScalef(1.5f, 1.5f, 1.0f);
    drawBombShape(0, 0);
    glPopMatrix();
}

// flickering fire
void drawFire(GLfloat x, GLfloat y, int timer)
{
    GLfloat flicker = 0.030f * fabs(sin(timer * 0.30f)) + 0.015f * fabs(sin(timer * 0.77f));

    // Outer fire
    glColor3ub(255, 70, 0);
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 0.075f, y);
    glVertex2f(x + 0.075f, y);
    glVertex2f(x, y + 0.16f + flicker);
    glEnd();

    // Middle fire
    glColor3ub(255, 150, 0);
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 0.05f, y);
    glVertex2f(x + 0.05f, y);
    glVertex2f(x, y + 0.12f + flicker);
    glEnd();

    // Inner fire
    glColor3ub(255, 230, 40);
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 0.025f, y);
    glVertex2f(x + 0.025f, y);
    glVertex2f(x, y + 0.075f + flicker);
    glEnd();

    // Fire base
    drawCircle(x, y + 0.015f, 0.025f, 255, 100, 0);
}


// Text used for the scene title cards
void drawText(float x, float y, const char* text) {
    glRasterPos2f(x, y);

    for(int i = 0; text[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
    }
}

// Larger text used for the final title card.
void drawEndingTitle(float x, float y, const char* text) {
    glRasterPos2f(x, y);

    for(int i = 0; text[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, text[i]);
    }
}


// ==========================================
// SCENE 1 - A World Untouched

void display1(){


    glBegin(GL_QUADS);
    //upper sky
    glColor3ub(90,127,192);
    glVertex2f(-1.0, 1.0);  //top left
    glVertex2f(1.0, 1.0);   //right
    glColor3ub(157,184,224);
    glVertex2f(1.0, 0.6);    //bottom right
    glVertex2f(-1.0, 0.6);   //left

    //middle sky
    glColor3ub(157,184,224);
    glVertex2f(-1.0, 0.6);
    glVertex2f(1.0, 0.6);
    glColor3ub(246,198,189);
    glVertex2f(1.0, 0.2);
    glVertex2f(-1.0, 0.2);

    //sunrise glow
    glColor3ub(246,198,189);
    glVertex2f(-1.0, 0.2);
    glVertex2f(1.0, 0.2);
    glColor3ub(255,213,154);
    glVertex2f(1.0, -0.6);
    glVertex2f(-1.0, -0.6);
    glEnd();

    //Sun
    glPushMatrix();
    glTranslatef(0,sun,0);
    drawCircle(-0.82, 0.50, 0.09, 255,243,176);
    glPopMatrix();

    //cloud1
    glPushMatrix();
    glTranslatef(c1x,0,0);
    drawCircle(-0.5, 0.8, 0.1, 255,246,232);
    drawCircle(-0.6, 0.8, 0.075, 255,246,232);
    drawCircle(-0.4, 0.8, 0.075, 255,246,232);
    glPopMatrix();

    //cloud2
    glPushMatrix();
    glTranslatef(c2x,0,0);
    drawCircle(0.5, 0.8, 0.1, 255,255,255);
    drawCircle(0.4, 0.8, 0.075, 255,255,255);
    drawCircle(0.6, 0.8, 0.075, 255,255,255);
    glPopMatrix();


    glBegin(GL_QUADS);
    //hill a (lit)
    glColor3ub(196,160,172);
    glVertex2f(-1.00, 0.02);
    glVertex2f(-0.84, 0.09);
    glVertex2f(-0.84, -0.60);
    glVertex2f(-1.00, -0.60);
    //hill b (lit)
    glColor3ub(196,160,172);
    glVertex2f(-0.84, 0.09);
    glVertex2f(-0.71, 0.32);
    glVertex2f(-0.71, -0.60);
    glVertex2f(-0.84, -0.60);
    //hill c lit half
    glColor3ub(196,160,172);
    glVertex2f(-0.71, 0.32);
    glVertex2f(-0.57, 0.32);
    glVertex2f(-0.57, -0.60);
    glVertex2f(-0.71, -0.60);
    //hill c shadow half
    glColor3ub(112,112,156);
    glVertex2f(-0.57, 0.32);
    glVertex2f(-0.43, 0.32);
    glVertex2f(-0.43, -0.60);
    glVertex2f(-0.57, -0.60);
    //hill d (shadow)
    glColor3ub(112,112,156);
    glVertex2f(-0.43, 0.32);
    glVertex2f(-0.23, -0.03);
    glVertex2f(-0.23, -0.60);
    glVertex2f(-0.43, -0.60);
    //hill e (lit)
    glColor3ub(196,160,172);
    glVertex2f(-0.23, -0.03);
    glVertex2f(-0.21, 0.19);
    glVertex2f(-0.21, -0.60);
    glVertex2f(-0.23, -0.60);
    //hill f lit half
    glColor3ub(196,160,172);
    glVertex2f(-0.21, 0.19);
    glVertex2f(-0.14, 0.19);
    glColor3ub(96,84,120);
    glVertex2f(-0.14, -0.60);
    glVertex2f(-0.21, -0.60);
    //hill f shadow half
    glColor3ub(112,112,156);
    glVertex2f(-0.14, 0.19);
    glVertex2f(-0.08, 0.19);
    glVertex2f(-0.08, -0.60);
    glVertex2f(-0.14, -0.60);
    //hill g (shadow)
    glColor3ub(112,112,156);
    glVertex2f(-0.08, 0.19);
    glVertex2f(0.07, -0.03);
    glVertex2f(0.07, -0.60);
    glVertex2f(-0.08, -0.60);
    //hill h (lit)
    glColor3ub(196,160,172);
    glVertex2f(0.07, -0.03);
    glVertex2f(0.13, 0.52);
    glVertex2f(0.13, -0.60);
    glVertex2f(0.07, -0.60);
    //hill i lit half
    glColor3ub(196,160,172);
    glVertex2f(0.13, 0.52);
    glVertex2f(0.37, 0.52);
    glVertex2f(0.37, -0.60);
    glVertex2f(0.13, -0.60);
    //hill i shadow half
    glColor3ub(112,112,156);
    glVertex2f(0.37, 0.52);
    glVertex2f(0.61, 0.52);
    glVertex2f(0.61, -0.60);
    glVertex2f(0.37, -0.60);
    //hill j (shadow)
    glColor3ub(112,112,156);
    glVertex2f(0.61, 0.52);
    glVertex2f(0.75, 0.46);
    glVertex2f(0.75, -0.60);
    glVertex2f(0.61, -0.60);
    //hill k (shadow)
    glColor3ub(112,112,156);
    glVertex2f(0.75, 0.46);
    glVertex2f(0.81, 0.16);
    glVertex2f(0.81, -0.60);
    glVertex2f(0.75, -0.60);
    //hill l lit half
    glColor3ub(196,160,172);
    glVertex2f(0.81, 0.16);
    glVertex2f(0.91, 0.16);
    glVertex2f(0.91, -0.60);
    glVertex2f(0.81, -0.60);
    //hill l shadow half
    glColor3ub(112,112,156);
    glVertex2f(0.91, 0.16);
    glVertex2f(1.00, 0.15);
    glVertex2f(1.00, -0.60);
    glVertex2f(0.91, -0.60);
    glEnd();

    //bird1
    glPushMatrix();
    glTranslatef(birdx, birdy, 0);
    glBegin(GL_LINE_STRIP);
    glColor3ub(58,50,72);
    glVertex2f(-0.74, 0.58+wing);
    glVertex2f(-0.7, 0.55);
    glVertex2f(-0.67, 0.58+wing);
    glEnd();

    //bird2
    glLineWidth(3);
    glColor3ub(58,50,72);
    glBegin(GL_LINE_STRIP);
    glVertex2f(-0.59, 0.66+wing);
    glVertex2f(-0.55, 0.63);
    glVertex2f(-0.52, 0.66+wing);
    glEnd();

    //bird3
    glLineWidth(2);
    glColor3ub(58,50,72);
    glBegin(GL_LINE_STRIP);
    glVertex2f(0.62, 0.58+wing);
    glVertex2f(0.65, 0.55);
    glVertex2f(0.69, 0.58+wing);
    glEnd();
    glPopMatrix();





    glBegin(GL_QUADS);
    //land
    glColor3ub(166,201,92);
    glVertex2f(-1.0, -0.6);   //top left
    glVertex2f(1.0, -0.6);   //top right
    glColor3ub(91,154,69);
    glVertex2f(1.0, -0.8);   //bottom right
    glVertex2f(-1.0, -0.8);   //bottom left
    //land, lower part
    glColor3ub(91,154,69);
    glVertex2f(-1.0, -0.8);   //top left
    glVertex2f(1.0, -0.8);   //top right
    glColor3ub(47,106,60);
    glVertex2f(1.0, -1.0);   //bottom right
    glVertex2f(-1.0, -1.0);   //bottom left
    glEnd();

    //tree ground shadows
    glPushMatrix();
    glScalef(1.0, 0.25, 1.0);
    //back row
    drawCircle(-0.86, -2.56, 0.15, 88,130,64);   //tree1
    drawCircle(-0.44, -2.56, 0.16, 88,130,64);   //tree2
    drawCircle(-0.21, -2.56, 0.15, 88,130,64);   //tree3
    drawCircle(0.44, -2.56, 0.15, 88,130,64);    //tree4
    drawCircle(0.74, -2.56, 0.16, 88,130,64);    //tree5
    drawCircle(0.99, -2.56, 0.14, 88,130,64);    //tree6
    //big middle pine
    drawCircle(0.08, -2.80, 0.24, 88,130,64);
    //front row
    drawCircle(-0.68, -2.96, 0.16, 88,130,64);   //tree7
    drawCircle(-0.49, -2.96, 0.15, 88,130,64);   //tree8
    drawCircle(0.27, -2.96, 0.15, 88,130,64);    //tree9
    drawCircle(0.63, -2.96, 0.15, 88,130,64);    //tree10
    drawCircle(0.90, -2.96, 0.14, 88,130,64);    //tree11
    glPopMatrix();

   //SCENE 1 ALL BARKS
    glBegin(GL_QUADS);
    //t1B
    glColor3ub(154,90,46);
    glVertex2f(-0.98, -0.45);   //top left
    glVertex2f(-0.95, -0.45);   //top right
    glVertex2f(-0.95, -0.66);   //bottom right
    glVertex2f(-0.98, -0.66);   //bottom left
    glColor3ub(94,54,32);
    glVertex2f(-0.95, -0.45);
    glVertex2f(-0.92, -0.45);
    glVertex2f(-0.92, -0.66);
    glVertex2f(-0.95, -0.66);
    //t2B
    glColor3ub(154,90,46);
    glVertex2f(-0.68, -0.45);
    glVertex2f(-0.65, -0.45);
    glVertex2f(-0.65, -0.66);
    glVertex2f(-0.68, -0.66);
    glColor3ub(94,54,32);
    glVertex2f(-0.65, -0.45);
    glVertex2f(-0.62, -0.45);
    glVertex2f(-0.62, -0.66);
    glVertex2f(-0.65, -0.66);
    //t3B
    glColor3ub(154,90,46);
    glVertex2f(-0.37, -0.45);
    glVertex2f(-0.34, -0.45);
    glVertex2f(-0.34, -0.66);
    glVertex2f(-0.37, -0.66);
    glColor3ub(94,54,32);
    glVertex2f(-0.34, -0.45);
    glVertex2f(-0.31, -0.45);
    glVertex2f(-0.31, -0.66);
    glVertex2f(-0.34, -0.66);
    //t4B
    glColor3ub(154,90,46);
    glVertex2f(-0.05, -0.45);
    glVertex2f(-0.02, -0.45);
    glVertex2f(-0.02, -0.66);
    glVertex2f(-0.05, -0.66);
    glColor3ub(94,54,32);
    glVertex2f(-0.02, -0.45);
    glVertex2f(0.01, -0.45);
    glVertex2f(0.01, -0.66);
    glVertex2f(-0.02, -0.66);
    //t5B
    glColor3ub(154,90,46);
    glVertex2f(0.28, -0.45);
    glVertex2f(0.31, -0.45);
    glVertex2f(0.31, -0.66);
    glVertex2f(0.28, -0.66);
    glColor3ub(94,54,32);
    glVertex2f(0.31, -0.45);
    glVertex2f(0.34, -0.45);
    glVertex2f(0.34, -0.66);
    glVertex2f(0.31, -0.66);
    //t6B
    glColor3ub(154,90,46);
    glVertex2f(0.61, -0.45);
    glVertex2f(0.64, -0.45);
    glVertex2f(0.64, -0.66);
    glVertex2f(0.61, -0.66);
    glColor3ub(94,54,32);
    glVertex2f(0.64, -0.45);
    glVertex2f(0.67, -0.45);
    glVertex2f(0.67, -0.66);
    glVertex2f(0.64, -0.66);
    //t7B
    glColor3ub(154,90,46);
    glVertex2f(0.93, -0.45);
    glVertex2f(0.96, -0.45);
    glVertex2f(0.96, -0.66);
    glVertex2f(0.93, -0.66);
    glColor3ub(94,54,32);
    glVertex2f(0.96, -0.45);
    glVertex2f(0.99, -0.45);
    glVertex2f(0.99, -0.66);
    glVertex2f(0.96, -0.66);
    //t8B
    glColor3ub(154,90,46);
    glVertex2f(-0.95, -0.48);
    glVertex2f(-0.92, -0.48);
    glVertex2f(-0.92, -0.64);
    glVertex2f(-0.95, -0.64);
    glColor3ub(94,54,32);
    glVertex2f(-0.92, -0.48);
    glVertex2f(-0.89, -0.48);
    glVertex2f(-0.89, -0.64);
    glVertex2f(-0.92, -0.64);
    //t9B
    glColor3ub(154,90,46);
    glVertex2f(-0.54, -0.38);
    glVertex2f(-0.50, -0.38);
    glVertex2f(-0.50, -0.64);
    glVertex2f(-0.54, -0.64);
    glColor3ub(94,54,32);
    glVertex2f(-0.50, -0.38);
    glVertex2f(-0.46, -0.38);
    glVertex2f(-0.46, -0.64);
    glVertex2f(-0.50, -0.64);
    //t10B
    glColor3ub(154,90,46);
    glVertex2f(-0.30, -0.47);
    glVertex2f(-0.27, -0.47);
    glVertex2f(-0.27, -0.64);
    glVertex2f(-0.30, -0.64);
    glColor3ub(94,54,32);
    glVertex2f(-0.27, -0.47);
    glVertex2f(-0.24, -0.47);
    glVertex2f(-0.24, -0.64);
    glVertex2f(-0.27, -0.64);
    //t11B
    glColor3ub(154,90,46);
    glVertex2f(-0.03, -0.45);
    glVertex2f(0.00, -0.45);
    glVertex2f(0.00, -0.70);
    glVertex2f(-0.03, -0.70);
    glColor3ub(94,54,32);
    glVertex2f(0.00, -0.45);
    glVertex2f(0.03, -0.45);
    glVertex2f(0.03, -0.70);
    glVertex2f(0.00, -0.70);
    //t12B
    glColor3ub(154,90,46);
    glVertex2f(0.35, -0.46);
    glVertex2f(0.38, -0.46);
    glVertex2f(0.38, -0.64);
    glVertex2f(0.35, -0.64);
    glColor3ub(94,54,32);
    glVertex2f(0.38, -0.46);
    glVertex2f(0.41, -0.46);
    glVertex2f(0.41, -0.64);
    glVertex2f(0.38, -0.64);

    //t13B
    glColor3ub(154,90,46);
    glVertex2f(0.90, -0.49);
    glVertex2f(0.93, -0.49);
    glVertex2f(0.93, -0.64);
    glVertex2f(0.90, -0.64);
    glColor3ub(94,54,32);
    glVertex2f(0.93, -0.49);
    glVertex2f(0.96, -0.49);
    glVertex2f(0.96, -0.64);
    glVertex2f(0.93, -0.64);
    //t14B
    glColor3ub(154,90,46);
    glVertex2f(-0.78, -0.48);
    glVertex2f(-0.74, -0.48);
    glVertex2f(-0.74, -0.74);
    glVertex2f(-0.78, -0.74);
    glColor3ub(94,54,32);
    glVertex2f(-0.74, -0.48);
    glVertex2f(-0.70, -0.48);
    glVertex2f(-0.70, -0.74);
    glVertex2f(-0.74, -0.74);
    //t15B
    glColor3ub(154,90,46);
    glVertex2f(-0.58, -0.50);
    glVertex2f(-0.55, -0.50);
    glVertex2f(-0.55, -0.74);
    glVertex2f(-0.58, -0.74);
    glColor3ub(94,54,32);
    glVertex2f(-0.55, -0.50);
    glVertex2f(-0.52, -0.50);
    glVertex2f(-0.52, -0.74);
    glVertex2f(-0.55, -0.74);
    //t16B
    glColor3ub(154,90,46);
    glVertex2f(0.17, -0.50);
    glVertex2f(0.21, -0.50);
    glVertex2f(0.21, -0.74);
    glVertex2f(0.17, -0.74);
    glColor3ub(94,54,32);
    glVertex2f(0.21, -0.50);
    glVertex2f(0.25, -0.50);
    glVertex2f(0.25, -0.74);
    glVertex2f(0.21, -0.74);
    //t17B
    glColor3ub(154,90,46);
    glVertex2f(0.54, -0.50);
    glVertex2f(0.57, -0.50);
    glVertex2f(0.57, -0.74);
    glVertex2f(0.54, -0.74);
    glColor3ub(94,54,32);
    glVertex2f(0.57, -0.50);
    glVertex2f(0.60, -0.50);
    glVertex2f(0.60, -0.74);
    glVertex2f(0.57, -0.74);
    //t18B
    glColor3ub(154,90,46);
    glVertex2f(0.80, -0.52);
    glVertex2f(0.84, -0.52);
    glVertex2f(0.84, -0.74);
    glVertex2f(0.80, -0.74);
    glColor3ub(94,54,32);
    glVertex2f(0.84, -0.52);
    glVertex2f(0.88, -0.52);
    glVertex2f(0.88, -0.74);
    glVertex2f(0.84, -0.74);
    glEnd();

//SCENE 1 ALL LEAVES
    glBegin(GL_TRIANGLES);
    //t1L
    glColor3ub(86,134,126);
    glVertex2f(-1.18, -0.48);   //bottom left
    glVertex2f(-0.95, 0.09);   //top
    glVertex2f(-0.95, -0.48);   //bottom right

    glColor3ub(61,102,96);
    glVertex2f(-0.95, -0.48);
    glVertex2f(-0.95, 0.09);
    glVertex2f(-0.72, -0.48);

    glColor3ub(86,134,126);
    glVertex2f(-1.14, -0.22);
    glVertex2f(-0.95, 0.33);
    glVertex2f(-0.95, -0.22);

    glColor3ub(61,102,96);
    glVertex2f(-0.95, -0.22);
    glVertex2f(-0.95, 0.33);
    glVertex2f(-0.76, -0.22);

    glColor3ub(86,134,126);
    glVertex2f(-1.09, 0.06);
    glVertex2f(-0.95, 0.56);
    glVertex2f(-0.95, 0.06);

    glColor3ub(61,102,96);
    glVertex2f(-0.95, 0.06);
    glVertex2f(-0.95, 0.56);
    glVertex2f(-0.81, 0.06);
    //t2L
    glColor3ub(86,134,126);
    glVertex2f(-0.88, -0.48);
    glVertex2f(-0.65, 0.04);
    glVertex2f(-0.65, -0.48);

    glColor3ub(61,102,96);
    glVertex2f(-0.65, -0.48);
    glVertex2f(-0.65, 0.04);
    glVertex2f(-0.42, -0.48);

    glColor3ub(86,134,126);
    glVertex2f(-0.84, -0.25);
    glVertex2f(-0.65, 0.25);
    glVertex2f(-0.65, -0.25);

    glColor3ub(61,102,96);
    glVertex2f(-0.65, -0.25);
    glVertex2f(-0.65, 0.25);
    glVertex2f(-0.46, -0.25);

    glColor3ub(86,134,126);
    glVertex2f(-0.79, 0.01);
    glVertex2f(-0.65, 0.46);
    glVertex2f(-0.65, 0.01);

    glColor3ub(61,102,96);
    glVertex2f(-0.65, 0.01);
    glVertex2f(-0.65, 0.46);
    glVertex2f(-0.51, 0.01);
    //t3L
    glColor3ub(86,134,126);
    glVertex2f(-0.57, -0.48);
    glVertex2f(-0.34, 0.13);
    glVertex2f(-0.34, -0.48);

    glColor3ub(61,102,96);
    glVertex2f(-0.34, -0.48);
    glVertex2f(-0.34, 0.13);
    glVertex2f(-0.11, -0.48);

    glColor3ub(86,134,126);
    glVertex2f(-0.53, -0.21);
    glVertex2f(-0.34, 0.38);
    glVertex2f(-0.34, -0.21);

    glColor3ub(61,102,96);
    glVertex2f(-0.34, -0.21);
    glVertex2f(-0.34, 0.38);
    glVertex2f(-0.15, -0.21);

    glColor3ub(86,134,126);
    glVertex2f(-0.48, 0.09);
    glVertex2f(-0.34, 0.62);
    glVertex2f(-0.34, 0.09);

    glColor3ub(61,102,96);
    glVertex2f(-0.34, 0.09);
    glVertex2f(-0.34, 0.62);
    glVertex2f(-0.20, 0.09);
    //t4L
    glColor3ub(86,134,126);
    glVertex2f(-0.25, -0.48);
    glVertex2f(-0.02, 0.07);
    glVertex2f(-0.02, -0.48);

    glColor3ub(61,102,96);
    glVertex2f(-0.02, -0.48);
    glVertex2f(-0.02, 0.07);
    glVertex2f(0.21, -0.48);

    glColor3ub(86,134,126);
    glVertex2f(-0.21, -0.23);
    glVertex2f(-0.02, 0.30);
    glVertex2f(-0.02, -0.23);

    glColor3ub(61,102,96);
    glVertex2f(-0.02, -0.23);
    glVertex2f(-0.02, 0.30);
    glVertex2f(0.17, -0.23);

    glColor3ub(86,134,126);
    glVertex2f(-0.16, 0.04);
    glVertex2f(-0.02, 0.52);
    glVertex2f(-0.02, 0.04);

    glColor3ub(61,102,96);
    glVertex2f(-0.02, 0.04);
    glVertex2f(-0.02, 0.52);
    glVertex2f(0.12, 0.04);
    //t5L
    glColor3ub(86,134,126);
    glVertex2f(0.08, -0.48);
    glVertex2f(0.31, 0.11);
    glVertex2f(0.31, -0.48);

    glColor3ub(61,102,96);
    glVertex2f(0.31, -0.48);
    glVertex2f(0.31, 0.11);
    glVertex2f(0.54, -0.48);

    glColor3ub(86,134,126);
    glVertex2f(0.12, -0.21);
    glVertex2f(0.31, 0.36);
    glVertex2f(0.31, -0.21);

    glColor3ub(61,102,96);
    glVertex2f(0.31, -0.21);
    glVertex2f(0.31, 0.36);
    glVertex2f(0.50, -0.21);

    glColor3ub(86,134,126);
    glVertex2f(0.17, 0.08);
    glVertex2f(0.31, 0.60);
    glVertex2f(0.31, 0.08);

    glColor3ub(61,102,96);
    glVertex2f(0.31, 0.08);
    glVertex2f(0.31, 0.60);
    glVertex2f(0.45, 0.08);
    //t6L
    glColor3ub(86,134,126);
    glVertex2f(0.41, -0.48);
    glVertex2f(0.64, 0.05);
    glVertex2f(0.64, -0.48);

    glColor3ub(61,102,96);
    glVertex2f(0.64, -0.48);
    glVertex2f(0.64, 0.05);
    glVertex2f(0.87, -0.48);

    glColor3ub(86,134,126);
    glVertex2f(0.45, -0.24);
    glVertex2f(0.64, 0.27);
    glVertex2f(0.64, -0.24);

    glColor3ub(61,102,96);
    glVertex2f(0.64, -0.24);
    glVertex2f(0.64, 0.27);
    glVertex2f(0.83, -0.24);

    glColor3ub(86,134,126);
    glVertex2f(0.50, 0.02);
    glVertex2f(0.64, 0.48);
    glVertex2f(0.64, 0.02);

    glColor3ub(61,102,96);
    glVertex2f(0.64, 0.02);
    glVertex2f(0.64, 0.48);
    glVertex2f(0.78, 0.02);
    //t7L
    glColor3ub(86,134,126);
    glVertex2f(0.73, -0.48);
    glVertex2f(0.96, 0.10);
    glVertex2f(0.96, -0.48);

    glColor3ub(61,102,96);
    glVertex2f(0.96, -0.48);
    glVertex2f(0.96, 0.10);
    glVertex2f(1.19, -0.48);

    glColor3ub(86,134,126);
    glVertex2f(0.77, -0.22);
    glVertex2f(0.96, 0.35);
    glVertex2f(0.96, -0.22);

    glColor3ub(61,102,96);
    glVertex2f(0.96, -0.22);
    glVertex2f(0.96, 0.35);
    glVertex2f(1.15, -0.22);

    glColor3ub(86,134,126);
    glVertex2f(0.82, 0.07);
    glVertex2f(0.96, 0.58);
    glVertex2f(0.96, 0.07);

    glColor3ub(61,102,96);
    glVertex2f(0.96, 0.07);
    glVertex2f(0.96, 0.58);
    glVertex2f(1.10, 0.07);
    //t8L
    glColor3ub(61,138,69);
    glVertex2f(-1.06, -0.52);
    glVertex2f(-0.92, -0.22);
    glVertex2f(-0.92, -0.52);

    glColor3ub(21,63,53);
    glVertex2f(-0.92, -0.52);
    glVertex2f(-0.92, -0.22);
    glVertex2f(-0.78, -0.52);

    glColor3ub(61,138,69);
    glVertex2f(-1.04, -0.39);
    glVertex2f(-0.92, -0.10);
    glVertex2f(-0.92, -0.39);

    glColor3ub(21,63,53);
    glVertex2f(-0.92, -0.39);
    glVertex2f(-0.92, -0.10);
    glVertex2f(-0.81, -0.39);

    glColor3ub(61,138,69);
    glVertex2f(-1.01, -0.24);
    glVertex2f(-0.92, 0.02);
    glVertex2f(-0.92, -0.24);

    glColor3ub(21,63,53);
    glVertex2f(-0.92, -0.24);
    glVertex2f(-0.92, 0.02);
    glVertex2f(-0.83, -0.24);
    //t10L
    glColor3ub(61,138,69);
    glVertex2f(-0.41, -0.51);
    glVertex2f(-0.27, -0.20);
    glVertex2f(-0.27, -0.51);

    glColor3ub(21,63,53);
    glVertex2f(-0.27, -0.51);
    glVertex2f(-0.27, -0.20);
    glVertex2f(-0.13, -0.51);

    glColor3ub(61,138,69);
    glVertex2f(-0.39, -0.37);
    glVertex2f(-0.27, -0.07);
    glVertex2f(-0.27, -0.37);

    glColor3ub(21,63,53);
    glVertex2f(-0.27, -0.37);
    glVertex2f(-0.27, -0.07);
    glVertex2f(-0.16, -0.37);

    glColor3ub(61,138,69);
    glVertex2f(-0.36, -0.21);
    glVertex2f(-0.27, 0.06);
    glVertex2f(-0.27, -0.21);

    glColor3ub(21,63,53);
    glVertex2f(-0.27, -0.21);
    glVertex2f(-0.27, 0.06);
    glVertex2f(-0.18, -0.21);
    //t11L
    glColor3ub(68,147,74);
    glVertex2f(-0.24, -0.52);
    glVertex2f(0.00, -0.10);
    glVertex2f(0.00, -0.52);

    glColor3ub(21,63,53);
    glVertex2f(0.00, -0.52);
    glVertex2f(0.00, -0.10);
    glVertex2f(0.24, -0.52);

    glColor3ub(68,147,74);
    glVertex2f(-0.20, -0.30);
    glVertex2f(0.00, 0.10);
    glVertex2f(0.00, -0.30);

    glColor3ub(21,63,53);
    glVertex2f(0.00, -0.30);
    glVertex2f(0.00, 0.10);
    glVertex2f(0.20, -0.30);

    glColor3ub(68,147,74);
    glVertex2f(-0.15, -0.08);
    glVertex2f(0.00, 0.30);
    glVertex2f(0.00, -0.08);

    glColor3ub(21,63,53);
    glVertex2f(0.00, -0.08);
    glVertex2f(0.00, 0.30);
    glVertex2f(0.15, -0.08);
    //t12L
    glColor3ub(61,138,69);
    glVertex2f(0.23, -0.51);
    glVertex2f(0.38, -0.19);
    glVertex2f(0.38, -0.51);

    glColor3ub(21,63,53);
    glVertex2f(0.38, -0.51);
    glVertex2f(0.38, -0.19);
    glVertex2f(0.53, -0.51);

    glColor3ub(61,138,69);
    glVertex2f(0.26, -0.36);
    glVertex2f(0.38, -0.05);
    glVertex2f(0.38, -0.36);

    glColor3ub(21,63,53);
    glVertex2f(0.38, -0.36);
    glVertex2f(0.38, -0.05);
    glVertex2f(0.50, -0.36);

    glColor3ub(61,138,69);
    glVertex2f(0.29, -0.20);
    glVertex2f(0.38, 0.08);
    glVertex2f(0.38, -0.20);

    glColor3ub(21,63,53);
    glVertex2f(0.38, -0.20);
    glVertex2f(0.38, 0.08);
    glVertex2f(0.47, -0.20);
    //t13L
    glColor3ub(61,138,69);
    glVertex2f(0.80, -0.53);
    glVertex2f(0.93, -0.25);
    glVertex2f(0.93, -0.53);

    glColor3ub(21,63,53);
    glVertex2f(0.93, -0.53);
    glVertex2f(0.93, -0.25);
    glVertex2f(1.06, -0.53);

    glColor3ub(61,138,69);
    glVertex2f(0.82, -0.40);
    glVertex2f(0.93, -0.13);
    glVertex2f(0.93, -0.40);

    glColor3ub(21,63,53);
    glVertex2f(0.93, -0.40);
    glVertex2f(0.93, -0.13);
    glVertex2f(1.04, -0.40);

    glColor3ub(61,138,69);
    glVertex2f(0.85, -0.27);
    glVertex2f(0.93, -0.02);
    glVertex2f(0.93, -0.27);

    glColor3ub(21,63,53);
    glVertex2f(0.93, -0.27);
    glVertex2f(0.93, -0.02);
    glVertex2f(1.01, -0.27);
    glEnd();

    //t9L
    drawCircle(-0.5, -0.33, 0.13, 44, 102, 44);
    drawCircle(-0.61, -0.39, 0.098, 44, 102, 44);
    drawCircle(-0.39, -0.39, 0.098, 44, 102, 44);

    glBegin(GL_TRIANGLES);
    //t15L
    glColor3ub(61,138,69);
    glVertex2f(-0.69, -0.56);
    glVertex2f(-0.55, -0.27);
    glVertex2f(-0.55, -0.56);

    glColor3ub(21,63,53);
    glVertex2f(-0.55, -0.56);
    glVertex2f(-0.55, -0.27);
    glVertex2f(-0.41, -0.56);

    glColor3ub(61,138,69);
    glVertex2f(-0.67, -0.41);
    glVertex2f(-0.55, -0.14);
    glVertex2f(-0.55, -0.41);

    glColor3ub(21,63,53);
    glVertex2f(-0.55, -0.41);
    glVertex2f(-0.55, -0.14);
    glVertex2f(-0.44, -0.41);

    glColor3ub(61,138,69);
    glVertex2f(-0.64, -0.27);
    glVertex2f(-0.55, -0.02);
    glVertex2f(-0.55, -0.27);

    glColor3ub(21,63,53);
    glVertex2f(-0.55, -0.27);
    glVertex2f(-0.55, -0.02);
    glVertex2f(-0.46, -0.27);
    //t17L
    glColor3ub(61,138,69);
    glVertex2f(0.43, -0.56);
    glVertex2f(0.57, -0.27);
    glVertex2f(0.57, -0.56);

    glColor3ub(21,63,53);
    glVertex2f(0.57, -0.56);
    glVertex2f(0.57, -0.27);
    glVertex2f(0.71, -0.56);

    glColor3ub(61,138,69);
    glVertex2f(0.46, -0.41);
    glVertex2f(0.57, -0.14);
    glVertex2f(0.57, -0.41);

    glColor3ub(21,63,53);
    glVertex2f(0.57, -0.41);
    glVertex2f(0.57, -0.14);
    glVertex2f(0.69, -0.41);

    glColor3ub(61,138,69);
    glVertex2f(0.48, -0.27);
    glVertex2f(0.57, -0.02);
    glVertex2f(0.57, -0.27);

    glColor3ub(21,63,53);
    glVertex2f(0.57, -0.27);
    glVertex2f(0.57, -0.02);
    glVertex2f(0.66, -0.27);
    glEnd();

    //t14L
    drawCircle(-0.74, -0.43, 0.13, 44, 102, 44);
    drawCircle(-0.85, -0.49, 0.098, 44, 102, 44);
    drawCircle(-0.63, -0.49, 0.098, 44, 102, 44);
    //t16L
    drawCircle(0.21, -0.45, 0.12, 44, 102, 44);
    drawCircle(0.11, -0.51, 0.09, 44, 102, 44);
    drawCircle(0.31, -0.51, 0.09, 44, 102, 44);
    //t18L
    drawCircle(0.84, -0.48, 0.11, 44, 102, 44);
    drawCircle(0.75, -0.53, 0.083, 44, 102, 44);
    drawCircle(0.93, -0.53, 0.083, 44, 102, 44);


    glBegin(GL_QUADS);
    glColor3ub(50,160,220);
    //river1 far left
    glVertex2f(-1.0, -0.80);
    glVertex2f(-0.5, -0.76);
    glVertex2f(-0.5, -0.93);
    glVertex2f(-1.0, -0.97);

    //river2 middle left
    glVertex2f(-0.5, -0.76);
    glVertex2f(0.0, -0.81);
    glVertex2f(0.0, -0.98);
    glVertex2f(-0.5, -0.93);

    //river3 middle right
    glVertex2f(0.0, -0.81);
    glVertex2f(0.5, -0.77);
    glVertex2f(0.5, -0.92);
    glVertex2f(0.0, -0.96);

    //river4 far right
    glVertex2f(0.5, -0.77);
    glVertex2f(1.0, -0.81);
    glVertex2f(1.0, -0.96);
    glVertex2f(0.5, -0.92);
    glEnd();

    //river shadow
    glBegin(GL_QUADS);
    glColor3ub(105, 72, 36);
    glVertex2f(-1.00, -0.80);
    glVertex2f(-0.50, -0.76);
    glVertex2f(-0.50, -0.79);
    glVertex2f(-1.00, -0.83);

    glVertex2f(-0.50, -0.76);
    glVertex2f(0.00, -0.81);
    glVertex2f(0.00, -0.84);
    glVertex2f(-0.50, -0.79);

     glVertex2f(0.00, -0.81);
    glVertex2f(0.50, -0.77);
    glVertex2f(0.50, -0.80);
    glVertex2f(0.00, -0.84);

    glVertex2f(0.50, -0.77);
    glVertex2f(1.00, -0.81);
    glVertex2f(1.00, -0.84);
    glVertex2f(0.50, -0.80);


    glEnd();
}
// ==========================================

// ==========================================
// SCENE 2 - The First Footprints


void display2(){


    glBegin(GL_QUADS);
    //sky part 1
    glColor3ub(70,150,230);
    glVertex2f(-1.00, 1.00);
    glVertex2f(1.00, 1.00);
    glColor3ub(135,206,235);
    glVertex2f(1.00, 0.60);
    glVertex2f(-1.00, 0.60);
    //sky part 2
    glColor3ub(135,206,235);
    glVertex2f(-1.00, 0.60);
    glVertex2f(1.00, 0.60);
    glColor3ub(180,225,245);
    glVertex2f(1.00, 0.20);
    glVertex2f(-1.00, 0.20);
    //sky part 3
    glColor3ub(180,225,245);
    glVertex2f(-1.00, 0.20);
    glVertex2f(1.00, 0.20);
    glColor3ub(225,240,240);
    glVertex2f(1.00, -0.60);
    glVertex2f(-1.00, -0.60);
    glEnd();

    //Sun (higher than scene 1)
    glPushMatrix();
    glTranslatef(sun3*0.41, sun3*0.27, 0);
    drawCircle(-0.82, 0.50, 0.09, 255,235,90);
    glPopMatrix();

    //cloud1
    glPushMatrix();
    glTranslatef(c1x,0,0);
    drawCircle(-0.500, 0.800, 0.100, 255,255,255);
    drawCircle(-0.600, 0.800, 0.075, 255,255,255);
    drawCircle(-0.400, 0.800, 0.075, 255,255,255);
    glPopMatrix();

    //cloud2
    glPushMatrix();
    glTranslatef(c2x,0,0);
    drawCircle(0.500, 0.800, 0.100, 255,255,255);
    drawCircle(0.400, 0.800, 0.075, 255,255,255);
    drawCircle(0.600, 0.800, 0.075, 255,255,255);
    glPopMatrix();



    //hills
    glBegin(GL_QUADS);
    //hill piece 1
    glColor3ub(165,175,195);
    glVertex2f(-1.00, 0.02);
    glVertex2f(-0.84, 0.09);
    glVertex2f(-0.84, -0.60);
    glVertex2f(-1.00, -0.60);
    //hill piece 2
    glColor3ub(165,175,195);
    glVertex2f(-0.84, 0.09);
    glVertex2f(-0.71, 0.32);
    glVertex2f(-0.71, -0.60);
    glVertex2f(-0.84, -0.60);
    //hill piece 3
    glColor3ub(165,175,195);
    glVertex2f(-0.71, 0.32);
    glVertex2f(-0.57, 0.32);
    glVertex2f(-0.57, -0.60);
    glVertex2f(-0.71, -0.60);
    //hill piece 4
    glColor3ub(110,125,160);
    glVertex2f(-0.57, 0.32);
    glVertex2f(-0.43, 0.32);
    glVertex2f(-0.43, -0.60);
    glVertex2f(-0.57, -0.60);
    //hill piece 5
    glColor3ub(110,125,160);
    glVertex2f(-0.43, 0.32);
    glVertex2f(-0.23, -0.03);
    glVertex2f(-0.23, -0.60);
    glVertex2f(-0.43, -0.60);
    //hill piece 6
    glColor3ub(165,175,195);
    glVertex2f(-0.23, -0.03);
    glVertex2f(-0.21, 0.19);
    glVertex2f(-0.21, -0.60);
    glVertex2f(-0.23, -0.60);
    //hill piece 7
    glColor3ub(165,175,195);
    glVertex2f(-0.21, 0.19);
    glVertex2f(-0.14, 0.19);
    glVertex2f(-0.14, -0.60);
    glVertex2f(-0.21, -0.60);
    //hill piece 8
    glColor3ub(110,125,160);
    glVertex2f(-0.14, 0.19);
    glVertex2f(-0.08, 0.19);
    glVertex2f(-0.08, -0.60);
    glVertex2f(-0.14, -0.60);
    //hill piece 9
    glColor3ub(110,125,160);
    glVertex2f(-0.08, 0.19);
    glVertex2f(0.07, -0.03);
    glVertex2f(0.07, -0.60);
    glVertex2f(-0.08, -0.60);
    //hill piece 10
    glColor3ub(165,175,195);
    glVertex2f(0.07, -0.03);
    glVertex2f(0.13, 0.52);
    glVertex2f(0.13, -0.60);
    glVertex2f(0.07, -0.60);
    //hill piece 11
    glColor3ub(165,175,195);
    glVertex2f(0.13, 0.52);
    glVertex2f(0.37, 0.52);
    glVertex2f(0.37, -0.60);
    glVertex2f(0.13, -0.60);
    //hill piece 12
    glColor3ub(110,125,160);
    glVertex2f(0.37, 0.52);
    glVertex2f(0.61, 0.52);
    glVertex2f(0.61, -0.60);
    glVertex2f(0.37, -0.60);
    //hill piece 13
    glColor3ub(110,125,160);
    glVertex2f(0.61, 0.52);
    glVertex2f(0.75, 0.46);
    glVertex2f(0.75, -0.60);
    glVertex2f(0.61, -0.60);
    //hill piece 14
    glColor3ub(110,125,160);
    glVertex2f(0.75, 0.46);
    glVertex2f(0.81, 0.16);
    glVertex2f(0.81, -0.60);
    glVertex2f(0.75, -0.60);
    //hill piece 15
    glColor3ub(165,175,195);
    glVertex2f(0.81, 0.16);
    glVertex2f(0.91, 0.16);
    glVertex2f(0.91, -0.60);
    glVertex2f(0.81, -0.60);
    //hill piece 16
    glColor3ub(110,125,160);
    glVertex2f(0.91, 0.16);
    glVertex2f(1.00, 0.15);
    glVertex2f(1.00, -0.60);
    glVertex2f(0.91, -0.60);
    glEnd();

     //birds
    glPushMatrix();
    glTranslatef(birdx, birdy, 0);
    glLineWidth(2);
    glColor3ub(45,45,60);
    //bird1
    glBegin(GL_LINE_STRIP);
    glVertex2f(-0.735, 0.560 + wing);
    glVertex2f(-0.700, 0.550);
    glVertex2f(-0.665, 0.560 + wing);
    glEnd();
    //bird2
    glBegin(GL_LINE_STRIP);
    glVertex2f(-0.585, 0.640 + wing);
    glVertex2f(-0.550, 0.630);
    glVertex2f(-0.515, 0.640 + wing);
    glEnd();
    //bird3
    glBegin(GL_LINE_STRIP);
    glVertex2f(0.615, 0.560 + wing);
    glVertex2f(0.650, 0.550);
    glVertex2f(0.685, 0.560 + wing);
    glEnd();
    glPopMatrix();

    //land
    glBegin(GL_QUADS);
    glColor3ub(150,200,80);
    glVertex2f(-1.00, -0.60);
    glVertex2f(1.00, -0.60);
    glColor3ub(95,170,65);
    glVertex2f(1.00, -0.80);
    glVertex2f(-1.00, -0.80);
    glVertex2f(-1.00, -0.80);
    glVertex2f(1.00, -0.80);
    glColor3ub(55,130,55);
    glVertex2f(1.00, -1.00);
    glVertex2f(-1.00, -1.00);
    glEnd();

    //ground shadows (shorter, sun is higher)
    glPushMatrix();
    glScalef(1.0, 0.25, 1.0);
    drawCircle(-0.480, -2.560, 0.140, 80,135,60);
    drawCircle(-0.240, -2.560, 0.130, 80,135,60);
    drawCircle(0.410, -2.560, 0.130, 80,135,60);
    drawCircle(0.040, -2.800, 0.210, 80,135,60);
    drawCircle(0.240, -2.960, 0.130, 80,135,60);
    drawCircle(-0.730, -2.640, 0.200, 80,135,60);
    drawCircle(0.770, -2.640, 0.200, 80,135,60);
    glPopMatrix();


     // SCENE 2 ALL BARKS
    glBegin(GL_QUADS);
    //t1B
    glColor3ub(154,90,46);
    glVertex2f(-0.98, -0.45);   //top left
    glVertex2f(-0.95, -0.45);   //top right
    glVertex2f(-0.95, -0.66);   //bottom right
    glVertex2f(-0.98, -0.66);   //bottom left
    glColor3ub(94,54,32);
    glVertex2f(-0.95, -0.45);
    glVertex2f(-0.92, -0.45);
    glVertex2f(-0.92, -0.66);
    glVertex2f(-0.95, -0.66);
    //t2B
    glColor3ub(154,90,46);
    glVertex2f(-0.68, -0.45);
    glVertex2f(-0.65, -0.45);
    glVertex2f(-0.65, -0.66);
    glVertex2f(-0.68, -0.66);
    glColor3ub(94,54,32);
    glVertex2f(-0.65, -0.45);
    glVertex2f(-0.62, -0.45);
    glVertex2f(-0.62, -0.66);
    glVertex2f(-0.65, -0.66);
    //t3B
    glColor3ub(154,90,46);
    glVertex2f(-0.37, -0.45);
    glVertex2f(-0.34, -0.45);
    glVertex2f(-0.34, -0.66);
    glVertex2f(-0.37, -0.66);
    glColor3ub(94,54,32);
    glVertex2f(-0.34, -0.45);
    glVertex2f(-0.31, -0.45);
    glVertex2f(-0.31, -0.66);
    glVertex2f(-0.34, -0.66);
    //t4B
    glColor3ub(154,90,46);
    glVertex2f(-0.05, -0.45);
    glVertex2f(-0.02, -0.45);
    glVertex2f(-0.02, -0.66);
    glVertex2f(-0.05, -0.66);
    glColor3ub(94,54,32);
    glVertex2f(-0.02, -0.45);
    glVertex2f(0.01, -0.45);
    glVertex2f(0.01, -0.66);
    glVertex2f(-0.02, -0.66);
    //t5B
    glColor3ub(154,90,46);
    glVertex2f(0.28, -0.45);
    glVertex2f(0.31, -0.45);
    glVertex2f(0.31, -0.66);
    glVertex2f(0.28, -0.66);
    glColor3ub(94,54,32);
    glVertex2f(0.31, -0.45);
    glVertex2f(0.34, -0.45);
    glVertex2f(0.34, -0.66);
    glVertex2f(0.31, -0.66);
    //t6B
    glColor3ub(154,90,46);
    glVertex2f(0.61, -0.45);
    glVertex2f(0.64, -0.45);
    glVertex2f(0.64, -0.66);
    glVertex2f(0.61, -0.66);
    glColor3ub(94,54,32);
    glVertex2f(0.64, -0.45);
    glVertex2f(0.67, -0.45);
    glVertex2f(0.67, -0.66);
    glVertex2f(0.64, -0.66);
    //t7B
    glColor3ub(154,90,46);
    glVertex2f(0.93, -0.45);
    glVertex2f(0.96, -0.45);
    glVertex2f(0.96, -0.66);
    glVertex2f(0.93, -0.66);
    glColor3ub(94,54,32);
    glVertex2f(0.96, -0.45);
    glVertex2f(0.99, -0.45);
    glVertex2f(0.99, -0.66);
    glVertex2f(0.96, -0.66);
    //t9B
    glColor3ub(154,90,46);
    glVertex2f(-0.54, -0.38);
    glVertex2f(-0.50, -0.38);
    glVertex2f(-0.50, -0.64);
    glVertex2f(-0.54, -0.64);
    glColor3ub(94,54,32);
    glVertex2f(-0.50, -0.38);
    glVertex2f(-0.46, -0.38);
    glVertex2f(-0.46, -0.64);
    glVertex2f(-0.50, -0.64);
    //t10B
    glColor3ub(154,90,46);
    glVertex2f(-0.30, -0.47);
    glVertex2f(-0.27, -0.47);
    glVertex2f(-0.27, -0.64);
    glVertex2f(-0.30, -0.64);
    glColor3ub(94,54,32);
    glVertex2f(-0.27, -0.47);
    glVertex2f(-0.24, -0.47);
    glVertex2f(-0.24, -0.64);
    glVertex2f(-0.27, -0.64);
    //t11B
    glColor3ub(154,90,46);
    glVertex2f(-0.03, -0.45);
    glVertex2f(0.00, -0.45);
    glVertex2f(0.00, -0.70);
    glVertex2f(-0.03, -0.70);
    glColor3ub(94,54,32);
    glVertex2f(0.00, -0.45);
    glVertex2f(0.03, -0.45);
    glVertex2f(0.03, -0.70);
    glVertex2f(0.00, -0.70);
    //t12B
    glColor3ub(154,90,46);
    glVertex2f(0.35, -0.46);
    glVertex2f(0.38, -0.46);
    glVertex2f(0.38, -0.64);
    glVertex2f(0.35, -0.64);
    glColor3ub(94,54,32);
    glVertex2f(0.38, -0.46);
    glVertex2f(0.41, -0.46);
    glVertex2f(0.41, -0.64);
    glVertex2f(0.38, -0.64);
    //t17B
    glColor3ub(154,90,46);
    glVertex2f(0.17, -0.50);
    glVertex2f(0.21, -0.50);
    glVertex2f(0.21, -0.74);
    glVertex2f(0.17, -0.74);
    glColor3ub(94,54,32);
    glVertex2f(0.21, -0.50);
    glVertex2f(0.25, -0.50);
    glVertex2f(0.25, -0.74);
    glVertex2f(0.21, -0.74);
    glEnd();

//SCENE 2 LEAVES
    glBegin(GL_TRIANGLES);
    //t1L
    glColor3ub(105,160,125);
    glVertex2f(-1.18, -0.48);   //bottom left
    glVertex2f(-0.95, 0.09);   //top
    glVertex2f(-0.95, -0.48);   //bottom right

    glColor3ub(70,120,100);
    glVertex2f(-0.95, -0.48);
    glVertex2f(-0.95, 0.09);
    glVertex2f(-0.72, -0.48);

    glColor3ub(105,160,125);
    glVertex2f(-1.14, -0.22);
    glVertex2f(-0.95, 0.33);
    glVertex2f(-0.95, -0.22);

    glColor3ub(70,120,100);
    glVertex2f(-0.95, -0.22);
    glVertex2f(-0.95, 0.33);
    glVertex2f(-0.76, -0.22);

    glColor3ub(105,160,125);
    glVertex2f(-1.09, 0.06);
    glVertex2f(-0.95, 0.56);
    glVertex2f(-0.95, 0.06);

    glColor3ub(70,120,100);
    glVertex2f(-0.95, 0.06);
    glVertex2f(-0.95, 0.56);
    glVertex2f(-0.81, 0.06);
    //t2L
    glColor3ub(105,160,125);
    glVertex2f(-0.88, -0.48);
    glVertex2f(-0.65, 0.04);
    glVertex2f(-0.65, -0.48);

    glColor3ub(70,120,100);
    glVertex2f(-0.65, -0.48);
    glVertex2f(-0.65, 0.04);
    glVertex2f(-0.42, -0.48);

    glColor3ub(105,160,125);
    glVertex2f(-0.84, -0.25);
    glVertex2f(-0.65, 0.25);
    glVertex2f(-0.65, -0.25);

    glColor3ub(70,120,100);
    glVertex2f(-0.65, -0.25);
    glVertex2f(-0.65, 0.25);
    glVertex2f(-0.46, -0.25);

    glColor3ub(105,160,125);
    glVertex2f(-0.79, 0.01);
    glVertex2f(-0.65, 0.46);
    glVertex2f(-0.65, 0.01);

    glColor3ub(70,120,100);
    glVertex2f(-0.65, 0.01);
    glVertex2f(-0.65, 0.46);
    glVertex2f(-0.51, 0.01);
    //t3L
    glColor3ub(105,160,125);
    glVertex2f(-0.57, -0.48);
    glVertex2f(-0.34, 0.13);
    glVertex2f(-0.34, -0.48);

    glColor3ub(70,120,100);
    glVertex2f(-0.34, -0.48);
    glVertex2f(-0.34, 0.13);
    glVertex2f(-0.11, -0.48);

    glColor3ub(105,160,125);
    glVertex2f(-0.53, -0.21);
    glVertex2f(-0.34, 0.38);
    glVertex2f(-0.34, -0.21);

    glColor3ub(70,120,100);
    glVertex2f(-0.34, -0.21);
    glVertex2f(-0.34, 0.38);
    glVertex2f(-0.15, -0.21);

    glColor3ub(105,160,125);
    glVertex2f(-0.48, 0.09);
    glVertex2f(-0.34, 0.62);
    glVertex2f(-0.34, 0.09);

    glColor3ub(70,120,100);
    glVertex2f(-0.34, 0.09);
    glVertex2f(-0.34, 0.62);
    glVertex2f(-0.20, 0.09);
    //t4L
    glColor3ub(105,160,125);
    glVertex2f(-0.25, -0.48);
    glVertex2f(-0.02, 0.07);
    glVertex2f(-0.02, -0.48);

    glColor3ub(70,120,100);
    glVertex2f(-0.02, -0.48);
    glVertex2f(-0.02, 0.07);
    glVertex2f(0.21, -0.48);

    glColor3ub(105,160,125);
    glVertex2f(-0.21, -0.23);
    glVertex2f(-0.02, 0.30);
    glVertex2f(-0.02, -0.23);

    glColor3ub(70,120,100);
    glVertex2f(-0.02, -0.23);
    glVertex2f(-0.02, 0.30);
    glVertex2f(0.17, -0.23);

    glColor3ub(105,160,125);
    glVertex2f(-0.16, 0.04);
    glVertex2f(-0.02, 0.52);
    glVertex2f(-0.02, 0.04);

    glColor3ub(70,120,100);
    glVertex2f(-0.02, 0.04);
    glVertex2f(-0.02, 0.52);
    glVertex2f(0.12, 0.04);
    //t5L
    glColor3ub(105,160,125);
    glVertex2f(0.08, -0.48);
    glVertex2f(0.31, 0.11);
    glVertex2f(0.31, -0.48);

    glColor3ub(70,120,100);
    glVertex2f(0.31, -0.48);
    glVertex2f(0.31, 0.11);
    glVertex2f(0.54, -0.48);

    glColor3ub(105,160,125);
    glVertex2f(0.12, -0.21);
    glVertex2f(0.31, 0.36);
    glVertex2f(0.31, -0.21);

    glColor3ub(70,120,100);
    glVertex2f(0.31, -0.21);
    glVertex2f(0.31, 0.36);
    glVertex2f(0.50, -0.21);

    glColor3ub(105,160,125);
    glVertex2f(0.17, 0.08);
    glVertex2f(0.31, 0.60);
    glVertex2f(0.31, 0.08);

    glColor3ub(70,120,100);
    glVertex2f(0.31, 0.08);
    glVertex2f(0.31, 0.60);
    glVertex2f(0.45, 0.08);
    //t6L
    glColor3ub(105,160,125);
    glVertex2f(0.41, -0.48);
    glVertex2f(0.64, 0.05);
    glVertex2f(0.64, -0.48);

    glColor3ub(70,120,100);
    glVertex2f(0.64, -0.48);
    glVertex2f(0.64, 0.05);
    glVertex2f(0.87, -0.48);

    glColor3ub(105,160,125);
    glVertex2f(0.45, -0.24);
    glVertex2f(0.64, 0.27);
    glVertex2f(0.64, -0.24);

    glColor3ub(70,120,100);
    glVertex2f(0.64, -0.24);
    glVertex2f(0.64, 0.27);
    glVertex2f(0.83, -0.24);

    glColor3ub(105,160,125);
    glVertex2f(0.50, 0.02);
    glVertex2f(0.64, 0.48);
    glVertex2f(0.64, 0.02);

    glColor3ub(70,120,100);
    glVertex2f(0.64, 0.02);
    glVertex2f(0.64, 0.48);
    glVertex2f(0.78, 0.02);
    //t7L
    glColor3ub(105,160,125);
    glVertex2f(0.73, -0.48);
    glVertex2f(0.96, 0.10);
    glVertex2f(0.96, -0.48);

    glColor3ub(70,120,100);
    glVertex2f(0.96, -0.48);
    glVertex2f(0.96, 0.10);
    glVertex2f(1.19, -0.48);

    glColor3ub(105,160,125);
    glVertex2f(0.77, -0.22);
    glVertex2f(0.96, 0.35);
    glVertex2f(0.96, -0.22);

    glColor3ub(70,120,100);
    glVertex2f(0.96, -0.22);
    glVertex2f(0.96, 0.35);
    glVertex2f(1.15, -0.22);

    glColor3ub(105,160,125);
    glVertex2f(0.82, 0.07);
    glVertex2f(0.96, 0.58);
    glVertex2f(0.96, 0.07);

    glColor3ub(70,120,100);
    glVertex2f(0.96, 0.07);
    glVertex2f(0.96, 0.58);
    glVertex2f(1.10, 0.07);
    //t10L
    glColor3ub(80,160,70);
    glVertex2f(-0.41, -0.51);
    glVertex2f(-0.27, -0.20);
    glVertex2f(-0.27, -0.51);

    glColor3ub(30,90,55);
    glVertex2f(-0.27, -0.51);
    glVertex2f(-0.27, -0.20);
    glVertex2f(-0.13, -0.51);

    glColor3ub(80,160,70);
    glVertex2f(-0.38, -0.37);
    glVertex2f(-0.27, -0.07);
    glVertex2f(-0.27, -0.37);

    glColor3ub(30,90,55);
    glVertex2f(-0.27, -0.37);
    glVertex2f(-0.27, -0.07);
    glVertex2f(-0.16, -0.37);

    glColor3ub(80,160,70);
    glVertex2f(-0.36, -0.21);
    glVertex2f(-0.27, 0.06);
    glVertex2f(-0.27, -0.21);

    glColor3ub(30,90,55);
    glVertex2f(-0.27, -0.21);
    glVertex2f(-0.27, 0.06);
    glVertex2f(-0.18, -0.21);
    //t11L
    glColor3ub(95,175,75);
    glVertex2f(-0.24, -0.52);
    glVertex2f(0.00, -0.07);
    glVertex2f(0.00, -0.52);

    glColor3ub(30,90,55);
    glVertex2f(0.00, -0.52);
    glVertex2f(0.00, -0.07);
    glVertex2f(0.24, -0.52);

    glColor3ub(95,175,75);
    glVertex2f(-0.20, -0.32);
    glVertex2f(0.00, 0.12);
    glVertex2f(0.00, -0.32);

    glColor3ub(30,90,55);
    glVertex2f(0.00, -0.32);
    glVertex2f(0.00, 0.12);
    glVertex2f(0.20, -0.32);

    glColor3ub(95,175,75);
    glVertex2f(-0.15, -0.09);
    glVertex2f(0.00, 0.30);
    glVertex2f(0.00, -0.09);

    glColor3ub(30,90,55);
    glVertex2f(0.00, -0.09);
    glVertex2f(0.00, 0.30);
    glVertex2f(0.15, -0.09);
    //t12L
    glColor3ub(80,160,70);
    glVertex2f(0.23, -0.51);
    glVertex2f(0.38, -0.19);
    glVertex2f(0.38, -0.51);

    glColor3ub(30,90,55);
    glVertex2f(0.38, -0.51);
    glVertex2f(0.38, -0.19);
    glVertex2f(0.53, -0.51);

    glColor3ub(80,160,70);
    glVertex2f(0.26, -0.36);
    glVertex2f(0.38, -0.05);
    glVertex2f(0.38, -0.36);

    glColor3ub(30,90,55);
    glVertex2f(0.38, -0.36);
    glVertex2f(0.38, -0.05);
    glVertex2f(0.50, -0.36);

    glColor3ub(80,160,70);
    glVertex2f(0.29, -0.20);
    glVertex2f(0.38, 0.08);
    glVertex2f(0.38, -0.20);

    glColor3ub(30,90,55);
    glVertex2f(0.38, -0.20);
    glVertex2f(0.38, 0.08);
    glVertex2f(0.47, -0.20);
    glEnd();

    //t9L
    drawCircle(-0.5, -0.33, 0.13, 60, 140, 55);
    drawCircle(-0.611, -0.39, 0.098, 60, 140, 55);
    drawCircle(-0.39, -0.39, 0.098, 60, 140, 55);
    //t17L
    drawCircle(0.21, -0.45, 0.12, 60, 140, 55);
    drawCircle(0.108, -0.505, 0.09, 60, 140, 55);
    drawCircle(0.312, -0.505, 0.09, 60, 140, 55);

    //Left house
    glBegin(GL_QUADS);
    //chimney
    glColor3ub(82, 79, 79);
    glVertex2f(-0.63, -0.20);
    glVertex2f(-0.59, -0.20);
    glVertex2f(-0.59, -0.38);
    glVertex2f(-0.63, -0.38);
    //wall lit side
    glColor3ub(245,225,180);
    glVertex2f(-0.90, -0.40);
    glVertex2f(-0.75, -0.40);
    glVertex2f(-0.75, -0.67);
    glVertex2f(-0.90, -0.67);
    //wall shadow side
    glColor3ub(215,190,145);
    glVertex2f(-0.75, -0.40);
    glVertex2f(-0.60, -0.40);
    glVertex2f(-0.60, -0.67);
    glVertex2f(-0.75, -0.67);
    //door
    glColor3ub(110,70,40);
    glVertex2f(-0.78, -0.52);
    glVertex2f(-0.72, -0.52);
    glVertex2f(-0.72, -0.67);
    glVertex2f(-0.78, -0.67);
    //left window
    glColor3ub(150,210,250);
    glVertex2f(-0.87, -0.44);
    glVertex2f(-0.82, -0.44);
    glVertex2f(-0.82, -0.50);
    glVertex2f(-0.87, -0.50);
    //right window
    glVertex2f(-0.68, -0.44);
    glVertex2f(-0.63, -0.44);
    glVertex2f(-0.63, -0.50);
    glVertex2f(-0.68, -0.50);
    glEnd();

    glBegin(GL_TRIANGLES);
    //roof lit side
    glColor3ub(190,65,50);
    glVertex2f(-0.95, -0.40);
    glVertex2f(-0.75, -0.20);
    glVertex2f(-0.75, -0.40);
    //roof shadow side
    glColor3ub(145,40,35);
    glVertex2f(-0.75, -0.40);
    glVertex2f(-0.75, -0.20);
    glVertex2f(-0.55, -0.40);
    glEnd();

    //smoke left
    glPushMatrix();
    glTranslatef(-0.61+p1*0.06, -0.14+p1*0.18, 0);
    glScalef(sr1, sr1, 1);
    drawCircle(0, 0, 0.06, sc1, sc1, sc1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.61+p2*0.06, -0.14+p2*0.18, 0);
    glScalef(sr2, sr2, 1);
    drawCircle(0, 0, 0.06, sc2, sc2, sc2);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.61+p3*0.06, -0.14+p3*0.18, 0);
    glScalef(sr3, sr3, 1);
    drawCircle(0, 0, 0.06, sc3, sc3, sc3);
    glPopMatrix();




    //Right house
    glBegin(GL_QUADS);
    //chimney
    glColor3ub(82, 79, 79);
    glVertex2f(0.83, -0.20);
    glVertex2f(0.87, -0.20);
    glVertex2f(0.87, -0.38);
    glVertex2f(0.83, -0.38);

    glColor3ub(245,225,180);
    glVertex2f(0.60, -0.40);
    glVertex2f(0.75, -0.40);
    glVertex2f(0.75, -0.67);
    glVertex2f(0.60, -0.67);
    //wall shadow side
    glColor3ub(215,190,145);
    glVertex2f(0.75, -0.40);
    glVertex2f(0.90, -0.40);
    glVertex2f(0.90, -0.67);
    glVertex2f(0.75, -0.67);
    //door
    glColor3ub(110,70,40);
    glVertex2f(0.72, -0.52);
    glVertex2f(0.78, -0.52);
    glVertex2f(0.78, -0.67);
    glVertex2f(0.72, -0.67);
    //left window
    glColor3ub(150,210,250);
    glVertex2f(0.63, -0.44);
    glVertex2f(0.68, -0.44);
    glVertex2f(0.68, -0.50);
    glVertex2f(0.63, -0.50);
    //right window
    glVertex2f(0.82, -0.44);
    glVertex2f(0.87, -0.44);
    glVertex2f(0.87, -0.50);
    glVertex2f(0.82, -0.50);
    glEnd();

    glBegin(GL_TRIANGLES);
    //roof lit side
    glColor3ub(190,65,50);
    glVertex2f(0.55, -0.40);
    glVertex2f(0.75, -0.20);
    glVertex2f(0.75, -0.40);
    //roof shadow side
    glColor3ub(145,40,35);
    glVertex2f(0.75, -0.40);
    glVertex2f(0.75, -0.20);
    glVertex2f(0.95, -0.40);
    glEnd();

    //smoke right
    glPushMatrix();
    glTranslatef(0.85+p1*0.06, -0.14+p1*0.18, 0);
    glScalef(sr1, sr1, 1);
    drawCircle(0, 0, 0.06, sc1, sc1, sc1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.85+p2*0.06, -0.14+p2*0.18, 0);
    glScalef(sr2, sr2, 1);
    drawCircle(0, 0, 0.06, sc2, sc2, sc2);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.85+p3*0.06, -0.14+p3*0.18, 0);
    glScalef(sr3, sr3, 1);
    drawCircle(0, 0, 0.06, sc3, sc3, sc3);
    glPopMatrix();



    //river
    glBegin(GL_QUADS);
    glColor3ub(50,160,220);
    //part 1
    glVertex2f(-1.00, -0.80);
    glVertex2f(-0.50, -0.76);
    glVertex2f(-0.50, -0.93);
    glVertex2f(-1.00, -0.97);
    //part 2
    glVertex2f(-0.50, -0.76);
    glVertex2f(0.00, -0.81);
    glVertex2f(0.00, -0.98);
    glVertex2f(-0.50, -0.93);
    //part 3
    glVertex2f(0.00, -0.81);
    glVertex2f(0.50, -0.77);
    glVertex2f(0.50, -0.93);
    glVertex2f(0.00, -0.98);
    //part 4
    glVertex2f(0.50, -0.77);
    glVertex2f(1.00, -0.81);
    glVertex2f(1.00, -0.97);
    glVertex2f(0.50, -0.93);
    glEnd();


    //river bank
    glBegin(GL_QUADS);
    glColor3ub(120,85,45);
    //part 1
    glVertex2f(-1.00, -0.80);
    glVertex2f(-0.50, -0.76);
    glVertex2f(-0.50, -0.79);
    glVertex2f(-1.00, -0.83);
    //part 2
    glVertex2f(-0.50, -0.76);
    glVertex2f(0.00, -0.81);
    glVertex2f(0.00, -0.84);
    glVertex2f(-0.50, -0.79);
    //part 3
    glVertex2f(0.00, -0.81);
    glVertex2f(0.50, -0.77);
    glVertex2f(0.50, -0.80);
    glVertex2f(0.00, -0.84);
    //part 4
    glVertex2f(0.50, -0.77);
    glVertex2f(1.00, -0.81);
    glVertex2f(1.00, -0.84);
    glVertex2f(0.50, -0.80);
    glEnd();

    glFlush();

}



// ==========================================

// ==========================================
// SCENE 3 - The Cost of Progress
// ==========================================
void display3() {


/*
    glBegin(GL_QUADS);

    // sky
    glColor3ub(173, 216, 230);
    glVertex2f(-1,-0.8);
    glVertex2f(1,-0.8);
    glVertex2f(1,1);
    glVertex2f(-1,1);
    glEnd();
*/

    // Sky background

    glBegin(GL_QUADS);

    if(dayNight == 0)
    {
        //glColor3ub(70, 150, 220);
        //upper sky
    glColor3ub(90,127,192);
    glVertex2f(-1.0, 1.0);  //top left
    glVertex2f(1.0, 1.0);   //right
    glColor3ub(157,184,224);
    glVertex2f(1.0, 0.6);    //bottom right
    glVertex2f(-1.0, 0.6);   //left

    //middle sky
    glColor3ub(157,184,224);
    glVertex2f(-1.0, 0.6);
    glVertex2f(1.0, 0.6);
    glColor3ub(246,198,189);
    glVertex2f(1.0, -1);
    glVertex2f(-1.0, -1);
    }
    else
    {
        glColor3ub(10, 20, 65);
        glVertex2f(-1, -1);
        glVertex2f(1, -1);
        glVertex2f(1, 1);
        glVertex2f(-1, 1);
    }



    glEnd();


    //hills
    glBegin(GL_QUADS);
    //hill piece 1
    glColor3ub(165,175,195);
    glVertex2f(-1.00, 0.02);
    glVertex2f(-0.84, 0.09);
    glVertex2f(-0.84, -0.60);
    glVertex2f(-1.00, -0.60);
    //hill piece 2
    glColor3ub(165,175,195);
    glVertex2f(-0.84, 0.09);
    glVertex2f(-0.71, 0.32);
    glVertex2f(-0.71, -0.60);
    glVertex2f(-0.84, -0.60);
    //hill piece 3
    glColor3ub(165,175,195);
    glVertex2f(-0.71, 0.32);
    glVertex2f(-0.57, 0.32);
    glVertex2f(-0.57, -0.60);
    glVertex2f(-0.71, -0.60);
    //hill piece 4
    glColor3ub(110,125,160);
    glVertex2f(-0.57, 0.32);
    glVertex2f(-0.43, 0.32);
    glVertex2f(-0.43, -0.60);
    glVertex2f(-0.57, -0.60);
    //hill piece 5
    glColor3ub(110,125,160);
    glVertex2f(-0.43, 0.32);
    glVertex2f(-0.23, -0.03);
    glVertex2f(-0.23, -0.60);
    glVertex2f(-0.43, -0.60);
    //hill piece 6
    glColor3ub(165,175,195);
    glVertex2f(-0.23, -0.03);
    glVertex2f(-0.21, 0.19);
    glVertex2f(-0.21, -0.60);
    glVertex2f(-0.23, -0.60);
    //hill piece 7
    glColor3ub(165,175,195);
    glVertex2f(-0.21, 0.19);
    glVertex2f(-0.14, 0.19);
    glVertex2f(-0.14, -0.60);
    glVertex2f(-0.21, -0.60);
    //hill piece 8
    glColor3ub(110,125,160);
    glVertex2f(-0.14, 0.19);
    glVertex2f(-0.08, 0.19);
    glVertex2f(-0.08, -0.60);
    glVertex2f(-0.14, -0.60);
    //hill piece 9
    glColor3ub(110,125,160);
    glVertex2f(-0.08, 0.19);
    glVertex2f(0.07, -0.03);
    glVertex2f(0.07, -0.60);
    glVertex2f(-0.08, -0.60);
    //hill piece 10
    glColor3ub(165,175,195);
    glVertex2f(0.07, -0.03);
    glVertex2f(0.13, 0.52);
    glVertex2f(0.13, -0.60);
    glVertex2f(0.07, -0.60);
    //hill piece 11
    glColor3ub(165,175,195);
    glVertex2f(0.13, 0.52);
    glVertex2f(0.37, 0.52);
    glVertex2f(0.37, -0.60);
    glVertex2f(0.13, -0.60);
    //hill piece 12
    glColor3ub(110,125,160);
    glVertex2f(0.37, 0.52);
    glVertex2f(0.61, 0.52);
    glVertex2f(0.61, -0.60);
    glVertex2f(0.37, -0.60);
    //hill piece 13
    glColor3ub(110,125,160);
    glVertex2f(0.61, 0.52);
    glVertex2f(0.75, 0.46);
    glVertex2f(0.75, -0.60);
    glVertex2f(0.61, -0.60);
    //hill piece 14
    glColor3ub(110,125,160);
    glVertex2f(0.75, 0.46);
    glVertex2f(0.81, 0.16);
    glVertex2f(0.81, -0.60);
    glVertex2f(0.75, -0.60);
    //hill piece 15
    glColor3ub(165,175,195);
    glVertex2f(0.81, 0.16);
    glVertex2f(0.91, 0.16);
    glVertex2f(0.91, -0.60);
    glVertex2f(0.81, -0.60);
    //hill piece 16
    glColor3ub(110,125,160);
    glVertex2f(0.91, 0.16);
    glVertex2f(1.00, 0.15);
    glVertex2f(1.00, -0.60);
    glVertex2f(0.91, -0.60);
    glEnd();



 /*   // Sun

    if(dayNight == 0)
    {
        drawCircle(sunX, 0.78, 0.09, 255, 230, 0);
    }

    // Moon

    if(dayNight == 1)
    {
        drawCircle(moonX, 0.78, 0.07, 255, 255, 255);
    }
*/

    // Sun continues from the position reached in Scene 2.
    drawCircle(laterSunX, laterSunY, 0.09, 255, 235, 90);
    // SKY COLOUR CHANGE: adjust the sky colours when laterSunX passes
    // the middle of the screen (around 0.0), then again near the right side.

    //grass
     drawCircle(-0.9,-0.65,0.2,34, 139, 34);
     drawCircle(0.05,-0.65,0.2,34, 139, 34);
     drawCircle(0.3,-0.65,0.2,34, 139, 34);




     // SKY
/*
    glBegin(GL_QUADS);

    glColor3ub(173,216,230);

    glVertex2f(-1,-0.8);
    glVertex2f(1,-0.8);
    glVertex2f(1,1);
    glVertex2f(-1,1);

    glEnd();
*/

    // GRASS

    drawCircle(-0.9,-0.65,0.2,24, 107, 28);
    drawCircle(0.05,-0.65,0.2,24, 107, 28);
    drawCircle(0.3,-0.65,0.2,24, 107, 28);

    drawCircle(-0.9,-0.75,0.2,34,139,34);
    drawCircle(0.05,-0.75,0.2,34,139,34);
    drawCircle(0.3,-0.75,0.2,34,139,34);


    // CLOUD 1

    glPushMatrix();

    glTranslatef(cloudx,0,0);

    drawCircle(-0.65,0.75,0.10,255,255,255);
    drawCircle(-0.52,0.75,0.12,255,255,255);
    drawCircle(-0.39,0.75,0.10,255,255,255);

    glPopMatrix();


    // CLOUD 2

    glPushMatrix();

    glTranslatef(cloudx,0,0);

    drawCircle(0.35,0.85,0.10,255,255,255);
    drawCircle(0.48,0.85,0.12,255,255,255);
    drawCircle(0.61,0.85,0.10,255,255,255);

    glPopMatrix();


    glBegin(GL_QUADS);


    // ROAD

    glColor3ub(169,169,169);

    glVertex2f(-1,-1);
    glVertex2f(1,-1);
    glVertex2f(1,-0.8);
    glVertex2f(-1,-0.8);


    // BUILDING 1

    glColor3ub(196, 91, 77);

    glVertex2f(-0.85,-0.8);
    glVertex2f(-0.45,-0.8);
    glVertex2f(-0.45,0.2);
    glVertex2f(-0.85,0.2);

    // BUILDING 1 shade

    glColor3ub(120,54,35);

    glVertex2f(-0.65,-0.8);
    glVertex2f(-0.45,-0.8);
    glVertex2f(-0.45,0.2);
    glVertex2f(-0.65,0.2);


    // BUILDING 2

    glColor3ub(255,140,0);

    glVertex2f(-0.45,-0.8);
    glVertex2f(-0.15,-0.8);
    glVertex2f(-0.15,0.1);
    glVertex2f(-0.45,0.1);

    // BUILDING 2 shade

    glColor3ub(175,70,0);

    glVertex2f(-0.30,-0.8);
    glVertex2f(-0.15,-0.8);
    glVertex2f(-0.15,0.1);
    glVertex2f(-0.30,0.1);

    // BUILDING 3

    glColor3ub(255,160,122);

    glVertex2f(-0.15,-0.8);
    glVertex2f(0.05,-0.8);
    glVertex2f(0.05,-0.2);
    glVertex2f(-0.15,-0.2);

    // BUILDING 3 shade

    glColor3ub(175,80,61);

    glVertex2f(-0.06,-0.8);
    glVertex2f(0.05,-0.8);
    glVertex2f(0.05,-0.2);
    glVertex2f(-0.06,-0.2);

    // BUILDING 4

    glColor3ub(255,69,0);

    glVertex2f(0.3,-0.8);
    glVertex2f(0.65,-0.8);
    glVertex2f(0.65,-0.15);
    glVertex2f(0.3,-0.15);

    // BUILDING 4 shade

    glColor3ub(175,35,0);

    glVertex2f(0.48,-0.8);
    glVertex2f(0.65,-0.8);
    glVertex2f(0.65,-0.15);
    glVertex2f(0.48,-0.15);

    // BUILDING 5

    glColor3ub(223,172,150);

    glVertex2f(0.65,-0.8);
    glVertex2f(1,-0.8);
    glVertex2f(1,0.1);
    glVertex2f(0.65,0.1);

    // BUILDING 5

    glColor3ub(112,86,75);

    glVertex2f(0.82,-0.8);
    glVertex2f(1,-0.8);
    glVertex2f(1,0.1);
    glVertex2f(0.82,0.1);


    // CRANE ARM

    glColor3ub(128,0,0);

    glVertex2f(0.3,0.3);
    glVertex2f(0.75,0.25);
    glVertex2f(0.75,0.4);
    glVertex2f(0.3,0.35);


    // CRANE BODY
    glColor3ub(255,215,0);

    glVertex2f(0.55,-0.15);
    glVertex2f(0.65,-0.15);
    glVertex2f(0.65,0.4);
    glVertex2f(0.55,0.4);

    glEnd();



    // CRANE TOP

    glBegin(GL_TRIANGLES);

    glColor3ub(139,69,19);

    glVertex2f(0.55,0.4);
    glVertex2f(0.65,0.4);
    glVertex2f(0.6,0.5);

    glEnd();


    // ROPE

    glLineWidth(5);

    glBegin(GL_LINES);

    glColor3ub(0,0,0);

    glVertex2f(0.3,0.35);
    glVertex2f(0.3,0.25+loadY);

    glEnd();


    // BLACK OBJECT

    glPushMatrix();

    glTranslatef(0.3,0.25+loadY,0);

    glBegin(GL_QUADS);

    glColor3ub(0,0,0);

    glVertex2f(-0.1,-0.1);
    glVertex2f(0.1,-0.1);
    glVertex2f(0.1,0);
    glVertex2f(-0.1,0);

    glEnd();

    glPopMatrix();


    // BUILDING WINDOWS

    glBegin(GL_QUADS);

    glColor3ub(255,255,255);


    // BUILDING 1 W1

    glVertex2f(-0.75,-0.7);
    glVertex2f(-0.7,-0.7);
    glVertex2f(-0.7,0.1);
    glVertex2f(-0.75,0.1);


    // BUILDING 1 W2

    glVertex2f(-0.6,-0.7);
    glVertex2f(-0.55,-0.7);
    glVertex2f(-0.55,0.1);
    glVertex2f(-0.6,0.1);


    // BUILDING 2 W1

    glVertex2f(-0.4,-0.7);
    glVertex2f(-0.35,-0.7);
    glVertex2f(-0.35,0);
    glVertex2f(-0.4,0);


    // BUILDING 2 W2

    glVertex2f(-0.25,-0.7);
    glVertex2f(-0.2,-0.7);
    glVertex2f(-0.2,0);
    glVertex2f(-0.25,0);


    // BUILDING 3 W1

    glVertex2f(-0.12,-0.7);
    glVertex2f(-0.08,-0.7);
    glVertex2f(-0.08,-0.3);
    glVertex2f(-0.12,-0.3);


    // BUILDING 3 W2

    glVertex2f(-0.04,-0.7);
    glVertex2f(0,-0.7);
    glVertex2f(0,-0.3);
    glVertex2f(-0.04,-0.3);


    // BUILDING 4 W1

    glVertex2f(0.4,-0.7);
    glVertex2f(0.45,-0.7);
    glVertex2f(0.45,-0.25);
    glVertex2f(0.4,-0.25);


    // BUILDING 4 W2

    glVertex2f(0.55,-0.7);
    glVertex2f(0.6,-0.7);
    glVertex2f(0.6,-0.25);
    glVertex2f(0.55,-0.25);


    // BUILDING 5 W1

    glVertex2f(0.7,-0.7);
    glVertex2f(0.75,-0.7);
    glVertex2f(0.75,0);
    glVertex2f(0.7,0);


    // BUILDING 5 W2

    glVertex2f(0.9,-0.7);
    glVertex2f(0.95,-0.7);
    glVertex2f(0.95,0);
    glVertex2f(0.9,0);

    glEnd();


    // HUMAN HEAD

    drawCircle(0.1,-0.68,0.035,255,204,153);


    // HUMAN HELMET

    drawCircle(0.1,-0.64,0.04,255,215,0);


    // HUMAN BODY

    glBegin(GL_QUADS);

    glColor3ub(255,140,0);

    glVertex2f(0.07,-0.72);
    glVertex2f(0.13,-0.72);
    glVertex2f(0.13,-0.82);
    glVertex2f(0.07,-0.82);

    glEnd();


    // HUMAN HANDS

    glLineWidth(3);

    glColor3ub(0,0,0);


    // LEFT HAND

    glPushMatrix();

    glTranslatef(0.07,-0.74,0);

    glRotatef(handAngle,0,0,1);

    glBegin(GL_LINES);

    glVertex2f(0,0);
    glVertex2f(-0.04,-0.05);

    glEnd();

    glPopMatrix();


    // RIGHT HAND

    glPushMatrix();

    glTranslatef(0.13,-0.74,0);

    glRotatef(-handAngle,0,0,1);

    glBegin(GL_LINES);

    glVertex2f(0,0);
    glVertex2f(0.04,-0.05);

    glEnd();

    glPopMatrix();


    // HUMAN LEGS

    glBegin(GL_LINES);

    glVertex2f(0.08,-0.82);
    glVertex2f(0.06,-0.88);

    glVertex2f(0.12,-0.82);
    glVertex2f(0.14,-0.88);

    glEnd();


    // SUN
/*
    glPushMatrix();

    glTranslatef(-0.3,1,0);

    glScalef(sunScale,sunScale,1);

    drawCircle(0,0,0.2,255,139,34);

    glPopMatrix();
*/

    glFlush();

}




// ==========================================
// SCENE 4 - The Expansion
// ==========================================
void display4() {

    glShadeModel(GL_SMOOTH);


    // Sky background

    glBegin(GL_QUADS);

    if(dayNight == 0)
    {
        glColor3ub(127,255,0);

        glVertex2f(-1,-1);

        glColor3ub(210,180,140);

        glVertex2f(1,-1);

        glColor3ub(135,206,250);

        glVertex2f(1,1);

        glColor3ub(65,105,225);

        glVertex2f(-1,1);

    }
    else
    {
        glColor3ub(222, 154, 55);

        glVertex2f(-1, -1);

        glColor3ub(222, 154, 55);
        glVertex2f(1, -1);

        glColor3ub(24, 31, 115);
        glVertex2f(1, 1);

        glColor3ub(24, 31, 115);
        glVertex2f(-1, 1);
    }
/*
    glVertex2f(-1, -1);
    glVertex2f(1, -1);
    glVertex2f(1, 1);
    glVertex2f(-1, 1);
*/
    glEnd();

    // Sun continues from the previous scene.
    drawCircle(laterSunX, laterSunY, 0.09, 255, 230, 0);
    // SKY COLOUR CHANGE: adjust the sky colours as laterSunX moves
    // from the middle towards the right edge.



    // CLOUD 1

    glPushMatrix();

    glTranslatef(cloudx,0,0);

    drawCircle(-0.65,0.75,0.10,255,255,255);
    drawCircle(-0.52,0.75,0.12,255,255,255);
    drawCircle(-0.39,0.75,0.10,255,255,255);

    glPopMatrix();


    // CLOUD 2

    glPushMatrix();

    glTranslatef(cloudx,0,0);

    drawCircle(0.35,0.85,0.10,255,255,255);
    drawCircle(0.48,0.85,0.12,255,255,255);
    drawCircle(0.61,0.85,0.10,255,255,255);

    glPopMatrix();


    glBegin(GL_QUADS);

/*
    // SKY

    glColor3ub(127,255,0);

    glVertex2f(-1,-1);

    glColor3ub(210,180,140);

    glVertex2f(1,-1);

    glColor3ub(135,206,250);

    glVertex2f(1,1);

    glColor3ub(65,105,225);

    glVertex2f(-1,1);
*/

    // ROAD

    glColor3ub(169,169,169);

    glVertex2f(-1,-1);
    glVertex2f(1,-1);
    glVertex2f(1,-0.7);
    glVertex2f(-1,-0.7);


    // B1

    glColor3ub(199,21,133);

    glVertex2f(-1,-0.7);
    glVertex2f(-0.7,-0.7);
    glVertex2f(-0.7,0.3);
    glVertex2f(-1,0.3);

    glColor3ub(150,12,100);

    glVertex2f(-0.85,-0.7);
    glVertex2f(-0.7,-0.7);
    glVertex2f(-0.7,0.3);
    glVertex2f(-0.85,0.3);


    // B2

    glColor3ub(255,127,80);

    glVertex2f(-0.7,-0.7);
    glVertex2f(-0.55,-0.7);
    glVertex2f(-0.55,0.1);
    glVertex2f(-0.7,0.1);

    glColor3ub(240,100,50);

    glVertex2f(-0.62,-0.7);
    glVertex2f(-0.55,-0.7);
    glVertex2f(-0.55,0.1);
    glVertex2f(-0.62,0.1);

    // B3

    glColor3ub(255,218,185);

    glVertex2f(-0.55,-0.7);
    glVertex2f(-0.25,-0.7);
    glVertex2f(-0.25,0.2);
    glVertex2f(-0.55,0.2);

    glColor3ub(250,200,155);

    glVertex2f(-0.40,-0.7);
    glVertex2f(-0.25,-0.7);
    glVertex2f(-0.25,0.2);
    glVertex2f(-0.40,0.2);


    // B4

    glColor3ub(221,160,221);

    glVertex2f(-0.25,-0.7);
    glVertex2f(-0.05,-0.7);
    glVertex2f(-0.05,-0.2);
    glVertex2f(-0.25,-0.2);

    glColor3ub(200,120,201);

    glVertex2f(-0.15,-0.7);
    glVertex2f(-0.05,-0.7);
    glVertex2f(-0.05,-0.2);
    glVertex2f(-0.15,-0.2);

    // B5

    glColor3ub(128,0,128);

    glVertex2f(-0.05,-0.7);
    glVertex2f(0.15,-0.7);
    glVertex2f(0.15,0.2);
    glVertex2f(-0.05,0.2);

    glColor3ub(74,0,74);

    glVertex2f(0.05,-0.7);
    glVertex2f(0.15,-0.7);
    glVertex2f(0.15,0.2);
    glVertex2f(0.05,0.2);

    // TOWER

    glColor3ub(218,165,32);

    glVertex2f(0.5,-0.7);
    glVertex2f(0.75,-0.7);
    glVertex2f(0.65,-0.1);
    glVertex2f(0.6,-0.1);


    // TOWER HEAD

    glColor3ub(218,165,32);

    glVertex2f(0.6,-0.1);
    glVertex2f(0.65,-0.1);
    glVertex2f(0.74,0.2);
    glVertex2f(0.52,0.2);

    //TOWER WINDOW
    glColor3ub(225, 225, 225);

    glVertex2f(0.58,0.05);
    glVertex2f(0.68,0.05);
    glVertex2f(0.70,0.15);
    glVertex2f(0.56,0.15);

    //TOWER  DOOR
    glColor3ub(225, 225, 225);

    glVertex2f(0.55,-0.7);
    glVertex2f(0.70,-0.7);
    glVertex2f(0.63,-0.2);
    glVertex2f(0.62,-0.2);

    // B6

    glColor3ub(102,205,170);

    glVertex2f(0.15,-0.7);
    glVertex2f(0.3,-0.7);
    glVertex2f(0.3,0.1);
    glVertex2f(0.15,0.1);

    glColor3ub(84,105,100);

    glVertex2f(0.22,-0.7);
    glVertex2f(0.3,-0.7);
    glVertex2f(0.3,0.1);
    glVertex2f(0.22,0.1);

    // B7

    glColor3ub(70,130,180);

    glVertex2f(0.3,-0.7);
    glVertex2f(0.55,-0.7);
    glVertex2f(0.55,0.5);
    glVertex2f(0.3,0.5);

    glColor3ub(30,100,120);

    glVertex2f(0.42,-0.7);
    glVertex2f(0.55,-0.7);
    glVertex2f(0.55,0.5);
    glVertex2f(0.42,0.5);

    // B1 W1

    glColor3ub(255,255,255);

    glVertex2f(-0.95,-0.6);
    glVertex2f(-0.9,-0.6);
    glVertex2f(-0.9,0.1);
    glVertex2f(-0.95,0.1);


    // B1 W2

    glVertex2f(-0.8,-0.6);
    glVertex2f(-0.75,-0.6);
    glVertex2f(-0.75,0.1);
    glVertex2f(-0.8,0.1);


    // B2 W

    glVertex2f(-0.65,-0.65);
    glVertex2f(-0.6,-0.65);
    glVertex2f(-0.6,-0.05);
    glVertex2f(-0.65,-0.05);


    // B3 W1

    glVertex2f(-0.5,-0.6);
    glVertex2f(-0.46,-0.6);
    glVertex2f(-0.46,0);
    glVertex2f(-0.5,0);


    // B3 W2

    glVertex2f(-0.34,-0.6);
    glVertex2f(-0.3,-0.6);
    glVertex2f(-0.3,0);
    glVertex2f(-0.34,0);


    // B4 W

    glVertex2f(-0.2,-0.6);
    glVertex2f(-0.1,-0.6);
    glVertex2f(-0.1,-0.3);
    glVertex2f(-0.2,-0.3);


    // B5 W

    glVertex2f(0,-0.7);
    glVertex2f(0.1,-0.7);
    glVertex2f(0.1,-0.3);
    glVertex2f(0,-0.3);


    // B6 W1

    glVertex2f(0.18,-0.7);
    glVertex2f(0.21,-0.7);
    glVertex2f(0.21,-0.1);
    glVertex2f(0.18,-0.1);


    // B6 W2

    glVertex2f(0.27,-0.7);
    glVertex2f(0.24,-0.7);
    glVertex2f(0.24,-0.1);
    glVertex2f(0.27,-0.1);


    // B7 W1

    glVertex2f(0.35,-0.7);
    glVertex2f(0.39,-0.7);
    glVertex2f(0.39,0.3);
    glVertex2f(0.35,0.3);


    // B7 W2

    glVertex2f(0.46,-0.7);
    glVertex2f(0.5,-0.7);
    glVertex2f(0.5,0.3);
    glVertex2f(0.46,0.3);

    glEnd();





    // TRIANGLE

    glBegin(GL_TRIANGLES);

    glColor3ub(218,165,32);

    glVertex2f(0.6,0.2);
    glVertex2f(0.66,0.2);
    glVertex2f(0.63,0.5);

    glEnd();


    // SUN

 //   drawCircle(0.3,1,0.2,255,139,34);


    // FERRIS WHEEL

    glPushMatrix();

    glTranslatef(0.90,-0.15,0);

    glRotatef(angle,0,0,1);

    glLineWidth(3);

    glColor3ub(0,0,0);


    // WHEEL CIRCLE

    glBegin(GL_LINE_LOOP);

    for(int i = 0; i < 360; i++)
    {
        GLfloat rad = i * PI / 180;

        glVertex2f(0.27*cos(rad),0.27*sin(rad));
    }

    glEnd();


    // SIX LINES

    glBegin(GL_LINES);

    glVertex2f(0,0);
    glVertex2f(0,0.27);

    glVertex2f(0,0);
    glVertex2f(0.2338,0.135);

    glVertex2f(0,0);
    glVertex2f(0.2338,-0.135);

    glVertex2f(0,0);
    glVertex2f(0,-0.27);

    glVertex2f(0,0);
    glVertex2f(-0.2338,-0.135);

    glVertex2f(0,0);
    glVertex2f(-0.2338,0.135);

    glEnd();

    glPopMatrix();

/*
    // SUPPORT LINE

    glLineWidth(4);

    glColor3ub(0,0,0);

    glBegin(GL_LINES);

    glVertex2f(0.90,-0.42);
    glVertex2f(0.90,-0.70);

    glEnd();
*/

    //SUPPORT BEAMS
    glBegin(GL_QUADS);

    glColor3ub(215, 120, 100);
    glVertex2f(0.80, -0.7);
    glVertex2f(0.90, -0.7);
    glVertex2f(0.90, -0.42);
    glVertex2f(0.86, -0.42);

    glColor3ub(215, 120, 100);
    glVertex2f(0.92, -0.7);
    glVertex2f(1.02, -0.7);
    glVertex2f(0.96, -0.42);
    glVertex2f(0.92, -0.42);

    glEnd();


    glBegin(GL_QUADS);

    //STREET LIGHT 1
    glColor3ub(10,10,10);

    glVertex2f(-0.72,-0.7);
    glVertex2f(-0.70,-0.7);
    glVertex2f(-0.70,-0.5);
    glVertex2f(-0.72,-0.5);

    glColor3ub(10,10,10);

    glVertex2f(-0.72,-0.5);
    glVertex2f(-0.70,-0.5);
    glVertex2f(-0.68,-0.45);
    glVertex2f(-0.74,-0.45);

    //STREET LIGHT 2
    glColor3ub(10,10,10);

    glVertex2f(-0.42,-0.7);
    glVertex2f(-0.40,-0.7);
    glVertex2f(-0.40,-0.5);
    glVertex2f(-0.42,-0.5);

    glColor3ub(10,10,10);

    glVertex2f(-0.42,-0.5);
    glVertex2f(-0.40,-0.5);
    glVertex2f(-0.38,-0.45);
    glVertex2f(-0.44,-0.45);

    //STREET LIGHT 3
    glColor3ub(10,10,10);

    glVertex2f(-0.12,-0.7);
    glVertex2f(-0.10,-0.7);
    glVertex2f(-0.10,-0.5);
    glVertex2f(-0.12,-0.5);

    glColor3ub(10,10,10);

    glVertex2f(-0.12,-0.5);
    glVertex2f(-0.10,-0.5);
    glVertex2f(-0.08,-0.45);
    glVertex2f(-0.14,-0.45);

    //STREET LIGHT 4
    glColor3ub(10,10,10);

    glVertex2f(0.22,-0.7);
    glVertex2f(0.20,-0.7);
    glVertex2f(0.20,-0.5);
    glVertex2f(0.22,-0.5);

    glColor3ub(10,10,10);

    glVertex2f(0.22,-0.5);
    glVertex2f(0.20,-0.5);
    glVertex2f(0.18,-0.45);
    glVertex2f(0.24,-0.45);

    //STREET LIGHT 5
    glColor3ub(10,10,10);

    glVertex2f(0.52,-0.7);
    glVertex2f(0.50,-0.7);
    glVertex2f(0.50,-0.5);
    glVertex2f(0.52,-0.5);

    glColor3ub(10,10,10);

    glVertex2f(0.52,-0.5);
    glVertex2f(0.50,-0.5);
    glVertex2f(0.48,-0.45);
    glVertex2f(0.54,-0.45);

    //STREET LIGHT 6
    glColor3ub(10,10,10);

    glVertex2f(0.82,-0.7);
    glVertex2f(0.80,-0.7);
    glVertex2f(0.80,-0.5);
    glVertex2f(0.82,-0.5);

    glColor3ub(10,10,10);

    glVertex2f(0.82,-0.5);
    glVertex2f(0.80,-0.5);
    glVertex2f(0.78,-0.45);
    glVertex2f(0.84,-0.45);

    glEnd();


    // CAR 1

    glPushMatrix();

    glTranslatef(tx1,ty1,0);

    glBegin(GL_QUADS);

    glColor3ub(0,128,128);

    glVertex2f(-0.97,-0.68);
    glVertex2f(-0.75,-0.68);
    glVertex2f(-0.75,-0.60);
    glVertex2f(-0.97,-0.60);


    glColor3ub(0,128,128);

    glVertex2f(-0.92,-0.60);
    glVertex2f(-0.80,-0.60);
    glVertex2f(-0.80,-0.56);
    glVertex2f(-0.90,-0.56);

    glEnd();

    drawCircle(-0.82,-0.68,0.02,0,0,0);
    drawCircle(-0.90,-0.68,0.02,0,0,0);

    glPopMatrix();


    // CAR 2

    glPushMatrix();

    glTranslatef(tx2,ty2,0);

    glBegin(GL_QUADS);

    glColor3ub(100,200,150);

    glVertex2f(0.78,-0.78);
    glVertex2f(0.95,-0.78);
    glVertex2f(0.95,-0.83);
    glVertex2f(0.78,-0.83);


    glColor3ub(100,200,150);

    glVertex2f(0.92,-0.78);
    glVertex2f(0.88,-0.78);
    glVertex2f(0.88,-0.74);
    glVertex2f(0.90,-0.74);

    glEnd();

    drawCircle(0.84,-0.83,0.015,0,0,0);
    drawCircle(0.90,-0.83,0.015,0,0,0);

    glPopMatrix();

/*
    //NIGHT LIGHTS
    if(dayNight = 0){
        // B1 W1

    glBegin(GL_QUADS);
    glColor3ub(250, 241, 7);

    glVertex2f(-0.95,-0.6);
    glVertex2f(-0.9,-0.6);
    glVertex2f(-0.9,0.1);
    glVertex2f(-0.95,0.1);


    // B1 W2

    glVertex2f(-0.8,-0.6);
    glVertex2f(-0.75,-0.6);
    glVertex2f(-0.75,0.1);
    glVertex2f(-0.8,0.1);


    // B2 W

    glVertex2f(-0.65,-0.65);
    glVertex2f(-0.6,-0.65);
    glVertex2f(-0.6,-0.05);
    glVertex2f(-0.65,-0.05);


    // B3 W1

    glVertex2f(-0.5,-0.6);
    glVertex2f(-0.46,-0.6);
    glVertex2f(-0.46,0);
    glVertex2f(-0.5,0);


    // B3 W2

    glVertex2f(-0.34,-0.6);
    glVertex2f(-0.3,-0.6);
    glVertex2f(-0.3,0);
    glVertex2f(-0.34,0);


    // B4 W

    glVertex2f(-0.2,-0.6);
    glVertex2f(-0.1,-0.6);
    glVertex2f(-0.1,-0.3);
    glVertex2f(-0.2,-0.3);


    // B5 W

    glVertex2f(0,-0.7);
    glVertex2f(0.1,-0.7);
    glVertex2f(0.1,-0.3);
    glVertex2f(0,-0.3);


    // B6 W1

    glVertex2f(0.18,-0.7);
    glVertex2f(0.21,-0.7);
    glVertex2f(0.21,-0.1);
    glVertex2f(0.18,-0.1);


    // B6 W2

    glVertex2f(0.27,-0.7);
    glVertex2f(0.24,-0.7);
    glVertex2f(0.24,-0.1);
    glVertex2f(0.27,-0.1);


    // B7 W1

    glVertex2f(0.35,-0.7);
    glVertex2f(0.39,-0.7);
    glVertex2f(0.39,0.3);
    glVertex2f(0.35,0.3);


    // B7 W2

    glVertex2f(0.46,-0.7);
    glVertex2f(0.5,-0.7);
    glVertex2f(0.5,0.3);
    glVertex2f(0.46,0.3);

    glEnd();


        drawCircle(-0.71,-0.43,0.02,255,139,34);
        drawCircle(-0.41,-0.43,0.02,255,139,34);
        drawCircle(-0.11,-0.43,0.02,255,139,34);
        drawCircle(0.21,-0.43,0.02,255,139,34);
        drawCircle(0.51,-0.43,0.02,255,139,34);
        drawCircle(0.81,-0.43,0.02,255,139,34);
    }


    if(dayNight == 1)
    {
        drawCircle(-0.71,-0.43,0.02,250, 241, 7);
        drawCircle(-0.41,-0.43,0.02,255, 241, 7);
        drawCircle(-0.11,-0.43,0.02,255, 241, 7);
        drawCircle(0.21,-0.43,0.02,255, 241, 7);
        drawCircle(0.51,-0.43,0.02,255, 241, 7);
        drawCircle(0.81,-0.43,0.02,255, 241, 7);
    }
*/

    if(dayNight == 0){
        drawCircle(-0.71,-0.43,0.02,255,139,34);
        drawCircle(-0.41,-0.43,0.02,255,139,34);
        drawCircle(-0.11,-0.43,0.02,255,139,34);
        drawCircle(0.21,-0.43,0.02,255,139,34);
        drawCircle(0.51,-0.43,0.02,255,139,34);
        drawCircle(0.81,-0.43,0.02,255,139,34);
    }


    if(dayNight == 1)
    {
        drawCircle(-0.71,-0.43,0.02,250, 241, 7);
        drawCircle(-0.41,-0.43,0.02,255, 241, 7);
        drawCircle(-0.11,-0.43,0.02,255, 241, 7);
        drawCircle(0.21,-0.43,0.02,255, 241, 7);
        drawCircle(0.51,-0.43,0.02,255, 241, 7);
        drawCircle(0.81,-0.43,0.02,255, 241, 7);

        drawCircleAlpha(-0.71, -0.43, 0.05, 250, 241, 7, 0.25);
        drawCircleAlpha(-0.41, -0.43, 0.05, 250, 241, 7, 0.25);
        drawCircleAlpha(-0.11, -0.43, 0.05, 250, 241, 7, 0.25);
        drawCircleAlpha(0.21, -0.43, 0.05, 250, 241, 7, 0.25);
        drawCircleAlpha(0.51, -0.43, 0.05, 250, 241, 7, 0.25);
        drawCircleAlpha(0.81, -0.43, 0.05, 250, 241, 7, 0.25);
    }
    glFlush();

}




// ==========================================
// SCENE 5 - The Age of Giants
// ==========================================
void display5() {


    glShadeModel(GL_SMOOTH);

    glBegin(GL_QUADS);


    //sky

    glColor3ub(222, 154, 55);
    glVertex2f(-1, -1);

    glColor3ub(222, 154, 55);
    glVertex2f(1, -1);

    glColor3ub(24, 31, 115);
    glVertex2f(1, 1);

    glColor3ub(24, 31, 115);
    glVertex2f(-1, 1);


    // road
    glColor3ub(150,150,150);
    glVertex2f(-1,-1);
    glVertex2f(1,-1);
    glVertex2f(1,-0.5);
    glVertex2f(-1,-0.5);

    glEnd();



    // Sun continues from the previous scene.
    drawCircle(laterSunX, laterSunY, 0.09, 255, 230, 0);
    // SKY COLOUR CHANGE: begin changing the sky towards dusk when
    // laterSunX is around 0.4; use darker colours as it approaches 1.0.

    //big smokestack 1 smoke
    glPushMatrix();
    glTranslatef(cx, cy, 0);
    glScalef(sx, sy, 1);
    drawCircle(0.25,0.25,0.08,255,255,255);
    drawCircle(0.33,0.32,0.07,255,255,255);
    drawCircle(0.41,0.40,0.06,255,255,255);
    glPopMatrix();

    //building smokestack 1 smoke
    glPushMatrix();
    glTranslatef(cx1, cy1, 0);
    drawCircle(-0.56,0.56,0.02,255,255,255);
    drawCircle(-0.545,0.58,0.015,255,255,255);
    drawCircle(-0.53,0.595,0.012,255,255,255);

    //building smokestack 2 smoke
    drawCircle(-0.26,0.50,0.02,255,255,255);
    drawCircle(-0.245,0.53,0.015,255,255,255);
    drawCircle(-0.23,0.55,0.012,255,255,255);

    //building smokestack 3 smoke
    drawCircle(0.025,0.62,0.025,255,255,255);
    drawCircle(0.05,0.65,0.02,255,255,255);
    drawCircle(0.07,0.67,0.017,255,255,255);


    glPopMatrix();

    glBegin(GL_QUADS);

    //building 1
    glColor3ub(170, 179, 189);
    glVertex2f(-1,-0.5);
    glVertex2f(-0.75,-0.5);
    glVertex2f(-0.75,0.3);
    glVertex2f(-1,0.3);


    //building 1 windows 1
    glColor3ub(250, 241, 7);
    glVertex2f(-0.96,-0.4);
    glVertex2f(-0.93,-0.4);
    glVertex2f(-0.93,0.2);
    glVertex2f(-0.96,0.2);

    //building 1 windows 2
    glColor3ub(250, 241, 7);
    glVertex2f(-0.89,-0.4);
    glVertex2f(-0.86,-0.4);
    glVertex2f(-0.86,0.2);
    glVertex2f(-0.89,0.2);

    //building 1 windows 3
    glColor3ub(250, 241, 7);
    glVertex2f(-0.82,-0.4);
    glVertex2f(-0.79,-0.4);
    glVertex2f(-0.79,0.2);
    glVertex2f(-0.82,0.2);

    //building 2
    glColor3ub(105, 117, 128);
    glVertex2f(-0.82,-0.5);
    glVertex2f(-0.60,-0.5);
    glVertex2f(-0.60,-0.15);
    glVertex2f(-0.82,-0.15);

    //building 2 windows 1
    glColor3ub(250, 241, 7);
    glVertex2f(-0.77,-0.45);
    glVertex2f(-0.74,-0.45);
    glVertex2f(-0.74,-0.20);
    glVertex2f(-0.77,-0.20);

    //building 2 windows 2
    glColor3ub(250, 241, 7);
    glVertex2f(-0.66,-0.45);
    glVertex2f(-0.69,-0.45);
    glVertex2f(-0.69,-0.20);
    glVertex2f(-0.66,-0.20);

    //building 4
    glColor3ub(100, 120, 140);
    glVertex2f(-0.45,-0.5);
    glVertex2f(-0.10,-0.5);
    glVertex2f(-0.10,0.25);
    glVertex2f(-0.45,0.25);

    //building 4 windows 1
    glColor3ub(250, 241, 7);
    glVertex2f(-0.40,-0.4);
    glVertex2f(-0.35,-0.4);
    glVertex2f(-0.35,-0.05);
    glVertex2f(-0.40,-0.05);

    //building 4 windows 2
    glColor3ub(250, 241, 7);
    glVertex2f(-0.30,-0.45);
    glVertex2f(-0.25,-0.45);
    glVertex2f(-0.25,-0.05);
    glVertex2f(-0.30,-0.05);

    //building 4 windows 3
    glColor3ub(250, 241, 7);
    glVertex2f(-0.20,-0.45);
    glVertex2f(-0.15,-0.45);
    glVertex2f(-0.15,-0.05);
    glVertex2f(-0.20,-0.05);


    //building smokestack 2
    glColor3ub(206, 226, 245);
    glVertex2f(-0.30,0.25);
    glVertex2f(-0.22,0.25);
    glVertex2f(-0.24,0.5);
    glVertex2f(-0.28,0.5);

    glEnd();

    //fan circle
    drawCircleAlpha(-0.27,0.10,0.1,255,255,255, 0.2);



    glPushMatrix();

    // Position the fan above the building
    glTranslatef(-0.27, 0.10, 0);

    // Rotate around the fan centre
    glRotatef(angle1, 0, 0, 1);

    glBegin(GL_TRIANGLES);

    // building 4 fan 1
    glColor3ub(184, 194, 207);
    glVertex2f(0.0, 0.0);
    glVertex2f(-0.03, 0.05);
    glVertex2f(-0.05, -0.02);

    // building 4 fan 2
    glColor3ub(184, 194, 207);
    glVertex2f(0.0, 0.0);
    glVertex2f(0.03, 0.05);
    glVertex2f(0.05, -0.02);

    // building 4 fan 3
    glColor3ub(184, 194, 207);
    glVertex2f(0.0, 0.0);
    glVertex2f(-0.03, -0.06);
    glVertex2f(0.03, -0.06);

    glEnd();

    glPopMatrix();



    glBegin(GL_QUADS);
    //building 3
    glColor3ub(60, 81, 99);
    glVertex2f(-0.62,-0.5);
    glVertex2f(-0.32,-0.5);
    glVertex2f(-0.32,-0.05);
    glVertex2f(-0.62,-0.05);

    //building 3 windows 1
    glColor3ub(250, 241, 7);
    glVertex2f(-0.55,-0.4);
    glVertex2f(-0.50,-0.4);
    glVertex2f(-0.50,-0.1);
    glVertex2f(-0.55,-0.1);

    //building 3 windows 2
    glColor3ub(250, 241, 7);
    glVertex2f(-0.44,-0.4);
    glVertex2f(-0.39,-0.4);
    glVertex2f(-0.39,-0.1);
    glVertex2f(-0.44,-0.1);

    //building smokestack 1
    glColor3ub(206, 226, 245);
    glVertex2f(-0.60,-0.05);
    glVertex2f(-0.50,-0.05);
    glVertex2f(-0.54,0.55);
    glVertex2f(-0.58,0.55);

    //building 5
    glColor3ub(184, 194, 207);
    glVertex2f(-0.10,-0.5);
    glVertex2f(0.10,-0.5);
    glVertex2f(0.10,-0.15);
    glVertex2f(-0.10,-0.15);

    //building 5 door 1
    glColor3ub(250, 240, 7);
    glVertex2f(-0.05,-0.5);
    glVertex2f(0.05,-0.5);
    glVertex2f(0.05,-0.25);
    glVertex2f(-0.05,-0.25);


    //building smokestack 3
    glColor3ub(206, 226, 245);
    glVertex2f(-0.02,-0.15);
    glVertex2f(0.07,-0.15);
    glVertex2f(0.05,0.6);
    glVertex2f(0,0.6);


    //building 6
    glColor3ub(31, 53, 82);
    glVertex2f(0.45,-0.5);
    glVertex2f(0.75,-0.5);
    glVertex2f(0.75,0.1);
    glVertex2f(0.45,0.1);

    //building 6 windows 1
    glColor3ub(250, 241, 7);
    glVertex2f(0.49,-0.45);
    glVertex2f(0.53,-0.45);
    glVertex2f(0.53,0.05);
    glVertex2f(0.49,0.05);

    //building 6 windows 2
    glColor3ub(250, 241, 7);
    glVertex2f(0.58,-0.45);
    glVertex2f(0.62,-0.45);
    glVertex2f(0.62,0.05);
    glVertex2f(0.58,0.05);


    //building 6 windows 3
    glColor3ub(250, 241, 7);
    glVertex2f(0.67,-0.45);
    glVertex2f(0.71,-0.45);
    glVertex2f(0.71,0.05);
    glVertex2f(0.67,0.05);


    //building 7
    glColor3ub(60, 74, 97);
    glVertex2f(0.85,-0.5);
    glVertex2f(0.97,-0.5);
    glVertex2f(0.97,0.15);
    glVertex2f(0.85,0.05);

    //building 7 windows 1
    glColor3ub(250, 241, 7);
    glVertex2f(0.88,-0.5);
    glVertex2f(0.90,-0.5);
    glVertex2f(0.90,0.0);
    glVertex2f(0.88,0.0);

    //building 7 windows 2
    glColor3ub(250, 241, 7);
    glVertex2f(0.94,-0.45);
    glVertex2f(0.92,-0.45);
    glVertex2f(0.92,0.0);
    glVertex2f(0.94,0.0);


    //building 8
    glColor3ub(86, 102, 120);
    glVertex2f(0.75,-0.5);
    glVertex2f(0.92,-0.5);
    glVertex2f(0.92,-0.15);
    glVertex2f(0.75,-0.15);

    //building 8 door
    glColor3ub(250, 241, 7);
    glVertex2f(0.80,-0.5);
    glVertex2f(0.87,-0.5);
    glVertex2f(0.87,-0.25);
    glVertex2f(0.80,-0.25);



    //building big smokestack 1
    glColor3ub(206, 226, 245);
    glVertex2f(0.08,-0.5);
    glVertex2f(0.40,-0.5);
    glVertex2f(0.33,0.2);
    glVertex2f(0.18,0.2);
    glEnd();




    //truck 1 and truck 2
    glPushMatrix();
    glTranslatef(tx1, ty1, 0);

    //truck 1 tires
    drawCircle(-0.85,-0.70,0.02,255,255,255);

    drawCircle(-0.75,-0.70,0.02,255,255,255);

    //truck 1 tires
    drawCircle(0.45,-0.70,0.02,255,255,255);

    drawCircle(0.55,-0.70,0.02,255,255,255);


    glBegin(GL_QUADS);

    //  truck 1 body
    glColor3ub(107, 63, 63);
    glVertex2f(-0.90,-0.70);
    glVertex2f(-0.70,-0.70);
    glVertex2f(-0.70,-0.60);
    glVertex2f(-0.90,-0.60);

    // truck 1 head
    glColor3ub(191, 36, 40);
    glVertex2f(-0.97,-0.70);
    glVertex2f(-0.91,-0.70);
    glVertex2f(-0.91,-0.60);
    glVertex2f(-0.94,-0.60);


    //  truck 2 body
    glColor3ub(84, 84, 140);
    glVertex2f(0.40,-0.70);
    glVertex2f(0.60,-0.70);
    glVertex2f(0.60,-0.60);
    glVertex2f(0.40,-0.60);

    // truck 2 head
    glColor3ub(24, 24, 110);
    glVertex2f(0.32,-0.70);
    glVertex2f(0.39,-0.70);
    glVertex2f(0.39,-0.60);
    glVertex2f(0.36,-0.60);



    glEnd();

    glPopMatrix();

    //truck 3
    glPushMatrix();
    glTranslatef(tx2, ty2, 0);

    //truck 3 tires
    drawCircle(-0.25,-0.90,0.02,255,255,255);

    drawCircle(-0.15,-0.90,0.02,255,255,255);

    glBegin(GL_QUADS);

    //  truck 3 body
    glColor3ub(160, 163, 140);
    glVertex2f(-0.30,-0.90);
    glVertex2f(-0.10,-0.90);
    glVertex2f(-0.10,-0.80);
    glVertex2f(-0.30,-0.80);

    // truck 3 head
    glColor3ub(191, 194, 126);
    glVertex2f(-0.02,-0.90);
    glVertex2f(-0.09,-0.90);
    glVertex2f(-0.09,-0.80);
    glVertex2f(-0.06,-0.80);

    glEnd();

    glPopMatrix();


    glFlush();

}



// ==========================================
// SCENE 6 - The Price of Ambition
// ==========================================
void display6() {


    glShadeModel(GL_SMOOTH);



/*
    //sky
    glColor3ub(95, 164, 237);
    glVertex2f(-1,-0.5);

    glColor3ub(95, 164, 237);
    glVertex2f(1,-0.5);

    glColor3ub(242, 181, 90);
    glVertex2f(1,1);

    glColor3ub(242, 181, 90);
    glVertex2f(-1,1);
*/

    // Sky background (keep your existing sky colours here).
    glBegin(GL_QUADS);
    /*glColor3ub(70, 150, 220);
    glVertex2f(-1, -1);
    glVertex2f(1, -1);
    glVertex2f(1, 1);
    glVertex2f(-1, 1);*/
    glColor3ub(95, 164, 237);
    glVertex2f(-1,-0.5);

    glColor3ub(95, 164, 237);
    glVertex2f(1,-0.5);

    glColor3ub(36, 42, 133);
    glVertex2f(1,1);

    glColor3ub(36, 42, 133);
    glVertex2f(-1,1);
    glEnd();

    // Sun continues from the previous scene.
    // Moon appears after sunset.
    drawCircle(moonX, 0.72, 0.09, 230, 230, 210);
    // SKY COLOUR CHANGE: laterSunX near the right edge indicates sunset;
    // darken the sky here to lead into the later aftermath scenes.

    glBegin(GL_QUADS);

    // road
    glColor3ub(150,150,150);
    glVertex2f(-1,-1);
    glVertex2f(1,-1);
    glVertex2f(1,-0.5);
    glVertex2f(-1,-0.5);

    //building 1
    glColor3ub(63, 84, 105);
    glVertex2f(-1,-0.5);
    glVertex2f(-0.8,-0.5);
    glVertex2f(-0.8,0.2);
    glVertex2f(-1,0.2);

    //building 1 windows 1
    glColor3ub(248, 255, 51);
    glVertex2f(-0.97,-0.4);
    glVertex2f(-0.93,-0.4);
    glVertex2f(-0.93,0.1);
    glVertex2f(-0.97,0.1);

    //building 1 windows 2
    glColor3ub(248, 255, 51);
    glVertex2f(-0.87,-0.4);
    glVertex2f(-0.83,-0.4);
    glVertex2f(-0.83,0.1);
    glVertex2f(-0.87,0.1);

    //building 1 tower
    glColor3ub(124, 175, 191);
    glVertex2f(-0.95,0.2);
    glVertex2f(-0.85,0.2);
    glVertex2f(-0.88,0.55);
    glVertex2f(-0.92,0.55);

    //building 1 tower part 2
    glColor3ub(124, 175, 191);
    glVertex2f(-0.92,0.55);
    glVertex2f(-0.88,0.55);
    glVertex2f(-0.84,0.65);
    glVertex2f(-0.96,0.65);


    //building 2
    glColor3ub(128, 188, 196);
    glVertex2f(-0.8,-0.5);
    glVertex2f(-0.6,-0.5);
    glVertex2f(-0.6,0.3);
    glVertex2f(-0.8,0.3);

    //building 2 windows 1
    glColor3ub(248, 255, 51);
    glVertex2f(-0.77,-0.45);
    glVertex2f(-0.73,-0.45);
    glVertex2f(-0.73,0.25);
    glVertex2f(-0.77,0.25);

    //building 2 windows 2
    glColor3ub(248, 255, 51);
    glVertex2f(-0.63,-0.45);
    glVertex2f(-0.67,-0.45);
    glVertex2f(-0.67,0.25);
    glVertex2f(-0.63,0.25);

    //building 2 design
    glColor3ub(92, 137, 148);
    glVertex2f(-0.8,0.3);
    glVertex2f(-0.6,0.3);
    glVertex2f(-0.6,0.45);
    glVertex2f(-0.75,0.45);

    //building 3
    glColor3ub(86, 130, 166);
    glVertex2f(-0.6,-0.5);
    glVertex2f(-0.4,-0.5);
    glVertex2f(-0.4,0.25);
    glVertex2f(-0.6,0.25);

    //building 3 windows 1
    glColor3ub(248, 255, 51);
    glVertex2f(-0.57,-0.43);
    glVertex2f(-0.53,-0.43);
    glVertex2f(-0.53,0.20);
    glVertex2f(-0.57,0.20);

    //building 3 windows 2
    glColor3ub(248, 255, 51);
    glVertex2f(-0.43,-0.43);
    glVertex2f(-0.47,-0.43);
    glVertex2f(-0.47,0.20);
    glVertex2f(-0.43,0.20);

    //building 3 design
    glColor3ub(49, 90, 115);
    glVertex2f(-0.57,0.25);
    glVertex2f(-0.43,0.25);
    glVertex2f(-0.43,0.30);
    glVertex2f(-0.57,0.30);


    //building 5
    glColor3ub(49, 90, 115);
    glVertex2f(-0.40,-0.5);
    glVertex2f(-0.0,-0.5);
    glVertex2f(-0.0,0.10);
    glVertex2f(-0.40,0.10);

    //building 5 part 2
    glColor3ub(49, 90, 115);
    glVertex2f(-0.35,0.10);
    glVertex2f(-0.10,0.10);
    glVertex2f(-0.10,0.35);
    glVertex2f(-0.35,0.35);

    //building 5 design
    glColor3ub(49, 90, 115);
    glVertex2f(-0.32,0.35);
    glVertex2f(-0.13,0.35);
    glVertex2f(-0.13,0.42);
    glVertex2f(-0.32,0.42);

    //building 5 design part 2
    glColor3ub(49, 90, 115);
    glVertex2f(-0.32,0.42);
    glVertex2f(-0.13,0.42);
    glVertex2f(-0.17,0.5);
    glVertex2f(-0.28,0.5);

    //building 5 design part 3
    glColor3ub(49, 90, 115);
    glVertex2f(-0.21,0.5);
    glVertex2f(-0.24,0.5);
    glVertex2f(-0.24,0.7);
    glVertex2f(-0.21,0.7);

    //building 5 windows 1
    glColor3ub(248, 255, 51);
    glVertex2f(-0.37,-0.45);
    glVertex2f(-0.34,-0.45);
    glVertex2f(-0.34,0.05);
    glVertex2f(-0.37,0.05);

    //building 5 windows 2
    glColor3ub(248, 255, 51);
    glVertex2f(-0.31,-0.45);
    glVertex2f(-0.28,-0.45);
    glVertex2f(-0.28,0.3);
    glVertex2f(-0.31,0.3);

    //building 5 windows 3
    glColor3ub(248, 255, 51);
    glVertex2f(-0.24,-0.45);
    glVertex2f(-0.21,-0.45);
    glVertex2f(-0.21,0.3);
    glVertex2f(-0.24,0.3);

    //building 5 windows 4
    glColor3ub(248, 255, 51);
    glVertex2f(-0.17,-0.45);
    glVertex2f(-0.14,-0.45);
    glVertex2f(-0.14,0.3);
    glVertex2f(-0.17,0.3);

    //building 5 windows 5
    glColor3ub(248, 255, 51);
    glVertex2f(-0.10,-0.45);
    glVertex2f(-0.07,-0.45);
    glVertex2f(-0.07,0.05);
    glVertex2f(-0.10,0.05);

    //building 7
    glColor3ub(41, 108, 140);
    glVertex2f(0.10,-0.5);
    glVertex2f(0.30,-0.5);
    glVertex2f(0.30,0.35);
    glVertex2f(0.10,0.50);

    //building 7 windows 1
    glColor3ub(248, 255, 51);
    glVertex2f(0.20,-0.4);
    glVertex2f(0.25,-0.4);
    glVertex2f(0.25,0.30);
    glVertex2f(0.20,0.30);

    //building 6
    glColor3ub(104, 101, 128);
    glVertex2f(-0.05,-0.5);
    glVertex2f(0.15,-0.5);
    glVertex2f(0.15,0.25);
    glVertex2f(-0.05,0.25);

    //building 6 windows 1
    glColor3ub(248, 255, 51);
    glVertex2f(-0.02,-0.4);
    glVertex2f(0.02,-0.4);
    glVertex2f(0.02,0.20);
    glVertex2f(-0.02,0.20);

    //building 6 windows 2
    glColor3ub(248, 255, 51);
    glVertex2f(0.08,-0.4);
    glVertex2f(0.12,-0.4);
    glVertex2f(0.12,0.20);
    glVertex2f(0.08,0.20);


    //building 10
    glColor3ub(124, 175, 191);
    glVertex2f(0.85,-0.5);
    glVertex2f(1.05,-0.5);
    glVertex2f(1.05,0.40);
    glVertex2f(0.85,0.40);

    //building 10 windows 1
    glColor3ub(248, 255, 51);
    glVertex2f(0.91,-0.45);
    glVertex2f(0.95,-0.45);
    glVertex2f(0.95,0.35);
    glVertex2f(0.91,0.35);

    //building 10 windows 2
    glColor3ub(248, 255, 51);
    glVertex2f(0.98,-0.45);
    glVertex2f(1.02,-0.45);
    glVertex2f(1.02,0.35);
    glVertex2f(0.98,0.35);

    //building 9
    glColor3ub(100, 109, 140);
    glVertex2f(0.49,-0.5);
    glVertex2f(0.88,-0.5);
    glVertex2f(0.88,0.20);
    glVertex2f(0.49,0.20);


    glEnd();

    drawCircle(0.68,0.17,0.201,100, 109, 140);

    glBegin(GL_QUADS);



    //building 8
    glColor3ub(114, 151, 163);
    glVertex2f(0.30,-0.5);
    glVertex2f(0.49,-0.5);
    glVertex2f(0.49,0.32);
    glVertex2f(0.30,0.32);

    //building 8 tower
    /*glColor3ub(120, 150, 91);
    glVertex2f(0.36,0.32);
    glVertex2f(0.42,0.32);
    glVertex2f(0.40,0.55);
    glVertex2f(0.38,0.55);*/

    glEnd();

    glLineWidth(5);
    glBegin(GL_LINES);
    glColor3ub(55, 61, 79);
    glVertex2f(0.35, 0.32);
    glVertex2f(0.38, 0.45);

    glColor3ub(55, 61, 79);
    glVertex2f(0.38, 0.32);
    glVertex2f(0.38, 0.45);

    glColor3ub(55, 61, 79);
    glVertex2f(0.41, 0.32);
    glVertex2f(0.38, 0.45);
    glEnd();

    drawCircle(0.38,0.45,0.01, 255, 20, 10);


    glPushMatrix();

    glTranslatef(0.38, 0.45, 0);

    glScalef(signalSize, signalSize, 1.0);

    drawCircleAlpha(0, 0, 0.05, 255, 0, 0, 0.25);

    glPopMatrix();


    glBegin(GL_QUADS);

    //building 8 windows 1
    glColor3ub(248, 255, 51);
    glVertex2f(0.33,-0.45);
    glVertex2f(0.37,-0.45);
    glVertex2f(0.37,0.28);
    glVertex2f(0.33,0.28);

    //building 8 windows 2
    glColor3ub(248, 255, 51);
    glVertex2f(0.41,-0.45);
    glVertex2f(0.45,-0.45);
    glVertex2f(0.45,0.28);
    glVertex2f(0.41,0.28);

    //building 9 windows 1
    glColor3ub(248, 255, 51);
    glVertex2f(0.52,-0.45);
    glVertex2f(0.56,-0.45);
    glVertex2f(0.56,0.15);
    glVertex2f(0.52,0.15);

    //building 9 windows 2
    glColor3ub(248, 255, 51);
    glVertex2f(0.59,-0.45);
    glVertex2f(0.63,-0.45);
    glVertex2f(0.63,0.15);
    glVertex2f(0.59,0.15);

    //building 9 windows 3
    glColor3ub(248, 255, 51);
    glVertex2f(0.66,-0.45);
    glVertex2f(0.70,-0.45);
    glVertex2f(0.70,0.15);
    glVertex2f(0.66,0.15);

    //building 9 windows 4
    glColor3ub(248, 255, 51);
    glVertex2f(0.73,-0.45);
    glVertex2f(0.77,-0.45);
    glVertex2f(0.77,0.15);
    glVertex2f(0.73,0.15);

    //building 9 windows 5
    glColor3ub(248, 255, 51);
    glVertex2f(0.80,-0.45);
    glVertex2f(0.84,-0.45);
    glVertex2f(0.84,0.15);
    glVertex2f(0.80,0.15);

    //metro bridge 1
    glColor3ub(119, 143, 166);
    glVertex2f(-0.95,-0.50);
    glVertex2f(-0.85,-0.50);
    glVertex2f(-0.85,-0.20);
    glVertex2f(-0.95,-0.20);

    //metro bridge 2
    glColor3ub(119, 143, 166);
    glVertex2f(-0.55,-0.50);
    glVertex2f(-0.45,-0.50);
    glVertex2f(-0.45,-0.20);
    glVertex2f(-0.55,-0.20);

    //metro bridge 3
    glColor3ub(119, 143, 166);
    glVertex2f(-0.15,-0.50);
    glVertex2f(-0.05,-0.50);
    glVertex2f(-0.05,-0.20);
    glVertex2f(-0.15,-0.20);

    //metro bridge 4
    glColor3ub(119, 143, 166);
    glVertex2f(0.25,-0.50);
    glVertex2f(0.35,-0.50);
    glVertex2f(0.35,-0.20);
    glVertex2f(0.25,-0.20);

    //metro bridge 5
    glColor3ub(119, 143, 166);
    glVertex2f(0.65,-0.50);
    glVertex2f(0.75,-0.50);
    glVertex2f(0.75,-0.20);
    glVertex2f(0.65,-0.20);

    //metro section 1
    glColor3ub(119, 143, 166);
    glVertex2f(0.65,-0.20);
    glVertex2f(0.75,-0.20);
    glVertex2f(0.80,-0.10);
    glVertex2f(0.60,-0.10);

    //metro section 2
    glColor3ub(119, 143, 166);
    glVertex2f(0.25,-0.20);
    glVertex2f(0.35,-0.20);
    glVertex2f(0.40,-0.10);
    glVertex2f(0.20,-0.10);

    //metro section 3
    glColor3ub(119, 143, 166);
    glVertex2f(-0.15,-0.20);
    glVertex2f(-0.05,-0.20);
    glVertex2f(0.0,-0.10);
    glVertex2f(-0.20,-0.10);


    //metro section 4
    glColor3ub(119, 143, 166);
    glVertex2f(-0.55,-0.20);
    glVertex2f(-0.45,-0.20);
    glVertex2f(-0.40,-0.10);
    glVertex2f(-0.60,-0.10);

    //metro section 5
    glColor3ub(119, 143, 166);
    glVertex2f(-0.95,-0.20);
    glVertex2f(-0.85,-0.20);
    glVertex2f(-0.80,-0.10);
    glVertex2f(-1,-0.10);

    //metro track 1
    glColor3ub(150, 150, 150);
    glVertex2f(-1,-0.10);
    glVertex2f(1,-0.10);
    glVertex2f(1,-0.05);
    glVertex2f(-1,-0.05);

    //metro track 2
    glColor3ub(119, 143, 166);
    glVertex2f(-1,-0.05);
    glVertex2f(1,-0.05);
    glVertex2f(1,0);
    glVertex2f(-1,0);


    glEnd();

    glPushMatrix();
    glTranslatef(tx, ty, 0);

    glBegin(GL_QUADS);
    //train segment 1
    glColor3ub(62, 29, 128);
    glVertex2f(0.35,0);
    glVertex2f(0.55,0);
    glVertex2f(0.55,0.1);
    glVertex2f(0.45,0.1);

    //train segment 2
    glColor3ub(62, 29, 128);
    glVertex2f(0.60,0);
    glVertex2f(0.80,0);
    glVertex2f(0.80,0.1);
    glVertex2f(0.60,0.1);

    //train segment 3
    glColor3ub(62, 29, 128);
    glVertex2f(0.85,0);
    glVertex2f(1.05,0);
    glVertex2f(1.05,0.1);
    glVertex2f(0.85,0.1);

    //train door 1
    glColor3ub(200, 200, 150);
    glVertex2f(0.45,0);
    glVertex2f(0.48,0);
    glVertex2f(0.48,0.06);
    glVertex2f(0.45,0.06);

    //train door 2
    glColor3ub(200, 200, 150);
    glVertex2f(0.65,0);
    glVertex2f(0.68,0);
    glVertex2f(0.68,0.06);
    glVertex2f(0.65,0.06);

    //train door 3
    glColor3ub(200, 200, 150);
    glVertex2f(0.73,0);
    glVertex2f(0.76,0);
    glVertex2f(0.76,0.06);
    glVertex2f(0.73,0.06);

    //train door 4
    glColor3ub(200, 200, 150);
    glVertex2f(0.90,0);
    glVertex2f(0.93,0);
    glVertex2f(0.93,0.06);
    glVertex2f(0.90,0.06);

    //train door 5
    glColor3ub(200, 200, 150);
    glVertex2f(0.98,0);
    glVertex2f(1.01,0);
    glVertex2f(1.01,0.06);
    glVertex2f(0.98,0.06);

    //train windows 1
    glColor3ub(200, 200, 150);
    glVertex2f(0.50,0.03);
    glVertex2f(0.52,0.03);
    glVertex2f(0.52,0.06);
    glVertex2f(0.50,0.06);

    //train windows 2
    glColor3ub(200, 200, 150);
    glVertex2f(0.70,0.03);
    glVertex2f(0.72,0.03);
    glVertex2f(0.72,0.06);
    glVertex2f(0.70,0.06);

    //train windows 3
    glColor3ub(200, 200, 150);
    glVertex2f(0.94,0.03);
    glVertex2f(0.96,0.03);
    glVertex2f(0.96,0.06);
    glVertex2f(0.94,0.06);
    glEnd();
    glPopMatrix();


    //car1
    glPushMatrix();
    glTranslatef(tx1, ty1, 0);
    drawCircle(-0.82,-0.68,0.02,255,255,255);

    drawCircle(-0.90,-0.68,0.02,255,255,255);


    glBegin(GL_QUADS);

    // car body 1
    glColor3ub(39, 62, 84);
    glVertex2f(-0.94,-0.68);
    glVertex2f(-0.76,-0.68);
    glVertex2f(-0.76,-0.62);
    glVertex2f(-0.94,-0.62);

    // car body 2
    glColor3ub(86, 146, 153);
    glVertex2f(-0.94,-0.62);
    glVertex2f(-0.76,-0.62);
    glVertex2f(-0.84,-0.58);
    glVertex2f(-0.88,-0.58);


    glEnd();

    glPopMatrix();


    //car 2
    glPushMatrix();
    glTranslatef(tx2, ty2, 0);
    drawCircle(0.84,-0.90,0.015,255,255,255);

    drawCircle(0.90,-0.90,0.015,255,255,255);


    glBegin(GL_QUADS);

    // car body 1
    glColor3ub(39, 62, 84);
    glVertex2f(0.80,-0.90);
    glVertex2f(0.95,-0.90);
    glVertex2f(0.95,-0.85);
    glVertex2f(0.80,-0.85);

    // car body 2
    glColor3ub(86, 146, 153);
    glVertex2f(0.80,-0.85);
    glVertex2f(0.95,-0.85);
    glVertex2f(0.90,-0.81);
    glVertex2f(0.85,-0.81);

    glEnd();
    glPopMatrix();

    glPushMatrix();
    //car 3
    glTranslatef(tx2, ty2, 0);
    drawCircle(-0.14,-0.90,0.015,255,255,255);

    drawCircle(-0.20,-0.90,0.015,255,255,255);


    glBegin(GL_QUADS);

    // car 3 body 1
    glColor3ub(39, 62, 84);
    glVertex2f(-0.25,-0.90);
    glVertex2f(-0.08,-0.90);
    glVertex2f(-0.08,-0.84);
    glVertex2f(-0.25,-0.84);

    // car 3 body 2
    glColor3ub(86, 146, 153);
    glVertex2f(-0.25,-0.84);
    glVertex2f(-0.08,-0.84);
    glVertex2f(-0.14,-0.80);
    glVertex2f(-0.20,-0.80);

    glEnd();

    glPopMatrix();


    glBegin(GL_TRIANGLES);

    //building 1 tower part 3
    glColor3ub(124, 175, 191);
    glVertex2f(-0.92,0.65);
    glVertex2f(-0.88,0.65);
    glVertex2f(-0.90,0.80);


    glEnd();






    glFlush();

}

//scene 9


// ==========================================
// SCENE 7 - The End of an Era (pending)
// Add display7() and its variables when received.
// ==========================================

// ==========================================
// SCENE 8 - The Silence (pending)
// Add display8() and its variables when received.
// ==========================================

// ==========================================
// SCENE 9 - A New Beginning
// ==========================================
void display9(){

    // Sky
    glBegin(GL_QUADS);
    glColor3ub(65, 75, 78);
    glVertex2f(-1, 1);
    glVertex2f(1, 1);

    glColor3ub(145, 135, 115);
    glVertex2f(1, -0.65);
    glVertex2f(-1, -0.65);
    glEnd();

    // Sun is low/faint in the recovering landscape.
    drawCircle(laterSunX, laterSunY, 0.07, 230, 210, 160);

    // Ground
    glColor3ub(55, 50, 42);
    glBegin(GL_QUADS);
    glVertex2f(-1, -0.65);
    glVertex2f(1, -0.65);
    glVertex2f(1, -1);
    glVertex2f(-1, -1);
    glEnd();



    // Left Destroyed Building
    glColor3ub(85, 85, 80);
    glBegin(GL_POLYGON);
    glVertex2f(-0.98, -0.65);
    glVertex2f(-0.98, 0.48);
    glVertex2f(-0.88, 0.58);
    glVertex2f(-0.80, 0.46);
    glVertex2f(-0.72, 0.53);
    glVertex2f(-0.65, 0.36);
    glVertex2f(-0.56, 0.43);
    glVertex2f(-0.43, 0.25);
    glVertex2f(-0.43, -0.65);
    glEnd();

    // Left Building Exposed Concrete
    glColor3ub(115, 110, 100);
    glBegin(GL_POLYGON);
    glVertex2f(-0.98, 0.48);
    glVertex2f(-0.88, 0.58);
    glVertex2f(-0.80, 0.46);
    glVertex2f(-0.72, 0.53);
    glVertex2f(-0.78, 0.39);
    glVertex2f(-0.90, 0.35);
    glEnd();

    // Left Broken Windows
    glColor3ub(115, 110, 100);
    glBegin(GL_QUADS);
    glVertex2f(-0.90, 0.25);
    glVertex2f(-0.80, 0.25);
    glVertex2f(-0.80, 0.08);
    glVertex2f(-0.90, 0.08);

    glVertex2f(-0.69, 0.20);
    glVertex2f(-0.59, 0.20);
    glVertex2f(-0.59, 0.04);
    glVertex2f(-0.69, 0.04);

    glVertex2f(-0.90, -0.12);
    glVertex2f(-0.80, -0.12);
    glVertex2f(-0.80, -0.29);
    glVertex2f(-0.90, -0.29);

    glVertex2f(-0.68, -0.18);
    glVertex2f(-0.58, -0.18);
    glVertex2f(-0.58, -0.35);
    glVertex2f(-0.68, -0.35);
    glEnd();

    // Broken Window Glass
    glColor3ub(105, 115, 110);
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.90, 0.25);
    glVertex2f(-0.84, 0.25);
    glVertex2f(-0.90, 0.16);

    glVertex2f(-0.69, 0.20);
    glVertex2f(-0.64, 0.20);
    glVertex2f(-0.69, 0.12);
    glEnd();

    // Right Destroyed Building
    glColor3ub(85, 85, 80);
    glBegin(GL_POLYGON);
    glVertex2f(0.45, -0.65);
    glVertex2f(0.45, 0.22);
    glVertex2f(0.55, 0.38);
    glVertex2f(0.65, 0.28);
    glVertex2f(0.72, 0.43);

    glVertex2f(0.89, 0.42);
    glVertex2f(0.98, 0.25);
    glVertex2f(0.98, -0.65);
    glEnd();

    // Right Building Exposed Concrete
    glColor3ub(115, 110, 100);
    glBegin(GL_POLYGON);
    glVertex2f(0.72, 0.43);
    glVertex2f(0.81, 0.32);
    glVertex2f(0.89, 0.42);
    glVertex2f(0.84, 0.20);
    glVertex2f(0.75, 0.16);
    glEnd();

    // Right Broken Windows
    glColor3ub(115, 110, 100);
    glBegin(GL_QUADS);
    glVertex2f(0.55, 0.08);
    glVertex2f(0.65, 0.08);
    glVertex2f(0.65, -0.08);
    glVertex2f(0.55, -0.08);

    glVertex2f(0.77, 0.12);
    glVertex2f(0.88, 0.12);
    glVertex2f(0.88, -0.04);
    glVertex2f(0.77, -0.04);

    glVertex2f(0.55, -0.23);
    glVertex2f(0.65, -0.23);
    glVertex2f(0.65, -0.40);
    glVertex2f(0.55, -0.40);

    glVertex2f(0.78, -0.22);
    glVertex2f(0.88, -0.22);
    glVertex2f(0.88, -0.39);
    glVertex2f(0.78, -0.39);
    glEnd();

    // Building Cracks
    glColor3ub(25, 25, 23);
    glLineWidth(2);
    glBegin(GL_LINES);

    glVertex2f(-0.76, 0.45);
    glVertex2f(-0.82, 0.28);
    glVertex2f(-0.82, 0.28);
    glVertex2f(-0.75, 0.16);
    glVertex2f(-0.75, 0.16);
    glVertex2f(-0.80, -0.02);

    glVertex2f(-0.55, 0.30);
    glVertex2f(-0.59, 0.12);


    glVertex2f(0.70, 0.30);
    glVertex2f(0.75, 0.12);
    glVertex2f(0.75, 0.12);
    glVertex2f(0.68, -0.05);
    glVertex2f(0.77, -0.5);
    glVertex2f(0.63, -0.45);




    glEnd();

    // Moss Growing on Left Building
    glColor3ub(35, 105, 45);

    // Upper Moss Patch
    glBegin(GL_QUADS);
    glVertex2f(-0.97, 0.33);
    glVertex2f(-0.97 + 0.25 * moss, 0.33);
    glVertex2f(-0.97 + 0.25 * moss, 0.37);
    glVertex2f(-0.97, 0.37);
    glEnd();

    // Middle Moss Patch
    glBegin(GL_QUADS);
    glVertex2f(-0.95, -0.05);
    glVertex2f(-0.95 + 0.22 * moss, -0.05);
    glVertex2f(-0.95 + 0.22 * moss, 0.02);
    glVertex2f(-0.95, 0.02);
    glEnd();



    // Moss Growing on Right Building
    glColor3ub(35, 105, 45);

    glBegin(GL_QUADS);
    glVertex2f(0.47, 0.02);
    glVertex2f(0.47 + 0.24 * moss, 0.02);
    glVertex2f(0.47 + 0.24 * moss, 0.09);
    glVertex2f(0.47, 0.09);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(0.94, -0.15);
    glVertex2f(0.94 - 0.22 * moss, -0.15);
    glVertex2f(0.94 - 0.22 * moss, -0.08);
    glVertex2f(0.94, -0.08);
    glEnd();



    // Moss on Building Walls
    glColor3ub(35, 105, 45);
    glBegin(GL_QUADS);
    glVertex2f(-0.57, -0.35);
    glVertex2f(-0.57 + 0.10 * moss, -0.35);
    glVertex2f(-0.57 + 0.10 * moss, -0.18);
    glVertex2f(-0.57, -0.18);

    glVertex2f(0.89, -0.40);
    glVertex2f(0.89 - 0.10 * moss, -0.40);
    glVertex2f(0.89 - 0.10 * moss, -0.22);
    glVertex2f(0.89, -0.22);
    glEnd();

    // Rubble
    glColor3ub(100, 90, 78);
    glBegin(GL_TRIANGLES);

    glVertex2f(-0.98, -0.65);
    glVertex2f(-0.75, -0.65);
    glVertex2f(-0.86, -0.43);

    glVertex2f(-0.58, -0.65);
    glVertex2f(-0.32, -0.65);
    glVertex2f(-0.45, -0.48);

    glVertex2f(0.28, -0.65);
    glVertex2f(0.50, -0.65);
    glVertex2f(0.38, -0.47);

    glVertex2f(0.70, -0.65);
    glVertex2f(0.98, -0.65);
    glVertex2f(0.83, -0.45);
    glEnd();

    // Small Broken Concrete Pieces
    glColor3ub(120, 110, 95);
    glBegin(GL_QUADS);

    glVertex2f(-0.62, -0.78);
    glVertex2f(-0.49, -0.76);
    glVertex2f(-0.46, -0.85);
    glVertex2f(-0.59, -0.89);

    glVertex2f(0.45, -0.78);
    glVertex2f(0.58, -0.77);
    glVertex2f(0.63, -0.86);
    glVertex2f(0.49, -0.90);

    glEnd();

    // Ground Cracks
    glColor3ub(25, 25, 20);
    glLineWidth(2);
    glBegin(GL_LINES);

    glVertex2f(-0.15, -0.70);
    glVertex2f(-0.22, -0.82);
    glVertex2f(-0.22, -0.82);
    glVertex2f(-0.12, -0.92);

    glVertex2f(0.18, -0.72);
    glVertex2f(0.28, -0.82);
    glVertex2f(0.28, -0.82);
    glVertex2f(0.20, -0.95);

    glVertex2f(-0.70, -0.88);
    glVertex2f(-0.62, -0.95);

    glVertex2f(0.72, -0.88);
    glVertex2f(0.65, -0.96);

    glEnd();


    // Growing Tree
    glPushMatrix();
    glTranslatef(0.0, -0.65, 0);
    glScalef(treeSize, treeSize, 1);

    // Tree Trunk
    glColor3ub(95, 55, 28);
    glBegin(GL_POLYGON);
    glVertex2f(-0.055, 0.0);
    glVertex2f(0.055, 0.0);
    glVertex2f(0.045, 0.30);
    glVertex2f(0.075, 0.48);
    glVertex2f(0.035, 0.55);
    glVertex2f(-0.025, 0.48);
    glVertex2f(-0.045, 0.30);
    glEnd();

    // Left Main Branch
    glColor3ub(95, 55, 28);
    glBegin(GL_POLYGON);
    glVertex2f(-0.025, 0.38);
    glVertex2f(-0.075, 0.55);
    glVertex2f(-0.22, 0.72);
    glVertex2f(-0.19, 0.76);
    glVertex2f(-0.04, 0.62);
    glVertex2f(0.025, 0.46);
    glEnd();

    // Right Main Branch
    glBegin(GL_POLYGON);
    glVertex2f(0.025, 0.40);
    glVertex2f(0.07, 0.58);
    glVertex2f(0.21, 0.75);
    glVertex2f(0.24, 0.72);
    glVertex2f(0.11, 0.52);
    glVertex2f(0.045, 0.35);
    glEnd();

    // Small Left Branch
    glBegin(GL_LINES);
    glVertex2f(-0.12, 0.62);
    glVertex2f(-0.20, 0.83);
    glVertex2f(-0.20, 0.83);
    glVertex2f(-0.25, 0.87);

    // Small Right Branch
    glVertex2f(0.13, 0.62);
    glVertex2f(0.19, 0.85);
    glVertex2f(0.19, 0.85);
    glVertex2f(0.25, 0.88);
    glEnd();

    // Dark Green Foliage
    drawCircle(-0.20, 0.84, 0.17, 25, 95, 30);
    drawCircle(0.20, 0.85, 0.18, 25, 100, 30);
    drawCircle(0.0, 0.98, 0.20, 20, 90, 25);

    // Middle Green Foliage
    drawCircle(-0.13, 0.98, 0.17, 35, 125, 35);
    drawCircle(0.14, 1.00, 0.18, 40, 130, 35);
    drawCircle(0.0, 1.15, 0.19, 35, 120, 30);

    // Upper Foliage
    drawCircle(-0.08, 1.18, 0.15, 45, 145, 45);
    drawCircle(0.10, 1.19, 0.16, 50, 150, 45);
    drawCircle(0.0, 1.32, 0.15, 55, 155, 50);

    // Light Green Highlights
    drawCircle(-0.20, 0.91, 0.07, 65, 165, 55);
    drawCircle(0.12, 1.08, 0.08, 70, 175, 60);
    drawCircle(-0.02, 1.30, 0.06, 85, 180, 65);
    drawCircle(0.24, 0.88, 0.06, 65, 155, 45);

    glPopMatrix();


    //Moss on Ground
    glColor3ub(35, 105, 45);
    glBegin(GL_QUADS);
    glVertex2f(-0.9, -0.94);
    glVertex2f(-0.9 + 0.25 * moss, -0.94);
    glVertex2f(-0.9 + 0.25 * moss, -0.85);
    glVertex2f(-0.9, -0.85);
    glEnd();


    glBegin(GL_QUADS);
    glVertex2f(-0.22, -0.96);
    glVertex2f(-0.22 + 0.25 * moss, -0.96);
    glVertex2f(-0.22 + 0.25 * moss, -0.84);
    glVertex2f(-0.22, -0.84);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(0.77, -0.8);
    glVertex2f(0.77 + 0.25 * moss, -0.8);
    glVertex2f(0.77 + 0.25 * moss, -0.89);
    glVertex2f(0.77, -0.89);
    glEnd();

    glFlush();
}

// ==========================================
// SCENE 7 AND 8 DRAWING HELPERS
// ==========================================
void drawS78Building(float left, float right, float top, int r, int g, int b, int damaged)
{
    int i;
    glColor3ub(r,g,b);
    glBegin(GL_QUADS);
        glVertex2f(left,-0.75f); glVertex2f(right,-0.75f);
        glVertex2f(right,top); glVertex2f(left,top);
    glEnd();
    // Windows
    glColor3ub(255,235,30);
    for(i=0;i<3;i++) {
        float x=left+0.025f+i*((right-left-0.07f)/3.0f);
        if(x+0.025f<right) {
            glBegin(GL_QUADS);
                glVertex2f(x,-0.68f); glVertex2f(x+0.025f,-0.68f);
                glVertex2f(x+0.025f,top-0.07f); glVertex2f(x,top-0.07f);
            glEnd();
        }
    }
    if(damaged) {
        glColor3ub(65,65,70);
        glBegin(GL_TRIANGLES);
            glVertex2f(left,top); glVertex2f(right,top);
            glVertex2f((left+right)/2.0f,top+0.09f);
        glEnd();
    }
}

void drawS78Car(float x, float y, int overturned)
{
    glPushMatrix();
    glTranslatef(x,y,0);
    if(overturned) glRotatef(180,0,0,1);
    glColor3ub(235,225,145);
    glBegin(GL_QUADS);
        glVertex2f(-0.10f,0.02f); glVertex2f(0.10f,0.02f);
        glVertex2f(0.10f,0.07f); glVertex2f(-0.10f,0.07f);
        glVertex2f(-0.06f,0.07f); glVertex2f(0.06f,0.07f);
        glVertex2f(0.04f,0.12f); glVertex2f(-0.04f,0.12f);
    glEnd();
    glColor3ub(110,180,220);
    glBegin(GL_QUADS);
        glVertex2f(-0.045f,0.075f); glVertex2f(0.045f,0.075f);
        glVertex2f(0.03f,0.11f); glVertex2f(-0.03f,0.11f);
    glEnd();
    glColor3ub(35,35,40);
    drawCircle(-0.06f,0.025f,0.025f,35,35,40);
    drawCircle(0.06f,0.025f,0.025f,35,35,40);
    glPopMatrix();
}

void drawS78Sky(int aftermath)
{
    glBegin(GL_QUADS);
        if(!aftermath) glColor3ub(255,130,20); else glColor3ub(90,90,130);
        glVertex2f(-1,1); glVertex2f(1,1);
        if(!aftermath) glColor3ub(255,175,80); else glColor3ub(130,120,150);
        glVertex2f(1,0.1f); glVertex2f(-1,0.1f);
        glVertex2f(-1,0.1f); glVertex2f(1,0.1f);
        if(!aftermath) glColor3ub(60,140,230); else glColor3ub(170,160,175);
        glVertex2f(1,-0.75f); glVertex2f(-1,-0.75f);
    glEnd();
}

void drawS78Buildings(int aftermath)
{
    drawS78Building(-1.00f,-0.82f,aftermath?-0.05f:0.00f,200,20,20,aftermath);
    drawS78Building(-0.80f,-0.60f,aftermath?0.00f:0.10f,230,160,40,aftermath);
    drawS78Building(-0.58f,-0.40f,aftermath?-0.12f:0.00f,20,25,70,aftermath);
    drawS78Building(-0.40f,-0.06f,aftermath?0.08f:0.15f,15,20,150,aftermath);
    drawS78Building(0.00f,0.20f,aftermath?-0.04f:0.05f,215,110,20,aftermath);
    drawS78Building(0.22f,0.40f,aftermath?0.08f:0.28f,90,30,190,aftermath);
    drawS78Building(0.42f,0.62f,aftermath?0.03f:0.12f,110,230,30,aftermath);
    drawS78Building(0.64f,0.98f,aftermath?-0.03f:0.03f,40,200,50,aftermath);
}

void drawS78Bridge(int aftermath)
{
    int i;
    glColor3ub(70,90,115);
    for(i=0;i<5;i++) {
        glPushMatrix(); glTranslatef(-0.84f+i*0.42f,0,0);
        glBegin(GL_QUADS);
            glVertex2f(-0.03f,-0.75f); glVertex2f(0.03f,-0.75f);
            glVertex2f(0.03f,-0.40f); glVertex2f(-0.03f,-0.40f);
            glVertex2f(-0.10f,-0.20f); glVertex2f(0.10f,-0.20f);
            glVertex2f(0.03f,-0.40f); glVertex2f(-0.03f,-0.40f);
        glEnd(); glPopMatrix();
    }
    glColor3ub(80,95,115);
    glBegin(GL_QUADS);
        glVertex2f(-1,-0.20f); glVertex2f(1,-0.20f);
        glVertex2f(1,-0.08f); glVertex2f(-1,-0.08f);
    glEnd();
    if(aftermath) {
        glColor3ub(55,55,65);
        glBegin(GL_TRIANGLES);
            glVertex2f(-0.12f,-0.08f); glVertex2f(-0.02f,-0.08f); glVertex2f(-0.07f,-0.18f);
            glVertex2f(-0.52f,-0.08f); glVertex2f(-0.44f,-0.08f); glVertex2f(-0.48f,-0.16f);
            glVertex2f(0.30f,-0.20f); glVertex2f(0.50f,-0.20f); glVertex2f(0.40f,-0.33f);
        glEnd();
    }
}

void display7() {

    glShadeModel(GL_SMOOTH);

/*
    //sky
    glColor3ub(95, 164, 237);
    glVertex2f(-1,-0.5);

    glColor3ub(95, 164, 237);
    glVertex2f(1,-0.5);

    glColor3ub(242, 181, 90);
    glVertex2f(1,1);

    glColor3ub(242, 181, 90);
    glVertex2f(-1,1);
*/

    // Sky background (keep your existing sky colours here).
    glBegin(GL_QUADS);
    glColor3ub(95, 164, 237);
    glVertex2f(-1,-0.5);

    glColor3ub(95, 164, 237);
    glVertex2f(1,-0.5);

    glColor3ub(36, 42, 133);
    glVertex2f(1,1);

    glColor3ub(36, 42, 133);
    glVertex2f(-1,1);
    glEnd();

    // Sun continues from the previous scene.
    // Moon appears after sunset.
    drawCircle(moonX, 0.72, 0.09, 230, 230, 210);
    // SKY COLOUR CHANGE: laterSunX near the right edge indicates sunset;
    // darken the sky here to lead into the later aftermath scenes.

    glBegin(GL_QUADS);

    // road
    glColor3ub(150,150,150);
    glVertex2f(-1,-1);
    glVertex2f(1,-1);
    glVertex2f(1,-0.5);
    glVertex2f(-1,-0.5);

    //building 1
    glColor3ub(63, 84, 105);
    glVertex2f(-1,-0.5);
    glVertex2f(-0.8,-0.5);
    glVertex2f(-0.8,0.2);
    glVertex2f(-1,0.2);

    //building 1 windows 1
    glColor3ub(248, 255, 51);
    glVertex2f(-0.97,-0.4);
    glVertex2f(-0.93,-0.4);
    glVertex2f(-0.93,0.1);
    glVertex2f(-0.97,0.1);

    //building 1 windows 2
    glColor3ub(248, 255, 51);
    glVertex2f(-0.87,-0.4);
    glVertex2f(-0.83,-0.4);
    glVertex2f(-0.83,0.1);
    glVertex2f(-0.87,0.1);

    //building 1 tower
    glColor3ub(124, 175, 191);
    glVertex2f(-0.95,0.2);
    glVertex2f(-0.85,0.2);
    glVertex2f(-0.88,0.55);
    glVertex2f(-0.92,0.55);

    //building 1 tower part 2
    glColor3ub(124, 175, 191);
    glVertex2f(-0.92,0.55);
    glVertex2f(-0.88,0.55);
    glVertex2f(-0.84,0.65);
    glVertex2f(-0.96,0.65);

    //building 2
    glColor3ub(128, 188, 196);
    glVertex2f(-0.8,-0.5);
    glVertex2f(-0.6,-0.5);
    glVertex2f(-0.6,0.3);
    glVertex2f(-0.8,0.3);

    //building 2 windows 1
    glColor3ub(248, 255, 51);
    glVertex2f(-0.77,-0.45);
    glVertex2f(-0.73,-0.45);
    glVertex2f(-0.73,0.25);
    glVertex2f(-0.77,0.25);

    //building 2 windows 2
    glColor3ub(248, 255, 51);
    glVertex2f(-0.63,-0.45);
    glVertex2f(-0.67,-0.45);
    glVertex2f(-0.67,0.25);
    glVertex2f(-0.63,0.25);

    //building 2 design
    glColor3ub(92, 137, 148);
    glVertex2f(-0.8,0.3);
    glVertex2f(-0.6,0.3);
    glVertex2f(-0.6,0.45);
    glVertex2f(-0.75,0.45);

    //building 3
    glColor3ub(86, 130, 166);
    glVertex2f(-0.6,-0.5);
    glVertex2f(-0.4,-0.5);
    glVertex2f(-0.4,0.25);
    glVertex2f(-0.6,0.25);

    //building 3 windows 1
    glColor3ub(248, 255, 51);
    glVertex2f(-0.57,-0.43);
    glVertex2f(-0.53,-0.43);
    glVertex2f(-0.53,0.20);
    glVertex2f(-0.57,0.20);

    //building 3 windows 2
    glColor3ub(248, 255, 51);
    glVertex2f(-0.43,-0.43);
    glVertex2f(-0.47,-0.43);
    glVertex2f(-0.47,0.20);
    glVertex2f(-0.43,0.20);

    //building 3 design
    glColor3ub(49, 90, 115);
    glVertex2f(-0.57,0.25);
    glVertex2f(-0.43,0.25);
    glVertex2f(-0.43,0.30);
    glVertex2f(-0.57,0.30);

    //building 5
    glColor3ub(49, 90, 115);
    glVertex2f(-0.40,-0.5);
    glVertex2f(-0.0,-0.5);
    glVertex2f(-0.0,0.10);
    glVertex2f(-0.40,0.10);

    //building 5 part 2
    glColor3ub(49, 90, 115);
    glVertex2f(-0.35,0.10);
    glVertex2f(-0.10,0.10);
    glVertex2f(-0.10,0.35);
    glVertex2f(-0.35,0.35);

    //building 5 design
    glColor3ub(49, 90, 115);
    glVertex2f(-0.32,0.35);
    glVertex2f(-0.13,0.35);
    glVertex2f(-0.13,0.42);
    glVertex2f(-0.32,0.42);

    //building 5 design part 2
    glColor3ub(49, 90, 115);
    glVertex2f(-0.32,0.42);
    glVertex2f(-0.13,0.42);
    glVertex2f(-0.17,0.5);
    glVertex2f(-0.28,0.5);

    //building 5 design part 3
    glColor3ub(49, 90, 115);
    glVertex2f(-0.21,0.5);
    glVertex2f(-0.24,0.5);
    glVertex2f(-0.24,0.7);
    glVertex2f(-0.21,0.7);

    //building 5 windows 1
    glColor3ub(248, 255, 51);
    glVertex2f(-0.37,-0.45);
    glVertex2f(-0.34,-0.45);
    glVertex2f(-0.34,0.05);
    glVertex2f(-0.37,0.05);

    //building 5 windows 2
    glColor3ub(248, 255, 51);
    glVertex2f(-0.31,-0.45);
    glVertex2f(-0.28,-0.45);
    glVertex2f(-0.28,0.3);
    glVertex2f(-0.31,0.3);

    //building 5 windows 3
    glColor3ub(248, 255, 51);
    glVertex2f(-0.24,-0.45);
    glVertex2f(-0.21,-0.45);
    glVertex2f(-0.21,0.3);
    glVertex2f(-0.24,0.3);

    //building 5 windows 4
    glColor3ub(248, 255, 51);
    glVertex2f(-0.17,-0.45);
    glVertex2f(-0.14,-0.45);
    glVertex2f(-0.14,0.3);
    glVertex2f(-0.17,0.3);

    //building 5 windows 5
    glColor3ub(248, 255, 51);
    glVertex2f(-0.10,-0.45);
    glVertex2f(-0.07,-0.45);
    glVertex2f(-0.07,0.05);
    glVertex2f(-0.10,0.05);

    //building 7
    glColor3ub(41, 108, 140);
    glVertex2f(0.10,-0.5);
    glVertex2f(0.30,-0.5);
    glVertex2f(0.30,0.35);
    glVertex2f(0.10,0.50);

    //building 7 windows 1
    glColor3ub(248, 255, 51);
    glVertex2f(0.20,-0.4);
    glVertex2f(0.25,-0.4);
    glVertex2f(0.25,0.30);
    glVertex2f(0.20,0.30);

    //building 6
    glColor3ub(104, 101, 128);
    glVertex2f(-0.05,-0.5);
    glVertex2f(0.15,-0.5);
    glVertex2f(0.15,0.25);
    glVertex2f(-0.05,0.25);

    //building 6 windows 1
    glColor3ub(248, 255, 51);
    glVertex2f(-0.02,-0.4);
    glVertex2f(0.02,-0.4);
    glVertex2f(0.02,0.20);
    glVertex2f(-0.02,0.20);

    //building 6 windows 2
    glColor3ub(248, 255, 51);
    glVertex2f(0.08,-0.4);
    glVertex2f(0.12,-0.4);
    glVertex2f(0.12,0.20);
    glVertex2f(0.08,0.20);

    //building 10
    glColor3ub(124, 175, 191);
    glVertex2f(0.85,-0.5);
    glVertex2f(1.05,-0.5);
    glVertex2f(1.05,0.40);
    glVertex2f(0.85,0.40);

    //building 10 windows 1
    glColor3ub(248, 255, 51);
    glVertex2f(0.91,-0.45);
    glVertex2f(0.95,-0.45);
    glVertex2f(0.95,0.35);
    glVertex2f(0.91,0.35);

    //building 10 windows 2
    glColor3ub(248, 255, 51);
    glVertex2f(0.98,-0.45);
    glVertex2f(1.02,-0.45);
    glVertex2f(1.02,0.35);
    glVertex2f(0.98,0.35);

    //building 9
    glColor3ub(100, 109, 140);
    glVertex2f(0.49,-0.5);
    glVertex2f(0.88,-0.5);
    glVertex2f(0.88,0.20);
    glVertex2f(0.49,0.20);

    glEnd();

    drawCircle(0.68,0.17,0.201,100, 109, 140);

    glBegin(GL_QUADS);

    //building 8
    glColor3ub(114, 151, 163);
    glVertex2f(0.30,-0.5);
    glVertex2f(0.49,-0.5);
    glVertex2f(0.49,0.32);
    glVertex2f(0.30,0.32);

    //building 8 tower
    /*glColor3ub(120, 150, 91);
    glVertex2f(0.36,0.32);
    glVertex2f(0.42,0.32);
    glVertex2f(0.40,0.55);
    glVertex2f(0.38,0.55);*/

    glEnd();

    glLineWidth(5);
    glBegin(GL_LINES);
    glColor3ub(55, 61, 79);
    glVertex2f(0.35, 0.32);
    glVertex2f(0.38, 0.45);

    glColor3ub(55, 61, 79);
    glVertex2f(0.38, 0.32);
    glVertex2f(0.38, 0.45);

    glColor3ub(55, 61, 79);
    glVertex2f(0.41, 0.32);
    glVertex2f(0.38, 0.45);
    glEnd();

    drawCircle(0.38,0.45,0.01, 255, 20, 10);

    glPushMatrix();

    glTranslatef(0.38, 0.45, 0);

    glScalef(signalSize, signalSize, 1.0);

    drawCircleAlpha(0, 0, 0.05, 255, 0, 0, 0.25);

    glPopMatrix();

    glBegin(GL_QUADS);

    //building 8 windows 1
    glColor3ub(248, 255, 51);
    glVertex2f(0.33,-0.45);
    glVertex2f(0.37,-0.45);
    glVertex2f(0.37,0.28);
    glVertex2f(0.33,0.28);

    //building 8 windows 2
    glColor3ub(248, 255, 51);
    glVertex2f(0.41,-0.45);
    glVertex2f(0.45,-0.45);
    glVertex2f(0.45,0.28);
    glVertex2f(0.41,0.28);

    //building 9 windows 1
    glColor3ub(248, 255, 51);
    glVertex2f(0.52,-0.45);
    glVertex2f(0.56,-0.45);
    glVertex2f(0.56,0.15);
    glVertex2f(0.52,0.15);

    //building 9 windows 2
    glColor3ub(248, 255, 51);
    glVertex2f(0.59,-0.45);
    glVertex2f(0.63,-0.45);
    glVertex2f(0.63,0.15);
    glVertex2f(0.59,0.15);

    //building 9 windows 3
    glColor3ub(248, 255, 51);
    glVertex2f(0.66,-0.45);
    glVertex2f(0.70,-0.45);
    glVertex2f(0.70,0.15);
    glVertex2f(0.66,0.15);

    //building 9 windows 4
    glColor3ub(248, 255, 51);
    glVertex2f(0.73,-0.45);
    glVertex2f(0.77,-0.45);
    glVertex2f(0.77,0.15);
    glVertex2f(0.73,0.15);

    //building 9 windows 5
    glColor3ub(248, 255, 51);
    glVertex2f(0.80,-0.45);
    glVertex2f(0.84,-0.45);
    glVertex2f(0.84,0.15);
    glVertex2f(0.80,0.15);

    //metro bridge 1
    glColor3ub(119, 143, 166);
    glVertex2f(-0.95,-0.50);
    glVertex2f(-0.85,-0.50);
    glVertex2f(-0.85,-0.20);
    glVertex2f(-0.95,-0.20);

    //metro bridge 2
    glColor3ub(119, 143, 166);
    glVertex2f(-0.55,-0.50);
    glVertex2f(-0.45,-0.50);
    glVertex2f(-0.45,-0.20);
    glVertex2f(-0.55,-0.20);

    //metro bridge 3
    glColor3ub(119, 143, 166);
    glVertex2f(-0.15,-0.50);
    glVertex2f(-0.05,-0.50);
    glVertex2f(-0.05,-0.20);
    glVertex2f(-0.15,-0.20);

    //metro bridge 4
    glColor3ub(119, 143, 166);
    glVertex2f(0.25,-0.50);
    glVertex2f(0.35,-0.50);
    glVertex2f(0.35,-0.20);
    glVertex2f(0.25,-0.20);

    //metro bridge 5
    glColor3ub(119, 143, 166);
    glVertex2f(0.65,-0.50);
    glVertex2f(0.75,-0.50);
    glVertex2f(0.75,-0.20);
    glVertex2f(0.65,-0.20);

    //metro section 1
    glColor3ub(119, 143, 166);
    glVertex2f(0.65,-0.20);
    glVertex2f(0.75,-0.20);
    glVertex2f(0.80,-0.10);
    glVertex2f(0.60,-0.10);

    //metro section 2
    glColor3ub(119, 143, 166);
    glVertex2f(0.25,-0.20);
    glVertex2f(0.35,-0.20);
    glVertex2f(0.40,-0.10);
    glVertex2f(0.20,-0.10);

    //metro section 3
    glColor3ub(119, 143, 166);
    glVertex2f(-0.15,-0.20);
    glVertex2f(-0.05,-0.20);
    glVertex2f(0.0,-0.10);
    glVertex2f(-0.20,-0.10);

    //metro section 4
    glColor3ub(119, 143, 166);
    glVertex2f(-0.55,-0.20);
    glVertex2f(-0.45,-0.20);
    glVertex2f(-0.40,-0.10);
    glVertex2f(-0.60,-0.10);

    //metro section 5
    glColor3ub(119, 143, 166);
    glVertex2f(-0.95,-0.20);
    glVertex2f(-0.85,-0.20);
    glVertex2f(-0.80,-0.10);
    glVertex2f(-1,-0.10);

    //metro track 1
    glColor3ub(150, 150, 150);
    glVertex2f(-1,-0.10);
    glVertex2f(1,-0.10);
    glVertex2f(1,-0.05);
    glVertex2f(-1,-0.05);

    //metro track 2
    glColor3ub(119, 143, 166);
    glVertex2f(-1,-0.05);
    glVertex2f(1,-0.05);
    glVertex2f(1,0);
    glVertex2f(-1,0);

    glEnd();

    glPushMatrix();
    glTranslatef(tx, ty, 0);

    glBegin(GL_QUADS);
    //train segment 1
    glColor3ub(62, 29, 128);
    glVertex2f(0.35,0);
    glVertex2f(0.55,0);
    glVertex2f(0.55,0.1);
    glVertex2f(0.45,0.1);

    //train segment 2
    glColor3ub(62, 29, 128);
    glVertex2f(0.60,0);
    glVertex2f(0.80,0);
    glVertex2f(0.80,0.1);
    glVertex2f(0.60,0.1);

    //train segment 3
    glColor3ub(62, 29, 128);
    glVertex2f(0.85,0);
    glVertex2f(1.05,0);
    glVertex2f(1.05,0.1);
    glVertex2f(0.85,0.1);

    //train door 1
    glColor3ub(200, 200, 150);
    glVertex2f(0.45,0);
    glVertex2f(0.48,0);
    glVertex2f(0.48,0.06);
    glVertex2f(0.45,0.06);

    //train door 2
    glColor3ub(200, 200, 150);
    glVertex2f(0.65,0);
    glVertex2f(0.68,0);
    glVertex2f(0.68,0.06);
    glVertex2f(0.65,0.06);

    //train door 3
    glColor3ub(200, 200, 150);
    glVertex2f(0.73,0);
    glVertex2f(0.76,0);
    glVertex2f(0.76,0.06);
    glVertex2f(0.73,0.06);

    //train door 4
    glColor3ub(200, 200, 150);
    glVertex2f(0.90,0);
    glVertex2f(0.93,0);
    glVertex2f(0.93,0.06);
    glVertex2f(0.90,0.06);

    //train door 5
    glColor3ub(200, 200, 150);
    glVertex2f(0.98,0);
    glVertex2f(1.01,0);
    glVertex2f(1.01,0.06);
    glVertex2f(0.98,0.06);

    //train windows 1
    glColor3ub(200, 200, 150);
    glVertex2f(0.50,0.03);
    glVertex2f(0.52,0.03);
    glVertex2f(0.52,0.06);
    glVertex2f(0.50,0.06);

    //train windows 2
    glColor3ub(200, 200, 150);
    glVertex2f(0.70,0.03);
    glVertex2f(0.72,0.03);
    glVertex2f(0.72,0.06);
    glVertex2f(0.70,0.06);

    //train windows 3
    glColor3ub(200, 200, 150);
    glVertex2f(0.94,0.03);
    glVertex2f(0.96,0.03);
    glVertex2f(0.96,0.06);
    glVertex2f(0.94,0.06);
    glEnd();
    glPopMatrix();

    //car1
    glPushMatrix();
    glTranslatef(tx1, ty1, 0);
    drawCircle(-0.82,-0.68,0.02,255,255,255);

    drawCircle(-0.90,-0.68,0.02,255,255,255);

    glBegin(GL_QUADS);

    // car body 1
    glColor3ub(39, 62, 84);
    glVertex2f(-0.94,-0.68);
    glVertex2f(-0.76,-0.68);
    glVertex2f(-0.76,-0.62);
    glVertex2f(-0.94,-0.62);

    // car body 2
    glColor3ub(86, 146, 153);
    glVertex2f(-0.94,-0.62);
    glVertex2f(-0.76,-0.62);
    glVertex2f(-0.84,-0.58);
    glVertex2f(-0.88,-0.58);

    glEnd();

    glPopMatrix();

    //car 2
    glPushMatrix();
    glTranslatef(tx2, ty2, 0);
    drawCircle(0.84,-0.90,0.015,255,255,255);

    drawCircle(0.90,-0.90,0.015,255,255,255);

    glBegin(GL_QUADS);

    // car body 1
    glColor3ub(39, 62, 84);
    glVertex2f(0.80,-0.90);
    glVertex2f(0.95,-0.90);
    glVertex2f(0.95,-0.85);
    glVertex2f(0.80,-0.85);

    // car body 2
    glColor3ub(86, 146, 153);
    glVertex2f(0.80,-0.85);
    glVertex2f(0.95,-0.85);
    glVertex2f(0.90,-0.81);
    glVertex2f(0.85,-0.81);

    glEnd();
    glPopMatrix();

    glPushMatrix();
    //car 3
    glTranslatef(tx2, ty2, 0);
    drawCircle(-0.14,-0.90,0.015,255,255,255);

    drawCircle(-0.20,-0.90,0.015,255,255,255);

    glBegin(GL_QUADS);

    // car 3 body 1
    glColor3ub(39, 62, 84);
    glVertex2f(-0.25,-0.90);
    glVertex2f(-0.08,-0.90);
    glVertex2f(-0.08,-0.84);
    glVertex2f(-0.25,-0.84);

    // car 3 body 2
    glColor3ub(86, 146, 153);
    glVertex2f(-0.25,-0.84);
    glVertex2f(-0.08,-0.84);
    glVertex2f(-0.14,-0.80);
    glVertex2f(-0.20,-0.80);

    glEnd();

    glPopMatrix();

    glBegin(GL_TRIANGLES);

    //building 1 tower part 3
    glColor3ub(124, 175, 191);
    glVertex2f(-0.92,0.65);
    glVertex2f(-0.88,0.65);
    glVertex2f(-0.90,0.80);

    glEnd();

    // SCENE 7 - Display three bombs and flickering fire
    if(bombsVisible())
    {

        for(int i = 0; i < 3; i++)
        {
            // Bomb hanging / falling
            if(s78BombState[i] == 0 || s78BombState[i] == 1)
            {
                drawBomb(s78BombX[i], s78BombY[i]);
            }
            // Fire after bomb impact
            else if(s78BombState[i] == 2)
            {
                drawFire(s78BombX[i], s78FireY[i], s78BombTimer[i]);
            }
        }
    }

    glFlush();

}

// ==========================================
// SCENE 8 - The Silence (Aftermath)
// ==========================================

// One smoke line: five dark puffs rising, growing and fading
void drawSmokeLine(GLfloat x, GLfloat y, GLfloat offset)
{
    for(int i = 0; i < 5; i++)
    {
        GLfloat p = s8Smoke + offset + i * 0.2f;
        while(p >= 1) p -= 1;

        drawCircleAlpha(x + p * 0.18f + 0.02f * sin(p * 12), y + p * 0.85f, 0.03f + p * 0.08f, 0, 0, 0, 0.55f * (1 - p));
    }
}

// Broken car
void drawCar8(GLfloat x, GLfloat y)
{
    drawCircle(x + 0.03, y, 0.02, 200, 200, 200);

    drawCircle(x - 0.05, y, 0.02, 200, 200, 200);

    glBegin(GL_QUADS);

    // car body 1
    glColor3ub(30, 45, 60);
    glVertex2f(x - 0.09, y);
    glVertex2f(x + 0.09, y);
    glVertex2f(x + 0.09, y + 0.06);
    glVertex2f(x - 0.09, y + 0.06);

    // car body 2
    glColor3ub(55, 95, 100);
    glVertex2f(x - 0.09, y + 0.06);
    glVertex2f(x + 0.09, y + 0.06);
    glVertex2f(x + 0.01, y + 0.10);
    glVertex2f(x - 0.03, y + 0.10);

    glEnd();
}

// One short stone hill
void drawStoneHill(GLfloat x, GLfloat y, GLfloat s)
{
    glPushMatrix();
    glTranslatef(x, y, 0);
    glScalef(s, s, 1);

    glBegin(GL_TRIANGLES);

    // middle stone
    glColor3ub(70, 70, 72);
    glVertex2f(-0.16, 0);
    glVertex2f(0.16, 0);
    glVertex2f(0, 0.13);

    // left stone
    glColor3ub(90, 90, 92);
    glVertex2f(-0.20, 0);
    glVertex2f(-0.04, 0);
    glVertex2f(-0.10, 0.07);

    // right stone
    glColor3ub(55, 55, 58);
    glVertex2f(0.04, 0);
    glVertex2f(0.20, 0);
    glVertex2f(0.11, 0.06);

    glEnd();

    glPopMatrix();
}

void display8() {

    glShadeModel(GL_SMOOTH);

    // Sky (smoky, glowing from the fires)
    glBegin(GL_QUADS);
    glColor3ub(45, 42, 50);
    glVertex2f(-1, 1);
    glVertex2f(1, 1);
    glColor3ub(150, 90, 70);
    glVertex2f(1, -0.5);
    glVertex2f(-1, -0.5);
    glEnd();

    // Dim moon
    drawCircle(moonX, 0.72, 0.09, 170, 165, 150);

    // road
    glBegin(GL_QUADS);
    glColor3ub(105, 105, 105);
    glVertex2f(-1, -1);
    glVertex2f(1, -1);
    glVertex2f(1, -0.5);
    glVertex2f(-1, -0.5);
    glEnd();

    // BROKEN BUILDINGS (flat base, jagged broken top)

    //building 1
    glColor3ub(45, 60, 78);
    glBegin(GL_QUADS);
    glVertex2f(-1, -0.5);
    glVertex2f(-0.8, -0.5);
    glVertex2f(-0.8, 0.2);
    glVertex2f(-1, 0.2);
    glEnd();

    //tower 1 (left tower)
    glColor3ub(100, 145, 160);
    glBegin(GL_QUADS);
    glVertex2f(-0.95, 0.2);
    glVertex2f(-0.85, 0.2);
    glVertex2f(-0.88, 0.55);
    glVertex2f(-0.92, 0.55);

    //tower 1 part 2
    glVertex2f(-0.92, 0.55);
    glVertex2f(-0.88, 0.55);
    glVertex2f(-0.84, 0.65);
    glVertex2f(-0.96, 0.65);
    glEnd();

    //tower 1 broken top
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.92, 0.65);
    glVertex2f(-0.90, 0.65);
    glVertex2f(-0.915, 0.72);
    glVertex2f(-0.90, 0.65);
    glVertex2f(-0.88, 0.65);
    glVertex2f(-0.89, 0.69);
    glEnd();

    //building 2
    glColor3ub(90, 130, 138);
    glBegin(GL_QUADS);
    glVertex2f(-0.8, -0.5);
    glVertex2f(-0.6, -0.5);
    glVertex2f(-0.6, 0.15);
    glVertex2f(-0.8, 0.15);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.8, 0.15);
    glVertex2f(-0.7, 0.15);
    glVertex2f(-0.78, 0.28);
    glVertex2f(-0.7, 0.15);
    glVertex2f(-0.6, 0.15);
    glVertex2f(-0.64, 0.22);
    glEnd();

    //building 3
    glColor3ub(60, 92, 120);
    glBegin(GL_QUADS);
    glVertex2f(-0.6, -0.5);
    glVertex2f(-0.4, -0.5);
    glVertex2f(-0.4, 0.14);
    glVertex2f(-0.6, 0.14);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.6, 0.14);
    glVertex2f(-0.5, 0.14);
    glVertex2f(-0.57, 0.24);
    glVertex2f(-0.5, 0.14);
    glVertex2f(-0.4, 0.14);
    glVertex2f(-0.44, 0.19);
    glEnd();

    //building 5
    glColor3ub(36, 64, 82);
    glBegin(GL_QUADS);
    glVertex2f(-0.40, -0.5);
    glVertex2f(0.0, -0.5);
    glVertex2f(0.0, 0.10);
    glVertex2f(-0.40, 0.10);

    //building 5 part 2
    glVertex2f(-0.35, 0.10);
    glVertex2f(-0.10, 0.10);
    glVertex2f(-0.10, 0.22);
    glVertex2f(-0.35, 0.22);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.35, 0.22);
    glVertex2f(-0.22, 0.22);
    glVertex2f(-0.32, 0.33);
    glVertex2f(-0.22, 0.22);
    glVertex2f(-0.10, 0.22);
    glVertex2f(-0.16, 0.28);
    glEnd();

    //building 7
    glColor3ub(30, 78, 100);
    glBegin(GL_QUADS);
    glVertex2f(0.10, -0.5);
    glVertex2f(0.30, -0.5);
    glVertex2f(0.30, 0.22);
    glVertex2f(0.10, 0.22);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(0.10, 0.22);
    glVertex2f(0.20, 0.22);
    glVertex2f(0.13, 0.34);
    glVertex2f(0.20, 0.22);
    glVertex2f(0.30, 0.22);
    glVertex2f(0.27, 0.28);
    glEnd();

    //building 6
    glColor3ub(75, 72, 92);
    glBegin(GL_QUADS);
    glVertex2f(-0.05, -0.5);
    glVertex2f(0.15, -0.5);
    glVertex2f(0.15, 0.18);
    glVertex2f(-0.05, 0.18);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.05, 0.18);
    glVertex2f(0.05, 0.18);
    glVertex2f(0.0, 0.27);
    glVertex2f(0.05, 0.18);
    glVertex2f(0.15, 0.18);
    glVertex2f(0.12, 0.23);
    glEnd();

    //building 10
    glColor3ub(88, 125, 135);
    glBegin(GL_QUADS);
    glVertex2f(0.85, -0.5);
    glVertex2f(1.05, -0.5);
    glVertex2f(1.05, 0.24);
    glVertex2f(0.85, 0.24);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(0.85, 0.24);
    glVertex2f(0.95, 0.24);
    glVertex2f(0.89, 0.35);
    glVertex2f(0.95, 0.24);
    glVertex2f(1.05, 0.24);
    glVertex2f(1.0, 0.30);
    glEnd();

    //building 9 (dome destroyed)
    glColor3ub(72, 78, 100);
    glBegin(GL_QUADS);
    glVertex2f(0.49, -0.5);
    glVertex2f(0.88, -0.5);
    glVertex2f(0.88, 0.10);
    glVertex2f(0.49, 0.10);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(0.49, 0.10);
    glVertex2f(0.65, 0.10);
    glVertex2f(0.55, 0.20);
    glVertex2f(0.65, 0.10);
    glVertex2f(0.88, 0.10);
    glVertex2f(0.78, 0.17);
    glEnd();

    //building 8
    glColor3ub(80, 106, 116);
    glBegin(GL_QUADS);
    glVertex2f(0.30, -0.5);
    glVertex2f(0.49, -0.5);
    glVertex2f(0.49, 0.32);
    glVertex2f(0.30, 0.32);
    glEnd();

    //tower 2 (antenna tower)
    glColor3ub(50, 55, 75);
    glBegin(GL_QUADS);
    glVertex2f(0.34, 0.30);
    glVertex2f(0.42, 0.30);
    glVertex2f(0.40, 0.46);
    glVertex2f(0.36, 0.46);

    //tower 2 band
    glColor3ub(100, 105, 125);
    glVertex2f(0.355, 0.38);
    glVertex2f(0.405, 0.38);
    glVertex2f(0.402, 0.395);
    glVertex2f(0.358, 0.395);
    glEnd();

    //tower 2 broken top
    glColor3ub(50, 55, 75);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.36, 0.46);
    glVertex2f(0.38, 0.46);
    glVertex2f(0.365, 0.52);
    glVertex2f(0.38, 0.46);
    glVertex2f(0.40, 0.46);
    glVertex2f(0.395, 0.49);
    glEnd();

    // WINDOWS (mostly dark, a few lights left)

    glBegin(GL_QUADS);
    glColor3ub(25, 28, 30);

    //building 1 window
    glVertex2f(-0.97, -0.4);
    glVertex2f(-0.93, -0.4);
    glVertex2f(-0.93, 0.05);
    glVertex2f(-0.97, 0.05);

    //building 2 window
    glVertex2f(-0.77, -0.45);
    glVertex2f(-0.73, -0.45);
    glVertex2f(-0.73, 0.1);
    glVertex2f(-0.77, 0.1);

    //building 3 window
    glVertex2f(-0.57, -0.43);
    glVertex2f(-0.53, -0.43);
    glVertex2f(-0.53, 0.08);
    glVertex2f(-0.57, 0.08);

    //building 5 window 1
    glVertex2f(-0.37, -0.45);
    glVertex2f(-0.34, -0.45);
    glVertex2f(-0.34, 0.05);
    glVertex2f(-0.37, 0.05);

    //building 5 window 2
    glVertex2f(-0.17, -0.45);
    glVertex2f(-0.14, -0.45);
    glVertex2f(-0.14, 0.05);
    glVertex2f(-0.17, 0.05);

    //building 6 window
    glVertex2f(-0.02, -0.4);
    glVertex2f(0.02, -0.4);
    glVertex2f(0.02, 0.1);
    glVertex2f(-0.02, 0.1);

    //building 7 window
    glVertex2f(0.20, -0.4);
    glVertex2f(0.25, -0.4);
    glVertex2f(0.25, 0.15);
    glVertex2f(0.20, 0.15);

    //building 8 window
    glVertex2f(0.33, -0.45);
    glVertex2f(0.37, -0.45);
    glVertex2f(0.37, 0.12);
    glVertex2f(0.33, 0.12);

    //building 9 window 1
    glVertex2f(0.52, -0.45);
    glVertex2f(0.56, -0.45);
    glVertex2f(0.56, 0.02);
    glVertex2f(0.52, 0.02);

    //building 9 window 2
    glVertex2f(0.73, -0.45);
    glVertex2f(0.77, -0.45);
    glVertex2f(0.77, 0.02);
    glVertex2f(0.73, 0.02);

    //building 10 window
    glVertex2f(0.91, -0.45);
    glVertex2f(0.95, -0.45);
    glVertex2f(0.95, 0.15);
    glVertex2f(0.91, 0.15);

    // lights still on
    glColor3ub(200, 190, 60);

    //building 2 light
    glVertex2f(-0.67, -0.45);
    glVertex2f(-0.63, -0.45);
    glVertex2f(-0.63, -0.30);
    glVertex2f(-0.67, -0.30);

    //building 5 light
    glVertex2f(-0.24, -0.45);
    glVertex2f(-0.21, -0.45);
    glVertex2f(-0.21, -0.25);
    glVertex2f(-0.24, -0.25);

    //building 9 light
    glVertex2f(0.66, -0.45);
    glVertex2f(0.70, -0.45);
    glVertex2f(0.70, -0.30);
    glVertex2f(0.66, -0.30);

    // METRO BRIDGE (not broken)

    //metro bridge 1
    glColor3ub(90, 105, 120);
    glVertex2f(-0.95, -0.50);
    glVertex2f(-0.85, -0.50);
    glVertex2f(-0.85, -0.20);
    glVertex2f(-0.95, -0.20);

    //metro bridge 2
    glVertex2f(-0.55, -0.50);
    glVertex2f(-0.45, -0.50);
    glVertex2f(-0.45, -0.20);
    glVertex2f(-0.55, -0.20);

    //metro bridge 3
    glVertex2f(-0.15, -0.50);
    glVertex2f(-0.05, -0.50);
    glVertex2f(-0.05, -0.20);
    glVertex2f(-0.15, -0.20);

    //metro bridge 4
    glVertex2f(0.25, -0.50);
    glVertex2f(0.35, -0.50);
    glVertex2f(0.35, -0.20);
    glVertex2f(0.25, -0.20);

    //metro bridge 5
    glVertex2f(0.65, -0.50);
    glVertex2f(0.75, -0.50);
    glVertex2f(0.75, -0.20);
    glVertex2f(0.65, -0.20);

    //metro section 1
    glVertex2f(0.65, -0.20);
    glVertex2f(0.75, -0.20);
    glVertex2f(0.80, -0.10);
    glVertex2f(0.60, -0.10);

    //metro section 2
    glVertex2f(0.25, -0.20);
    glVertex2f(0.35, -0.20);
    glVertex2f(0.40, -0.10);
    glVertex2f(0.20, -0.10);

    //metro section 3
    glVertex2f(-0.15, -0.20);
    glVertex2f(-0.05, -0.20);
    glVertex2f(0.0, -0.10);
    glVertex2f(-0.20, -0.10);

    //metro section 4
    glVertex2f(-0.55, -0.20);
    glVertex2f(-0.45, -0.20);
    glVertex2f(-0.40, -0.10);
    glVertex2f(-0.60, -0.10);

    //metro section 5
    glVertex2f(-0.95, -0.20);
    glVertex2f(-0.85, -0.20);
    glVertex2f(-0.80, -0.10);
    glVertex2f(-1, -0.10);

    //metro track 1
    glColor3ub(110, 110, 110);
    glVertex2f(-1, -0.10);
    glVertex2f(1, -0.10);
    glVertex2f(1, -0.05);
    glVertex2f(-1, -0.05);

    //metro track 2
    glColor3ub(90, 105, 120);
    glVertex2f(-1, -0.05);
    glVertex2f(1, -0.05);
    glVertex2f(1, 0);
    glVertex2f(-1, 0);

    glEnd();

    // METRO TRAIN (stopped, middle one slightly broken on top)

    glBegin(GL_QUADS);
    //train segment 1
    glColor3ub(62, 29, 128);
    glVertex2f(0.35,0);
    glVertex2f(0.55,0);
    glVertex2f(0.55,0.1);
    glVertex2f(0.45,0.1);

    //train segment 2 (top is broken)
    glColor3ub(62, 29, 128);
    glVertex2f(0.60,0);
    glVertex2f(0.80,0);
    glVertex2f(0.80,0.07);
    glVertex2f(0.60,0.07);

    //train segment 3
    glColor3ub(62, 29, 128);
    glVertex2f(0.85,0);
    glVertex2f(1.05,0);
    glVertex2f(1.05,0.1);
    glVertex2f(0.85,0.1);

    //train door 1
    glColor3ub(200, 200, 150);
    glVertex2f(0.45,0);
    glVertex2f(0.48,0);
    glVertex2f(0.48,0.06);
    glVertex2f(0.45,0.06);

    //train door 2
    glColor3ub(200, 200, 150);
    glVertex2f(0.65,0);
    glVertex2f(0.68,0);
    glVertex2f(0.68,0.06);
    glVertex2f(0.65,0.06);

    //train door 3
    glColor3ub(200, 200, 150);
    glVertex2f(0.73,0);
    glVertex2f(0.76,0);
    glVertex2f(0.76,0.06);
    glVertex2f(0.73,0.06);

    //train door 4
    glColor3ub(200, 200, 150);
    glVertex2f(0.90,0);
    glVertex2f(0.93,0);
    glVertex2f(0.93,0.06);
    glVertex2f(0.90,0.06);

    //train door 5
    glColor3ub(200, 200, 150);
    glVertex2f(0.98,0);
    glVertex2f(1.01,0);
    glVertex2f(1.01,0.06);
    glVertex2f(0.98,0.06);

    //train windows 1
    glColor3ub(200, 200, 150);
    glVertex2f(0.50,0.03);
    glVertex2f(0.52,0.03);
    glVertex2f(0.52,0.06);
    glVertex2f(0.50,0.06);

    //train windows 2
    glColor3ub(200, 200, 150);
    glVertex2f(0.70,0.03);
    glVertex2f(0.72,0.03);
    glVertex2f(0.72,0.06);
    glVertex2f(0.70,0.06);

    //train windows 3
    glColor3ub(200, 200, 150);
    glVertex2f(0.94,0.03);
    glVertex2f(0.96,0.03);
    glVertex2f(0.96,0.06);
    glVertex2f(0.94,0.06);
    glEnd();

    //train segment 2 broken top
    glColor3ub(62, 29, 128);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.60,0.07);
    glVertex2f(0.68,0.07);
    glVertex2f(0.62,0.10);
    glVertex2f(0.68,0.07);
    glVertex2f(0.74,0.07);
    glVertex2f(0.71,0.09);
    glVertex2f(0.74,0.07);
    glVertex2f(0.80,0.07);
    glVertex2f(0.80,0.10);
    glEnd();

    // TURNED OVER CARS (no animation)

    //car 1 (upside down)
    glPushMatrix();
    glTranslatef(-0.85, -0.64, 0);
    glRotatef(180, 0, 0, 1);
    glTranslatef(0.85, 0.64, 0);
    drawCar8(-0.85, -0.68);
    glPopMatrix();

    //car 2 (on its side)
    glPushMatrix();
    glTranslatef(0.875, -0.86, 0);
    glRotatef(90, 0, 0, 1);
    glTranslatef(-0.875, 0.86, 0);
    drawCar8(0.875, -0.90);
    glPopMatrix();

    // STONE HILLS
    drawStoneHill(-0.12, -0.93, 0.9);

    drawStoneHill(0.70, -0.92, 0.8);

    drawStoneHill(-0.45, -0.68, 0.9);

    drawStoneHill(0.30, -0.64, 1.0);

    // SMALL FIRE AT THE BOTTOM OF THE TWO NEW HILLS (flicker)
    glPushMatrix();
    glTranslatef(-0.45, -0.68, 0);
    glScalef(0.4, 0.4, 1);
    drawFire(0, 0, s8FireTimer);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.30, -0.64, 0);
    glScalef(0.4, 0.4, 1);
    drawFire(0, 0, s8FireTimer + 20);
    glPopMatrix();

    // TWO SMOKE LINES
    drawSmokeLine(-0.70, 0.28, 0.0);

    drawSmokeLine(0.20, 0.30, 0.5);

    glFlush();
}


// ==========================================
// MASTER DISPLAY FUNCTION AND TITLE CARDS
// ==========================================
// ==========================================
// MASTER DISPLAY FUNCTION
// Shows a title card before every scene.
// Each title card lasts 2 seconds; each animated scene lasts 11 seconds.
// ==========================================
void display() {


    if(filmStarted == 0 || showTitleCard == 1 || showEnding == 1) {
        glClearColor(0.0, 0.0, 0.0, 1.0);
    }
    else {
        glClearColor(1.0, 1.0, 1.0, 1.0);
    }

    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    if(filmStarted == 0) {
        glColor3f(1.0, 1.0, 1.0);
        drawText(-0.25, 0.0, "Press M to begin");
    }
    else if(showTitleCard == 1) {
        glColor3f(1.0, 1.0, 1.0);

        switch(titleScene) {
            case 1: drawText(-0.40, 0.0, "A World Untouched"); break;
            case 2: drawText(-0.42, 0.0, "The First Footprints"); break;
            case 3: drawText(-0.43, 0.0, "The Cost of Progress"); break;
            case 4: drawText(-0.30, 0.0, "The Expansion"); break;
            case 5: drawText(-0.40, 0.0, "The Age of Giants"); break;
            case 6: drawText(-0.45, 0.0, "The Price of Ambition"); break;
            case 7: drawText(-0.40, 0.0, "The End of an Era"); break;
            case 8: drawText(-0.30, 0.0, "The Silence"); break;
            case 9: drawText(-0.38, 0.0, "A New Beginning"); break;
        }
    }
    else if(showEnding == 1) {
        glColor3f(1.0, 1.0, 1.0);

        if(endingStage == 1) {
            drawText(-0.43, 0.08, "Humanity became its own worst enemy.");
            drawText(-0.43, -0.04, "And this is what remains After Us.");
        }
        else if(endingStage == 2) {
            drawEndingTitle(-0.05, -0.04, "After Us");
        }
        else {
            drawEndingTitle(-0.05, -0.04, "After Us");
            drawText(-0.05, -0.20, "Thank you");
        }
    }
    else {
        switch(currentScene) {
            // SCENE 1 - Add display1() when it is ready
            case 1: display1();
                //glColor3f(0.0, 0.0, 0.0);
                //drawText(-0.42, 0.0, "Scene 1 content pending");
                break;

            // SCENE 2 - Add display2() when it is ready
            case 2: display2();
                //glColor3f(0.0, 0.0, 0.0);
                //drawText(-0.42, 0.0, "Scene 2 content pending");
                break;

            // SCENE 3
            case 3: display3(); break;

            // SCENE 4
            case 4: display4(); break;

            // SCENE 5
            case 5: display5(); break;

            // SCENE 6
            case 6: display6(); break;

            // SCENE 7
            case 7: display7(); break;

            // SCENE 8
            case 8: display8(); break;

            // SCENE 9
            case 9: display9(); break;


        }
    }
    glutSwapBuffers();
}

// Put all bombs in the sky
void resetBombs()
{
    for(int i = 0; i < 3; i++)
    {
        s78BombY[i] = 0.78f;
        s78BombState[i] = 0;
        s78BombTimer[i] = 0;
    }
}

// Start one bomb falling
void dropBomb(int i)
{
    if(s78BombState[i] == 0)
        s78BombState[i] = 1;
}

// Returns 1 once any bomb has started falling (used to pause metro and cars)
int bombDropped()
{
    return (s78BombState[0] != 0 || s78BombState[1] != 0 || s78BombState[2] != 0);
}

// Bomb fall and fire flicker timer
void updateBombs()
{
    for(int bi = 0; bi < 3; bi++)
    {
        if(s78BombState[bi] == 1) // falling
        {
            s78BombY[bi] -= 0.006f;

            if(s78BombY[bi] <= s78BombTargetY[bi])
            {
                s78BombY[bi] = s78BombTargetY[bi];
                s78BombState[bi] = 2; // hit the building -> fire
                s78BombTimer[bi] = 0;
            }
        }
        else if(s78BombState[bi] == 2) // fire flickering
        {
            s78BombTimer[bi]++;
        }
    }
}

// Scene 8 smoke movement
void updateSmoke8()
{
    s8Smoke += 0.004;
    if(s8Smoke >= 1)
        s8Smoke = 0;

    s8FireTimer++;   // drives the small fire flicker
}

// Metro, road cars and tower signal movement
void updateTraffic()
{
    if(!bombDropped()) // metro and cars pause when the bombs fall
    {
        tx  = tx  - 0.01;  // metro
        tx1 = tx1 - 0.01;  // car 1
        tx2 = tx2 + 0.01;  // car 2 and car 3
    }

    if(tx  <= -2)   tx  = 1.7;
    if(tx1 <= -1.5) tx1 = 2;
    if(tx2 >= 1.5)  tx2 = -2;

    // red signal pulse on the tower
    if(zoom == 1){
        signalSize = signalSize + 0.05;
        if(signalSize >= 1.7) zoom = 0;
    }
    else{
        signalSize = signalSize - 0.05;
        if(signalSize <= 0.3) zoom = 1;
    }
}


// ==========================================
// KEYBOARD FUNCTION
// ==========================================
void keyboard(unsigned char key, int x, int y) {

    // ======================================
    // SCENE SELECTION: 1 TO 9
    // ======================================
    if(key >= '1' && key <= '9')
    {
        int selectedScene = key - '0';

        tstart = 1;
        sstart = 1;
        rstart = 1;
        cloudStart = 1;

        filmStarted = 1;
        filmPaused = 0;
        manualSceneJump = 1;
        showEnding = 0;

        // Start from the selected scene's title card
        startTime = glutGet(GLUT_ELAPSED_TIME)
                    - ((selectedScene - 1) * 13 * 1000);

        currentScene = 0;
        showTitleCard = 1;

        glutPostRedisplay();
        return;
    }

    switch(key) {

        case 'm':
            tstart = 1;
            sstart = 1;
            rstart = 1;
            cloudStart = 1;
            filmStarted = 1;
            filmPaused = 0;
            manualSceneJump = 0;
            showEnding = 0;
            endingStage = 0;
            startTime = glutGet(GLUT_ELAPSED_TIME);

            // Reset the sun journey for a fresh film playback.
            sun = -0.3;
            sun3 = 0;
            scene = 1;
            laterSunX = -0.41;
            laterSunY = 0.77;
            laterSunInitialized = 0;
            dayNight = 0;
            moonX = -1.1;

            treeSize = 0.05;
            moss = 0.0;
            start = 0;
            resetBombs();
            s78Frame = 0;
            break;

        // PAUSE / RESUME
        case 'p':
        case 'P':

            if(filmStarted == 1)
            {
                if(filmPaused == 0)
                {
                    filmPaused = 1;
                    pauseStartTime = glutGet(GLUT_ELAPSED_TIME);
                }
                else
                {
                    filmPaused = 0;

                    startTime += glutGet(GLUT_ELAPSED_TIME)
                                 - pauseStartTime;
                }
            }

            break;

        case 'a':
            tx = tx - 0.5;
            break;

        case 'g':
            start = 1;
            break;

        case 's':
            start = 0;
            break;

        case 'r':
            treeSize = 0.05;
            moss = 0.0;
            start = 0;
            break;

        case 'q':

            if(currentDisplay == 1)
            {
                handAngle = handAngle + 5;
            }
            else
            {
                rstart = 1;
            }

            break;

        case 'e':
            handAngle = handAngle - 5;
            break;

        case '=':
        case '+':
            if(currentScene == 7 && s78CarSpeed < 0.04f)
                s78CarSpeed += 0.002f;
            else if(sunScale < 1.8)
                sunScale += 0.1f;
            break;

        case '-':
            if(currentScene == 7 && s78CarSpeed > 0.002f)
                s78CarSpeed -= 0.002f;
            else if(sunScale > 0.5)
                sunScale -= 0.1f;
            break;

        case '0':
            s78CarSpeed = 0.01f;
            break;

        // BOMB CONTROLS
        case ' ':
        case 'b':
            if(bombsVisible())
            {
                dropBomb(0);
                dropBomb(1);
                dropBomb(2);
            }
            break;

        case 'x':
            resetBombs();
            break;

        // Old Scene 8 preview shortcut disabled.
        // previewScene8 = 1 - previewScene8;
        // case '8':

    }

    glutPostRedisplay();
}


// ==========================================
// MASTER UPDATE FUNCTION
// ==========================================
void update(int value) {


    // Wait until the user starts the film with M
    if(filmStarted == 0) {
        currentScene = 0;
        showTitleCard = 0;
        glutPostRedisplay();
        glutTimerFunc(16, update, 0);
        return;
    }

    // Pause the film
    if(filmPaused == 1)
    {
        glutPostRedisplay();
        glutTimerFunc(16, update, 0);
        return;
    }

    // Calculate elapsed time
    elapsedTime = (glutGet(GLUT_ELAPSED_TIME) - startTime) / 1000;
    showEnding = 0;
    endingStage = 0;

    // Each scene has a 2-second title card followed by 11 seconds of scene time
    int sceneSlot = elapsedTime / 13;
    int sceneTime = elapsedTime % 13;

    if(sceneSlot < 9)  {
        titleScene = sceneSlot + 1;

        if(sceneTime < 2) {
            currentScene = 0;
            showTitleCard = 1;
        }
        else {
            currentScene = titleScene;
            showTitleCard = 0;
        }
    }
    else {
        currentScene = 0;
        showTitleCard = 0;
        showEnding = 1;

        // Three seconds for the final statement, three for the title,
        // then hold the final Thank you card until the program is closed.
        if(elapsedTime < 120)
            endingStage = 1;
        else if(elapsedTime < 123)
            endingStage = 2;
        else
            endingStage = 3;
    }


    // Detect when we enter a new scene
    // Detect when we enter a new scene
    if(currentScene != previousScene) {

        // Stop previous scene audio
        if(scene1SoundOpened == 1)
        {
            mciSendStringA("stop scene1", NULL, 0, NULL);
        }
/*
        // Start Scene 1 audio
        if(currentScene == 1)
        {
            if(scene1SoundOpened == 0)
            {
                startScene1Sound();
            }
            else
            {
                mciSendStringA("play scene1", NULL, 0, NULL);
            }

            scene1SoundTime = glutGet(GLUT_ELAPSED_TIME);
        }
*/
        // Start the moon's journey when Scene 6 begins
        if(currentScene == 6)
        {
            moonX = -1.1;
        }

        if(currentScene == 7) {
            resetBombs();
            s78Frame = 0;
        }

        if(currentScene == 9) {
            start = 1;

            // Start the sun behind the left ruined building
            laterSunX = -0.78;
            laterSunY = 0.38;

            // Reset tree growth
            treeSize = 0.05;
            moss = 0.0;
        }

        // A number-key scene jump needs its own starting animation state.
        // Normal film playback does not enter this block.
        if(manualSceneJump == 1 && currentScene >= 1 && currentScene <= 9)
        {
            switch(currentScene)
            {
                case 1:
                    sun = -0.3;
                    sun3 = 0;
                    scene = 1;
                    laterSunInitialized = 0;
                    dayNight = 0;
                    break;

                case 2:
                    sun = 0;
                    sun3 = 0.524f;
                    scene = 2;
                    laterSunInitialized = 0;
                    dayNight = 0;
                    break;

                case 3:
                    // Scene 2 normally finishes with sun3 at its maximum.
                    sun3 = 1.0f;
                    scene = 2;
                    laterSunX = -0.41f;
                    laterSunY = 0.77f;
                    laterSunInitialized = 1;
                    dayNight = 0;
                    break;

                case 4:
                    // Approximate position after the normal 11-second Scene 3.
                    laterSunX = 0.174f;
                    laterSunY = 0.942f;
                    laterSunInitialized = 1;
                    dayNight = 0;
                    break;

                case 5:
                    // Approximate position after the normal 11-second Scene 4.
                    laterSunX = 0.624f;
                    laterSunY = 0.601f;
                    laterSunInitialized = 1;
                    dayNight = 1;
                    break;

                case 6:
                    moonX = -1.1f;
                    dayNight = 1;
                    break;

                case 7:
                    // Moon position after one normal scene of travel.
                    moonX = -0.276f;
                    resetBombs();
                    s78Frame = 0;
                    dayNight = 1;
                    break;

                case 8:
                    // Moon position after two normal scenes of travel.
                    moonX = 0.55f;
                    dayNight = 1;
                    break;

                case 9:
                    laterSunX = -0.78f;
                    laterSunY = 0.38f;
                    laterSunInitialized = 1;
                    treeSize = 0.05f;
                    moss = 0.0f;
                    start = 1;
                    dayNight = 0;
                    break;
            }

            manualSceneJump = 0;
        }

        previousScene = currentScene;
    }

    // Shared sun movement for scenes 3, 4, 5, 6 and 9.
    // It starts where Scene 2's diagonal movement ends.

    // Initialize the later sun from the actual ending position of Scene 2.
    if(!showTitleCard && currentScene == 3 && laterSunInitialized == 0)
    {
        laterSunX = -0.82 + sun3 * 0.41;
        laterSunY = 0.50 + sun3 * 0.27;

        laterSunInitialized = 1;
    }

    // Scene 3: Sun rises towards midday.
    if(!showTitleCard && currentScene == 3)
    {
        laterSunX += 0.00085;
        laterSunY += 0.00025;
    }

    // Scene 4: Sun starts descending.
    if(!showTitleCard && currentScene == 4)
    {
        laterSunX += 0.00080;
        laterSunY -= 0.00035;
    }

    // Scene 5: Sun approaches the horizon.
    if(!showTitleCard && currentScene == 5)
    {
        laterSunX += 0.00055;
        laterSunY -= 0.00085;
    }

    // Activate nighttime lighting as the sun gets lower.
    if(currentScene == 3)
        dayNight = 0;

    if(currentScene == 4)
    {
        if(laterSunX >= 0.05)
            dayNight = 1;
        else
            dayNight = 0;
    }

    if(currentScene >= 5 && currentScene <= 8)
        dayNight = 1;

    // Moon movement through Scenes 6, 7 and 8
    if(!showTitleCard && currentScene >= 6 && currentScene <= 8)
    {
        moonX += 0.0012;
    }

    // Scene 9: A faster sunrise
    // Scene 9: Faster sunrise
    if(!showTitleCard && currentScene == 9)
    {
        laterSunX += 0.0007;
        laterSunY += 0.0008;
    }

    if(currentScene == 9)
        dayNight = 0;


    //SCENE 1 and 2 Animations
    if (rstart==1 && (currentScene == 1 || currentScene == 2))
    {
    c1x += 0.0014;
    if (c1x >= 1.3) c1x = -1.3;

    c2x += 0.0014;
    if (c2x >= 1.4) c2x = -1.4;

       if (scene==1)
    {
        if (sun<0)
        {
            sun+=0.0012;
        }
        else
        {
            sun=0;
            scene=2;
            sun3=0;
        }
    }
    else
    {
        if (sun3<1)
        {
            sun3+=0.0012;
        }
    }
    if (wingUp==1)
    {
        wing+=0.002;
    }
    else
    {
        wing-=0.002;
    }
    if (wing >= 0.0035)
    {
        wingUp=0;
    }
    if (wing <= -0.015)
    {
        wingUp=1;
    }
    birdx += 0.004;
    if (birdx>=1.8)
    {
        birdx=-1.8;
    }
    if (birdx<=-1.8)
    {
        birdx=1.8;
    }
    if (birdy>=1.8)
    {
        birdy=-0.5;
    }

    smoke += 0.004;
    if (smoke >= 1)
    {
        smoke=0;
    }
    p1 = smoke;
    p2 = smoke + 0.33;
    if (p2 >= 1) p2 -= 1;
    p3 = smoke + 0.66;
    if (p3 >= 1) p3 -= 1;

    sr1 = 1 - p1*0.6;
    sr2 = 1 - p2*0.6;
    sr3 = 1 - p3*0.6;

    sc1 = 150 + p1*80;
    sc2 = 150 + p2*80;
    sc3 = 150 + p3*80;

    }

    // SCENE 3 - Crane animation

    // DISPLAY 1: LOAD MOVEMENT

    if(tstart == 1 && currentDisplay == 1)
    {
        loadY = loadY + (0.002 * loadDirection);

        if(loadY >= 0.12)
        {
            loadDirection = -1;
        }

        if(loadY <= 0)
        {
            loadY = 0;

            loadDirection = 1;
        }
    }

    if(cloudStart == 1)
    {
        cloudx = cloudx + 0.002;

        if(cloudx >= 1.5)
        {
            cloudx = -1.5;
        }
    }

    // SCENE 4 - Road car animation
    // DISPLAY 2: CAR MOVEMENT

    if(tstart == 1 && currentDisplay == 2)
    {
        tx1 = tx1 - 0.01;

        tx2 = tx2 + 0.01;
    }


    if(tx1 <= -1.5)
    {
        tx1 = 2;
    }

    if(tx2 >= 1.5)
    {
        tx2 = -2;
    }

    if(rstart == 1)
    {
        angle = angle + 1;

        if(angle >= 360)
        {
            angle = 0;
        }
    }
 /*   if(tstart == 1 && currentScene == 4) {

        s4_car1_x = s4_car1_x - 0.01;

        s4_car2_x = s4_car2_x + 0.01;

        if(s4_car1_x <= -1.5) {
            s4_car1_x = 2;
        }

        if(s4_car2_x >= 1.5) {
            s4_car2_x = -2;
        }
    }
*/

    // SCENE 5 AND 6 - Metro and road car animation
    if(tstart == 1 && sstart == 1 && !showTitleCard) {

        tx = tx - 0.01;

        tx1 = tx1 - 0.01;

        tx2 = tx2 + 0.01;

        cx = cx + 0.001;

        cy = cy + 0.001;

        if(tx <= -2) {
            tx = 1.7;
        }

        if(tx1 <= -1.5) {
            tx1 = 2;
        }

        if(tx2 >= 1.5) {
            tx2 = -2;
        }

        if(sstart == 1) {

            // Move smoke upwards and right
            cx += 0.005;
            cy += 0.005;

            cx1 += 0.005;
            cy1 += 0.005;

            // Shrink smoke as it moves
            sx -= 0.005;
            sy -= 0.005;

            // Reset when smoke reaches destination
            if(cx >= 1.0 && cy >= 1.0) {

                cx = 0;
                cy = 0;

                sx = 1.0;
                sy = 1.0;
                }

            if(cx1 >= 0.5 && cy1 >= 0.5) {

                cx1 = 0;
                cy1 = 0;

                sx = 1.0;
                sy = 1.0;
                }
        }

        if(sstart == 1){
        if(zoom == 1){
            signalSize = signalSize + 0.05;
            if(signalSize >=1.7){
                zoom = 0;
            }
        }
        else{
            signalSize = signalSize - 0.05;
            if(signalSize <=0.3){
                zoom = 1;
            }
        }
    }



        angle1 = angle1 + 2.0;

        if(angle1 >= 360) {
            angle1 = 0;
        }

}
// SCENE 7 - Three bombs and fire animation
    if(currentScene == 7 && !showTitleCard)
    {
        s78Frame++;

        // Automatically drop the bombs one after another
        if(s78Frame == 1)
            dropBomb(0);

        if(s78Frame == 45)
            dropBomb(1);

        if(s78Frame == 90)
            dropBomb(2);

        // Car movement
        s78CarX += s78CarSpeed;
        if(s78CarX > 1.2f)
            s78CarX = -1.2f;

        s78Car2X -= 0.008f;
        if(s78Car2X < -1.2f)
            s78Car2X = 1.2f;

        // Metro movement
        s78MetroX += 0.008f;
        if(s78MetroX > 1.2f)
            s78MetroX = -1.2f;


        // Update bomb positions after their automatic drop triggers.
        updateBombs();
    }   // Scene 7 block closes here

    // SCENE 8 - only the smoke moves (metro and cars are stopped)
    if(currentScene == 8 && !showTitleCard)
    {
        updateSmoke8();
    }
    // SCENE 9 - Tree growth animation
    if(start == 1 && currentScene == 9) {

        if(start == 1)
    {
        if(treeSize < 0.75)
        {
            treeSize += 0.003;

            moss = (treeSize - 0.05) / 0.70;

            if(moss > 1.0)
            {
                moss = 1.0;
            }
        }
        else
        {
            treeSize = 0.75;
            moss = 1.0;
            start = 0;
        }
    }
    }

    // Scene 1 audio looping
    if(currentScene == 1 && !showTitleCard)
    {
        updateScene1Sound();
    }


    glutPostRedisplay();

    glutTimerFunc(16, update, 0);


}

// ==========================================
// MAIN FUNCTION
// ==========================================
int main(int argc, char** argv) {

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(1000, 700);

    glutCreateWindow("After Us");

    glEnable(GL_BLEND);

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glClearColor(1.0, 1.0, 1.0, 1.0);

    glutDisplayFunc(display);

    glutKeyboardFunc(keyboard);

    //glutIdleFunc(update); //Ideal, so fast, as much fast the CPU can do.

    glutTimerFunc(16, update, 0); //We can customize it.

    glutMainLoop();

    return 0;

}
