#include <GL/freeglut.h>
#include <cmath>
#include <iostream>
// --------------------------- VARIABEL GLOBAL...................................
const float PI = 3.14159265f;
const float MOVE_SPEED = 0.02f;            // kecepatan bergerak kamera
const float MOUSE_SENSITIVITY = 0.002f;    // sensitivitas mouse
// Posisi kamera
float cameraPosX = 0.0f, cameraPosY = 1.8f, cameraPosZ = 6.0f;
float cameraYaw = 0.0f, cameraPitch = -10.0f;
// Status mouse
int lastMouseX = 0, lastMouseY = 0;
bool mouseActive = false;
// Tombol keyboard
bool keys[512] = {false};
// Ukuran window
int windowWidth = 1200, windowHeight = 800;
// Status cahaya
bool lightingEnabled = true;
int lightMode = 1;

bool isDirectional = false;   //  cahaya directional
bool isSpotlight = false;     // cahaya spotlight

float spotCutoff = 45.0f;     // bukaan spotlight
float spotExponent = 2.0f;    // konsentrasi cahaya spotlight

float linearAttenuation = 0.05f; // atenuasi linear

bool isShiny = true;          // material mengkilap
//scale pohon
float treeScale = 2.0f;   // skala awal pohon
//translate
float snowmanX = 2.0f;
float snowmanZ = -2.0f;
float snowmanSpeed = 0.1f;
//rotate
float tableRotation = 0.0f;

//  HUJAN SALJU
const int MAX_SNOW = 400;
bool snowEnabled = false;

float snowX[MAX_SNOW];
float snowY[MAX_SNOW];
float snowZ[MAX_SNOW];
float snowSpeed[MAX_SNOW];

//api
float fireTime = 0.0f;   // waktu animasi api

float flagWave = 0.0f;//bendera



//====================================================================================================julfa========================================================================================================================================
// --------------------------- INISIALISASI CAHAYA...............................
void initLighting() {
    glEnable(GL_DEPTH_TEST); 
    glEnable(GL_LIGHTING); 
    glEnable(GL_LIGHT0); 
    glEnable(GL_LIGHT1);

    glEnable(GL_COLOR_MATERIAL); 
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE); 
    glShadeModel(GL_SMOOTH); 

    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    glShadeModel(GL_SMOOTH);

    // Material permukaan (mengkilap)
    GLfloat mat_specular[] = {0.6f, 0.6f, 0.6f, 1.0f};
    GLfloat mat_shininess[] = {30.0f};
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);

    // Cahaya awal
    GLfloat ambient[]  = {0.35f, 0.35f, 0.35f, 1.0f};
    GLfloat diffuse[]  = {0.6f, 0.6f, 0.6f, 1.0f};
    GLfloat specular[] = {0.15f, 0.15f, 0.15f, 1.0f};
    GLfloat pos[]      = {0.0f, 4.5f, 2.0f, 1.0f};

    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
    glLightfv(GL_LIGHT0, GL_POSITION, pos);

    glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 0.9f);
    glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 0.05f);
    glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.01f);
}

void initSnow() {
    for (int i = 0; i < MAX_SNOW; i++) {
        snowX[i] = ((rand() % 200) - 100) / 10.0f; // -10 s/d 10
        snowZ[i] = ((rand() % 200) - 100) / 10.0f;
        snowY[i] = (rand() % 100) / 5.0f + 5.0f;   // tinggi awal
        snowSpeed[i] = 0.01f + (rand() % 100) / 10000.0f;
    }
}
//===============================================================================================julfa=============================================================================================================================================
// --------------------------- PERCAHYAAN CAHAYA.........................................
void updateLightingLogic() {
    if (!lightingEnabled) {
        glDisable(GL_LIGHTING);
        return;
    }
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    // Warna cahaya dasar
    GLfloat val_ambient[]  = {0.35f, 0.35f, 0.35f, 1.0f};
    GLfloat val_diffuse[]  = {0.65f, 0.65f, 0.65f, 1.0f};
    GLfloat val_specular[] = {0.2f, 0.2f, 0.2f, 1.0f};
    GLfloat val_black[]    = {0.0f, 0.0f, 0.0f, 1.0f};

    // Mode cahaya
    if (lightMode == 1) {
        glLightfv(GL_LIGHT0, GL_AMBIENT, val_ambient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, val_diffuse);
        glLightfv(GL_LIGHT0, GL_SPECULAR, val_specular);
    } else if (lightMode == 2) {
        glLightfv(GL_LIGHT0, GL_AMBIENT, val_ambient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, val_black);
        glLightfv(GL_LIGHT0, GL_SPECULAR, val_black);
    } else if (lightMode == 3) {
        glLightfv(GL_LIGHT0, GL_AMBIENT, val_black);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, val_diffuse);
        glLightfv(GL_LIGHT0, GL_SPECULAR, val_black);
    } else if (lightMode == 4) {
        glLightfv(GL_LIGHT0, GL_AMBIENT, val_black);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, val_black);
        glLightfv(GL_LIGHT0, GL_SPECULAR, val_specular);
    }

    // Posisi cahaya (directional atau point light)
    GLfloat w_component = isDirectional ? 0.0f : 1.0f;
    GLfloat light_pos[] = {0.0f, 4.5f, 2.0f, w_component};
    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);

    // Spotlight
    if (isSpotlight) {
        GLfloat spotDir[] = {0.0f, -1.0f, 0.0f};
        glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, spotDir);
        glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, spotCutoff);
        glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, spotExponent);
    } else {
        glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, 180.0f);
    }
    // Atenuasi cahaya
    glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 0.9f);
    glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, linearAttenuation);
    glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.01f);
    // Material mengkilap / tidak
    if (isShiny) {
        GLfloat mat_spec[] = {0.6f, 0.6f, 0.6f, 1.0f};
        glMaterialfv(GL_FRONT, GL_SPECULAR, mat_spec);
    } else {
        GLfloat mat_spec[] = {0.0f, 0.0f, 0.0f, 1.0f};
        glMaterialfv(GL_FRONT, GL_SPECULAR, mat_spec);
    }
}
/////////////////////////////////////////////OBJECK//////////////////////////////////////// 

//....................................... boneka santa..............................................................
void drawSnowmanSanta() {
    glPushMatrix();
    glTranslatef(snowmanX, 0, snowmanZ);
    // BADAN SALJU 
    glColor3f(1, 1, 1);
    // Bola bawah
    glPushMatrix();
    glTranslatef(0, 0.6f, 0);
    glutSolidSphere(0.6, 25, 25);
    glPopMatrix();
    // Bola tengah
    glPushMatrix();
    glTranslatef(0, 1.4f, 0);
    glutSolidSphere(0.45, 25, 25);
    glPopMatrix();
    // Kepala
    glPushMatrix();
    glTranslatef(0, 2.0f, 0);
    glutSolidSphere(0.35, 25, 25);
    glPopMatrix();
    // JAKET SANTA 
    glColor3f(0.8f, 0.0f, 0.0f); // merah santa
    glPushMatrix();
    glTranslatef(0, 1.4f, 0);
    glutSolidSphere(0.46, 25, 25);
    glPopMatrix();
    // bulu putih jaket (depan)
    glColor3f(1.0f, 1.0f, 1.0f);
    glPushMatrix();
    glTranslatef(0, 1.35f, 0.46f);
    glScalef(0.25f, 0.6f, 0.05f);
    glutSolidCube(1);
    glPopMatrix();
    //  SABUK
    glColor3f(0, 0, 0);
    glPushMatrix();
    glTranslatef(0, 1.25f, 0);
    glScalef(0.9f, 0.15f, 0.9f);
    glutSolidCube(1);
    glPopMatrix();
    // gesper
    glColor3f(1.0f, 0.9f, 0.2f);
    glPushMatrix();
    glTranslatef(0, 1.25f, 0.46f);
    glScalef(0.2f, 0.2f, 0.05f);
    glutSolidCube(1);
    glPopMatrix();
    // WAJAH 
    // mata
   // mata
    glColor3f(0, 0, 0);
    glPushMatrix();
    glTranslatef(0.1f, 2.1f, 0.30f);
    glutSolidSphere(0.05, 15, 15);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.1f, 2.1f, 0.30f);
    glutSolidSphere(0.05, 15, 15);
    glPopMatrix();
    // hidung wortel
    glColor3f(1.0f, 0.5f, 0.1f);
    glPushMatrix();
    glTranslatef(0, 2.0f, 0.35f);
    glRotatef(-15, 1, 0, 0);
    glutSolidCone(0.07, 0.4, 12, 12);
    glPopMatrix();
    
    // MULUT SENYUM (8 BOLA KECIL)
	glColor3f(0, 0, 0);

	// parameter mulut
	float mouthY = 1.88f;   // sedikit di bawah hidung
	float mouthZ = 0.35f;   // di depan wajah
	float mouthR = 0.02f;   // bola lebih kecil & halus

	// kiri paling
	glPushMatrix();
	glTranslatef(-0.16f, mouthY + 0.025f, mouthZ);
	glutSolidSphere(mouthR, 15, 15);
	glPopMatrix();

	// kiri
	glPushMatrix();
	glTranslatef(-0.11f, mouthY + 0.015f, mouthZ);
	glutSolidSphere(mouthR, 15, 15);
	glPopMatrix();

	// kiri tengah
	glPushMatrix();
	glTranslatef(-0.07f, mouthY, mouthZ);
	glutSolidSphere(mouthR, 15, 15);
	glPopMatrix();

	// tengah kiri (paling bawah)
	glPushMatrix();
	glTranslatef(-0.03f, mouthY - 0.015f, mouthZ);
	glutSolidSphere(mouthR, 15, 15);
	glPopMatrix();

	// tengah kanan (paling bawah)
	glPushMatrix();
	glTranslatef(0.03f, mouthY - 0.015f, mouthZ);
	glutSolidSphere(mouthR, 15, 15);
	glPopMatrix();

	// kanan tengah
	glPushMatrix();
	glTranslatef(0.07f, mouthY, mouthZ);
	glutSolidSphere(mouthR, 15, 15);
	glPopMatrix();

	// kanan
	glPushMatrix();
	glTranslatef(0.11f, mouthY + 0.015f, mouthZ);
	glutSolidSphere(mouthR, 15, 15);
	glPopMatrix();

	// kanan paling
	glPushMatrix();
	glTranslatef(0.16f, mouthY + 0.025f, mouthZ);
	glutSolidSphere(mouthR, 15, 15);
	glPopMatrix();
    //  TOPI SANTA
    // dasar putih
    glColor3f(1, 1, 1);
    glPushMatrix();
    glTranslatef(0, 2.25f, 0);
    glScalef(0.6f, 0.15f, 0.6f);
    glutSolidCube(1);
    glPopMatrix();
    // badan topi merah
    glColor3f(0.8f, 0.0f, 0.0f);
    glPushMatrix();
    glTranslatef(0, 2.25f, 0);
    glRotatef(-90, 1, 0, 0);
    glutSolidCone(0.3, 0.6, 20, 20);
    glPopMatrix();
    // bola putih ujung topi
    glColor3f(1, 1, 1);
    glPushMatrix();
    glTranslatef(0.15f, 2.75f, 0.15f);
    glutSolidSphere(0.08, 15, 15);
    glPopMatrix();

    glPopMatrix();
}
//........................................ kado..............................
void drawGifts() {

    struct Gift {
        float x, y, z;
        float scale;
        float r, g, b;
    };

    Gift gifts[] = {
        { -5.0f, 0.4f, 3.0f, 0.8f, 1.0f, 0.0f, 0.0f }, // BESAR (kiri jauh)
        {  0.0f, 0.5f, -4.0f, 1.2f, 0.0f, 0.5f, 1.0f }, // SEDANG (tengah)
        {  4.5f, 0.4f,-1.0f, 0.7f, 0.0f, 0.8f, 0.3f }, // KECIL (kanan)
        { -4.5f, 0.5f,-4.0f, 1.0f, 1.0f, 0.5f, 0.0f }, // SEDANG (belakang)oren
        {  5.5f, 0.4f, -5.5f, 0.6f, 0.8f, 0.2f, 0.8f }  // KECIL (pojok)
    };

    int count = sizeof(gifts) / sizeof(Gift);

    for (int i = 0; i < count; i++) {
        glPushMatrix();

        glTranslatef(gifts[i].x, gifts[i].y, gifts[i].z);
        glScalef(gifts[i].scale, gifts[i].scale, gifts[i].scale);

        // KOTAK
        glColor3f(gifts[i].r, gifts[i].g, gifts[i].b);
        glutSolidCube(1.0f);

        // PITA
        glColor3f(1.0f, 0.9f, 0.2f);

        glPushMatrix();
        glScalef(0.15f, 1.05f, 1.05f);
        glutSolidCube(1.01f);
        glPopMatrix();

        glPushMatrix();
        glScalef(1.05f, 0.15f, 1.05f);
        glutSolidCube(1.01f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, 0.55f, 0.15f);
        glutSolidSphere(0.15, 16, 16);
        glTranslatef(0.0f, 0.0f, -0.3f);
        glutSolidSphere(0.15, 16, 16);
        glPopMatrix();

        glPopMatrix();
    }
}

//============================================================================================DZIKRII==============================================================================================================================================
//......iglo................................................................
void drawnIgloo() {
    float radius = 0.6f;
    int slices = 30;
    int stacks = 30;

    glPushMatrix();
    glTranslatef(-4.0f, 0.0f, -3.0f);
    glScalef(5.6f, 5.25f, 5.6f);

    // WARNA PUTIH IGLOO
    glColor3f(0.95f, 0.97f, 1.0f);

    // ===== BADAN IGLOO (SETENGAH SPHERE) =====
    for (int i = stacks / 2; i < stacks; i++) {
        float lat0 = M_PI * (-0.5f + (float)i / stacks);
        float lat1 = M_PI * (-0.5f + (float)(i + 1) / stacks);

        float y0 = sin(lat0);
        float y1 = sin(lat1);

        float r0 = cos(lat0);
        float r1 = cos(lat1);

        glBegin(GL_TRIANGLE_STRIP);
        for (int j = 0; j <= slices; j++) {
            float lng = 2 * M_PI * j / slices;
            float x = cos(lng);
            float z = sin(lng);

            glNormal3f(x * r0, y0, z * r0);
            glVertex3f(radius * x * r0, radius * y0, radius * z * r0);

            glNormal3f(x * r1, y1, z * r1);
            glVertex3f(radius * x * r1, radius * y1, radius * z * r1);
        }
        glEnd();
    }
    glPopMatrix();
    
        // ===== LORONG PINTU IGLOO (SETENGAH SILINDER) =====
    glPushMatrix();

    // transformasi sama dengan igloo
    glTranslatef(-4.0f, 1.0f, -2.0f);
    glScalef(3.6f, 4.25f, 3.6f);

    // posisi pintu di depan dan sedikit ke bawah
    glTranslatef(0.0f, -0.25f, radius);

    float doorRadius = 0.25f;
    float doorLength = 0.45f;

    glColor3f(0.9f, 0.9f, 0.95f);

    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= slices; i++) {
        float angle = M_PI * i / slices;   // setengah lingkaran
        float x = cos(angle);
        float y = sin(angle);

        glNormal3f(x, y, 0.0f);
        glVertex3f(doorRadius * x, doorRadius * y, 0.0f);
        glVertex3f(doorRadius * x, doorRadius * y, doorLength);
    }
    glEnd();

    glPopMatrix();

    glPopMatrix();
}
//...............bendera......................
void drawIndonesianFlag() {
    glPushMatrix();
    glTranslatef(-7.0f, 0.0f, -0.0f);
    // TIANG 
    glColor3f(0.7f, 0.7f, 0.7f);
    GLUquadric* q = gluNewQuadric();
    glPushMatrix();
    glRotatef(-90, 1, 0, 0);
    gluCylinder(q, 0.05, 0.05, 4.5, 16, 16);
    glPopMatrix();

    //  KAIN BENDERA
    float width  = 2.4f;
    float height = 1.2f;
    float wave = 0.08f * sin(flagWave);

    glTranslatef(0.05f, 3.8f, 0.0f);

    // MERAH
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
        glVertex3f(0.0f,  height / 2, 0.0f);
        glVertex3f(width, height / 2 + wave, 0.0f);
        glVertex3f(width, 0.0f + wave, 0.0f);
        glVertex3f(0.0f,  0.0f, 0.0f);
    glEnd();

    // PUTIH (bawah)
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
        glVertex3f(0.0f,  0.0f, 0.0f);
        glVertex3f(width, 0.0f + wave, 0.0f);
        glVertex3f(width, -height / 2 + wave, 0.0f);
        glVertex3f(0.0f,  -height / 2, 0.0f);
    glEnd();

    gluDeleteQuadric(q);
    glPopMatrix();
}

//..............................................pohon banyak bukan pohon natal...................
void drawStaticChristmasTree() {
    glPushMatrix();
    // batang
    glColor3f(0.4f, 0.25f, 0.1f);
    glPushMatrix();
    glTranslatef(0, 0.5f, 0);
    glScalef(0.25f, 1.8f, 0.25f);
    glutSolidCube(1);
    glPopMatrix();
    // daun
    glColor3f(0.0f, 0.6f, 0.2f);
    for (int i = 0; i < 3; i++) {
        glPushMatrix();
        glTranslatef(0, 1.0f + i * 0.6f, 0);
        glRotatef(-90, 1, 0, 0);
        glutSolidCone(1.1f - i * 0.3f, 1.2f, 24, 24);
        glPopMatrix();
    }

    glPopMatrix();
}

void drawForest() {
    const int treeCount = 25;     // jumlah pohon
    const float radius = 10.0f;   // jari-jari lingkaran
    const float centerX = 0.0f;   // pusat lingkaran (lantai)
    const float centerZ = 0.0f;

    for (int i = 0; i < treeCount; i++) {
        float angle = 2.0f * PI * i / treeCount;

        float x = centerX + cos(angle) * radius;
        float z = centerZ + sin(angle) * radius;

        glPushMatrix();
        glTranslatef(x, 0.0f, z);

        // Hadap ke tengah (opsional tapi bagus)
        glRotatef(-angle * 180.0f / PI + 90.0f, 0, 1, 0);

        // Variasi ukuran dikit
        float scale = 1.2f + 0.2f * sin(i);
        glScalef(scale, scale, scale);

        drawStaticChristmasTree();
        glPopMatrix();
    }
}
//============================================================================================YUSEP=======================================================================================================

//TEKSTUR PROSEDURAL/lantaiii
void drawSnowFloor() {
    glEnable(GL_LIGHTING);

    const float size = 12.0f;
    const float tile = 0.4f;
    for (float x = -size; x < size; x += tile) {
        for (float z = -size; z < size; z += tile) {
            // Noise sederhana untuk tekstur salju
            float noise =
                0.85f +
                0.08f * sin(x * 3.1f) +
                0.06f * cos(z * 2.7f) +
                0.04f * sin((x + z) * 4.3f);
            // Warna salju (putih kebiruan)
            glColor3f(
                noise,
                noise + 0.02f,
                noise + 0.04f
            );

            glBegin(GL_QUADS);
            glNormal3f(0, 1, 0); // normal penting supaya kena cahaya
            glVertex3f(x, 0.0f, z);
            glVertex3f(x + tile, 0.0f, z);
            glVertex3f(x + tile, 0.0f, z + tile);
            glVertex3f(x, 0.0f, z + tile);
            glEnd();
        }
    }
}
///...........................................................pohon natal.........................................................
void drawChristmasTree1() {
    glPushMatrix();
    // Posisi pohon
    glTranslatef(3.2f, 0.0f, -2.2f);
    // Skala keseluruhan pohon
    glScalef(treeScale, treeScale, treeScale);//scale
    //  BATANG 
    glColor3f(0.4f, 0.25f, 0.1f);
    glPushMatrix();
    glTranslatef(0.0f, 0.8f, 0.0f);
    glScalef(0.35f, 2.0f, 0.35f);
    glutSolidCube(1.0f);
    glPopMatrix();
    // DAUN 
    glColor3f(0.0f, 0.6f, 0.2f);

    float baseHeight = 1.6f;   // tinggi awal daun
    float layerHeight = 0.65f; // jarak antar tingkat

    for (int i = 0; i < 5; i++) {
        glPushMatrix();

        float radius = 1.5f - i * 0.25f;   // makin ke atas makin kecil
        float height = 1.3f;               // tinggi kerucut
        float yPos   = baseHeight + i * layerHeight;

        glTranslatef(0.0f, yPos, 0.0f);
        glRotatef(-90, 1, 0, 0);

        glutSolidCone(radius, height, 32, 32);
        glPopMatrix();
    }

    // ORNAMEN PUNCAK 
    glColor3f(1.0f, 0.9f, 0.2f);
    glPushMatrix();
    glTranslatef(0.0f, baseHeight + 5 * layerHeight + 0.4f, 0.0f);
    glutSolidSphere(0.22, 16, 16);
    glPopMatrix();

    glPopMatrix();
}

//......................................... api.......................
void drawCampFire() {
    glPushMatrix();

    // POSISI API 
    glTranslatef(1.0f, 0.0f, 3.5f); // UBAH POSI

    // ================= KAYU 
    glColor3f(0.4f, 0.2f, 0.1f);
    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glRotatef(i * 45, 0, 1, 0);
        glTranslatef(0.0f, 0.1f, 0.0f);
        glScalef(0.2f, 0.5f, 2.0f);
        glutSolidCube(1);
        glPopMatrix();
    }

    // API BERGERAK 
    float flameHeight = 0.8f + 0.15f * sin(fireTime);
    float flameWidth  = 0.35f + 0.05f * cos(fireTime * 2);
    // api merah (bawah)
    glColor3f(1.0f, 0.2f, 0.0f);
    glPushMatrix();
    glTranslatef(0, 0.2f, 0);
    glRotatef(-90, 1, 0, 0);
    glutSolidCone(flameWidth, flameHeight, 20, 20);
    glPopMatrix();
    // api oranye (tengah)
    glColor3f(1.0f, 0.5f, 0.0f);
    glPushMatrix();
    glTranslatef(0, 0.35f, 0);
    glRotatef(-90, 1, 0, 0);
    glutSolidCone(flameWidth * 0.7f, flameHeight * 0.8f, 20, 20);
    glPopMatrix();
    // api kuning (atas)
    glColor3f(1.0f, 0.9f, 0.2f);
    glPushMatrix();
    glTranslatef(0, 0.55f, 0);
    glutSolidSphere(0.12f + 0.03f * sin(fireTime * 3), 16, 16);
    glPopMatrix();
	// ..............CAHAYA API.........
	float flicker = 0.6f + 0.4f * sin(fireTime * 2.5f);

	GLfloat fireAmbient[]  = {0.15f * flicker, 0.07f * flicker, 0.02f * flicker, 1.0f};
	GLfloat fireDiffuse[]  = {1.0f * flicker, 0.45f * flicker, 0.1f * flicker, 1.0f};
	GLfloat fireSpecular[] = {1.0f * flicker, 0.6f * flicker, 0.2f * flicker, 1.0f};

	// Posisi cahaya (di tengah api)
	GLfloat firePos[] = {0.0f, 0.6f, 0.0f, 1.0f};

	glLightfv(GL_LIGHT1, GL_POSITION, firePos);
	glLightfv(GL_LIGHT1, GL_AMBIENT, fireAmbient);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, fireDiffuse);
	glLightfv(GL_LIGHT1, GL_SPECULAR, fireSpecular);

	// Atenuasi (jarak pendek)
	glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 0.6f);
	glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.3f);
	glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.2f);

    glPopMatrix();
}
//============================================================================================GHINA================================================================================================================================================
// .............................................. MEJA.....................................................
void drawTable() {
    glPushMatrix();
    // Posisi meja (atur di sini kalau mau geser)
    glTranslatef(-1.0f, 0.0f, 2.7f);
    glRotatef(tableRotation, 0.0f, 1.0f, 0.0f); // sumbu Y

    // ======== DAUN MEJA ========
    glColor3f(0.55f, 0.27f, 0.07f); // coklat kayu
    glPushMatrix();
    glTranslatef(0.0f, 1.0f, 0.0f);
    glScalef(2.0f, 0.15f, 1.2f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // ======== KAKI MEJA ========
    glColor3f(0.45f, 0.22f, 0.05f);

    float legX = 0.85f;
    float legZ = 0.45f;

    for (int i = -1; i <= 1; i += 2) {
        for (int j = -1; j <= 1; j += 2) {
            glPushMatrix();
            glTranslatef(i * legX, 0.5f, j * legZ);
            glScalef(0.15f, 1.0f, 0.15f);
            glutSolidCube(1.0f);
            glPopMatrix();
        }
    }

    glPopMatrix();
}

// ................... POT BUNGA.....................
void drawFlowerPot() {
    glPushMatrix();
	glDisable(GL_LIGHTING); 
    // posisinya DI ATAS MEJA
    glTranslatef(-1.0f, 1.15f, 2.7f);
    //glRotatef(potRotation, 0.0f, 1.0f, 0.0f);//rotate
    GLUquadric* q = gluNewQuadric();
    gluQuadricNormals(q, GLU_SMOOTH);

    // POT
    glColor3f(0.6f, 0.3f, 0.15f);
    glRotatef(-90, 1, 0, 0);
    gluCylinder(q, 0.18, 0.22, 0.25, 24, 8);

    // TANAH
    glRotatef(90, 1, 0, 0);
    glTranslatef(0, 0.22f, 0);
    glColor3f(0.25f, 0.15f, 0.05f);
    glutSolidSphere(0.17, 16, 16);

    // BATANG
    glTranslatef(0, 0.13f, 0);
    glColor3f(0.1f, 0.5f, 0.1f);
    glRotatef(-90, 1, 0, 0);
    gluCylinder(q, 0.03, 0.03, 0.25, 12, 6);

    // BUNGA
    glRotatef(90, 1, 0, 0);
    glTranslatef(0, 0.27f, 0);
    glColor3f(1.0f, 0.2f, 0.4f);
    glutSolidSphere(0.09, 16, 16);

    gluDeleteQuadric(q);
    glPopMatrix();
}


// ............................hujan salju..................
void drawSnowfall() {
    if (!snowEnabled) return;

    glDisable(GL_LIGHTING);        // salju tidak dipengaruhi cahaya
    glColor3f(1.0f, 1.0f, 1.0f);
    glPointSize(5.0f);

    glBegin(GL_POINTS);
    for (int i = 0; i < MAX_SNOW; i++) {
        glVertex3f(snowX[i], snowY[i], snowZ[i]);
    }
    glEnd();

    glEnable(GL_LIGHTING);
}

void updateSnowfall() {
    if (!snowEnabled) return;

    for (int i = 0; i < MAX_SNOW; i++) {
        snowY[i] -= snowSpeed[i];

        // kalau sudah sampai tanah muncul lagi di atas
        if (snowY[i] < 0.0f) {
            snowY[i] = (rand() % 100) / 5.0f + 5.0f;
            snowX[i] = ((rand() % 200) - 100) / 10.0f;
            snowZ[i] = ((rand() % 200) - 100) / 10.0f;
        }
    }
}
//=================================================================================================================================================================================================================================================
// --------------------------- MENGGAMBAR SEMUA OBJEK.............
void drawBathroom() {
    drawSnowFloor();     // LANTAI SALJU
    //drawIgloo();
    drawTable();
    drawChristmasTree1();
	drawForest(); 
	drawSnowfall(); 
	drawGifts();
	drawSnowmanSanta();
	drawFlowerPot();
	drawCampFire();
	drawnIgloo();
	drawIndonesianFlag();

}
// --------------------------- LAMPU (INDIKATOR)............
void drawLightSource() {
    if (!lightingEnabled) return;

    glDisable(GL_LIGHTING);

    glPushMatrix();
    glTranslatef(0, 13.6f, 2);
    glColor3f(1.0f, 0.0f, 0.0f);
    glutSolidSphere(0.7f, 12, 12);//ukuran
    glPopMatrix();

    glEnable(GL_LIGHTING);
}

//===========================================================================================yusep=================================================================================================================================================
// --------------------------- UPDATE KAMERA............
void updateCamera() {
    float yawRad = cameraYaw * PI / 180;
    float pitchRad = cameraPitch * PI / 180;

    float forwardX = sin(yawRad) * cos(pitchRad);
    float forwardY = -sin(pitchRad);
    float forwardZ = -cos(yawRad) * cos(pitchRad);

    float rightX = sin(yawRad + PI/2);
    float rightZ = -cos(yawRad + PI/2);

    if (keys['w'] || keys['W']) {
        cameraPosX += forwardX * MOVE_SPEED;
        cameraPosY += forwardY * MOVE_SPEED;
        cameraPosZ += forwardZ * MOVE_SPEED;
    }
    if (keys['s'] || keys['S']) {
        cameraPosX -= forwardX * MOVE_SPEED;
        cameraPosY -= forwardY * MOVE_SPEED;
        cameraPosZ -= forwardZ * MOVE_SPEED;
    }
    if (keys['a'] || keys['A']) {
        cameraPosX -= rightX * MOVE_SPEED;
        cameraPosZ -= rightZ * MOVE_SPEED;
    }
    if (keys['d'] || keys['D']) {
        cameraPosX += rightX * MOVE_SPEED;
        cameraPosZ += rightZ * MOVE_SPEED;
    }
    if (keys[' ']) cameraPosY += MOVE_SPEED;
    if (keys[GLUT_KEY_CTRL_L] || keys[GLUT_KEY_CTRL_R]) cameraPosY -= MOVE_SPEED;
}

//=================================================================================================================================================================================================================================================
// --------------------------- DISPLAY...............
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, (double)windowWidth / windowHeight, 0.1, 100);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float yawRad = cameraYaw * PI / 180;
    float pitchRad = cameraPitch * PI / 180;

    float lx = cameraPosX + sin(yawRad)*cos(pitchRad);
    float ly = cameraPosY - sin(pitchRad);
    float lz = cameraPosZ - cos(yawRad)*cos(pitchRad);

    gluLookAt(cameraPosX, cameraPosY, cameraPosZ, lx, ly, lz, 0, 1, 0);
    
    drawnIgloo();


    updateLightingLogic();
    drawBathroom();
    drawLightSource();

    glutSwapBuffers();
}


// --------------------------- INPUT KEYBOARD.........................

void keyboard(unsigned char key, int x, int y) {
    keys[key] = true;
	//rotate dari meja
    if (key == 27) exit(0);
    if (key == 'o' || key == 'O') {
        tableRotation += 5.0f;   // ke kanan
        if (tableRotation >= 360.0f)
            tableRotation -= 360.0f;
    }

    if (key == 'p' || key == 'P') {
        tableRotation -= 5.0f;   // ke kiri
        if (tableRotation < 0.0f)
            tableRotation += 360.0f;
    }
    
    //scale dari pohon
    if (key == '+' || key == '=') {
        treeScale += 0.1f;
        if (treeScale > 5.0f) treeScale = 5.0f;
    }

    if (key == '-' || key == '_') {
        treeScale -= 0.1f;
        if (treeScale < 0.3f) treeScale = 0.3f;
    }
	//.........
    if (key == 'l' || key == 'L') lightingEnabled = !lightingEnabled;

    if (key == '1') lightMode = 1;//Ambient + Diffuse + Specular
    if (key == '2') lightMode = 2;//Ambient saja
    if (key == '3') lightMode = 3;//Diffuse saja
    if (key == '4') lightMode = 4;//Specular saja
	
    if (key == 'y' || key == 'Y') isDirectional = !isDirectional;
    if (key == 'h' || key == 'H') isSpotlight = !isSpotlight;

    if (key == 'j' || key == 'J') { spotCutoff -= 2; if (spotCutoff < 0) spotCutoff = 0; }
    if (key == 'k' || key == 'K') { spotCutoff += 2; if (spotCutoff > 90) spotCutoff = 90; }

    if (key == 'n' || key == 'N') linearAttenuation += 0.03f;
    if (key == 'm' || key == 'M') { linearAttenuation -= 0.03f; if (linearAttenuation < 0) linearAttenuation = 0; }

    if (key == 'i' || key == 'I') isShiny = !isShiny;
    //salju on off
    if (key == 'u' || key == 'U') {
    snowEnabled = !snowEnabled;
}

}

void keyboardUp(unsigned char key, int x, int y) {
    keys[key] = false;
}

// --------------------------- tombol khusus boneka................
void specialKey(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_UP:    // maju
            snowmanZ -= snowmanSpeed;
            break;

        case GLUT_KEY_DOWN:  // mundur
            snowmanZ += snowmanSpeed;
            break;

        case GLUT_KEY_LEFT:  // kiri
            snowmanX -= snowmanSpeed;
            break;

        case GLUT_KEY_RIGHT: // kanan
            snowmanX += snowmanSpeed;
            break;
    }
}
void specialKeyUp(int key, int x, int y) {
    if (key == GLUT_KEY_CTRL_L || key == GLUT_KEY_CTRL_R) keys[key] = false;
}

///=======================================================================================yusep====================================================================================================================================================
// --------------------------- INPUT MOUSE (GERAK)................
void mouseMotion(int x, int y) {
    int centerX = windowWidth / 2;
    int centerY = windowHeight / 2;

    if (x == centerX && y == centerY) return;

    float deltaX = (x - centerX) * MOUSE_SENSITIVITY * 50;
    float deltaY = (y - centerY) * MOUSE_SENSITIVITY * 50;

    cameraYaw += deltaX;
    cameraPitch += deltaY;

    if (cameraPitch > 89) cameraPitch = 89;
    if (cameraPitch < -89) cameraPitch = -89;

    glutWarpPointer(centerX, centerY);
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        mouseActive = true;
        glutSetCursor(GLUT_CURSOR_NONE);
        glutWarpPointer(windowWidth/2, windowHeight/2);
        lastMouseX = windowWidth/2; 
        lastMouseY = windowHeight/2; 

    }
}
//==================================================================================================================================================================================================================================================
// --------------------------- IDLE LOOP..............
void idle() {
    updateCamera();
    updateSnowfall();
    glutPostRedisplay();
    fireTime += 0.08f;//api grak
    fireTime += 0.012f;
}
// --------------------------- RESPON PERUBAHAN WINDOW
void reshape(int w, int h) { 
    windowWidth = w; 
    windowHeight = h; 
    glViewport(0, 0, w, h); 
} 
// --------------------------- MAIN
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH | GLUT_MULTISAMPLE);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("klompok 10");
    glClearColor(0.0f, 0.0f, 1.0f, 1);
    initLighting();
	initSnow();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutKeyboardUpFunc(keyboardUp);
    glutSpecialFunc(specialKey);
    glutSpecialUpFunc(specialKeyUp);
    glutPassiveMotionFunc(mouseMotion);
    glutMotionFunc(mouseMotion);
    glutMouseFunc(mouse);
    glutIdleFunc(idle);
    glutMainLoop();
    return 0;
}
