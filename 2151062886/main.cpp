#define GL_SILENCE_DEPRECATION
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#ifdef __APPLE_CC__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <math.h> // Thêm thu vi?n math d? tính toán camera


// Các bi?n cho h? th?ng di?u khi?n camera m?i
float eyeX=7.0, eyeY=2.0, eyeZ=15.0;
float dirX, dirY, dirZ;
float yaw = -115.0f;
float pitch = -7.0f;
int lastX, lastY;
bool firstMouse = true;

// BI?N M?I CHO QU?T TR?N
float fan_rotation = 0.0f;

GLboolean redFlag = true, switchOne = false, switchTwo=false, switchLamp=false, amb1=true, diff1=true, spec1=true, amb2=true, diff2=true, spec2=true, amb3=true, diff3=true, spec3=true;
double windowHeight=1200, windowWidth=800;
double theta = 180.0, y = 1.36, z = 7.97888;

GLuint wood_texture_id;

static GLfloat v_cube[8][3] =
{
    {0.0, 0.0, 0.0}, //0
    {0.0, 0.0, 3.0}, //1
    {3.0, 0.0, 3.0}, //2
    {3.0, 0.0, 0.0}, //3
    {0.0, 3.0, 0.0}, //4
    {0.0, 3.0, 3.0}, //5
    {3.0, 3.0, 3.0}, //6
    {3.0, 3.0, 0.0}  //7
};

static GLubyte quadIndices[6][4] =
{
    {0, 1, 2, 3}, //bottom
    {4, 5, 6, 7}, //top
    {5, 1, 2, 6}, //front
    {0, 4, 7, 3}, // back is clockwise
    {2, 3, 7, 6}, //right
    {1, 5, 4, 0}  //left is clockwise
};



static void getNormal3p
(GLfloat x1, GLfloat y1,GLfloat z1, GLfloat x2, GLfloat y2,GLfloat z2, GLfloat x3, GLfloat y3,GLfloat z3)
{
    GLfloat Ux, Uy, Uz, Vx, Vy, Vz, Nx, Ny, Nz;

    Ux = x2-x1;
    Uy = y2-y1;
    Uz = z2-z1;

    Vx = x3-x1;
    Vy = y3-y1;
    Vz = z3-z1;

    Nx = Uy*Vz - Uz*Vy;
    Ny = Uz*Vx - Ux*Vz;
    Nz = Ux*Vy - Uy*Vx;

    glNormal3f(Nx,Ny,Nz);
}


void drawCube()
{
    glBegin(GL_QUADS);
    for (GLint i = 0; i <6; i++)
    {
        getNormal3p(v_cube[quadIndices[i][0]][0], v_cube[quadIndices[i][0]][1], v_cube[quadIndices[i][0]][2],
                    v_cube[quadIndices[i][1]][0], v_cube[quadIndices[i][1]][1], v_cube[quadIndices[i][1]][2],
                    v_cube[quadIndices[i][2]][0], v_cube[quadIndices[i][2]][1], v_cube[quadIndices[i][2]][2]);
        glVertex3fv(&v_cube[quadIndices[i][0]][0]);
        glVertex3fv(&v_cube[quadIndices[i][1]][0]);
        glVertex3fv(&v_cube[quadIndices[i][2]][0]);
        glVertex3fv(&v_cube[quadIndices[i][3]][0]);
    }
    glEnd();
}

void drawCube1(GLfloat difX, GLfloat difY, GLfloat difZ, GLfloat ambX=0, GLfloat ambY=0, GLfloat ambZ=0, GLfloat shine=50, GLfloat alpha = 1.0)
{
    GLfloat no_mat[] = { 0.0, 0.0, 0.0, 1.0 };
    GLfloat mat_ambient[] = { ambX, ambY, ambZ, alpha };
    GLfloat mat_diffuse[] = { difX, difY, difZ, alpha  };
    GLfloat mat_specular[] = { 1.0, 1.0, 1.0, 1.0 };
    GLfloat mat_shininess[] = {shine};

    glMaterialfv( GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv( GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv( GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv( GL_FRONT, GL_SHININESS, mat_shininess);
    glMaterialfv(GL_FRONT, GL_EMISSION, no_mat);
    
    glBegin(GL_QUADS);
    
    for (GLint i = 0; i <6; i++)
    {
        getNormal3p(v_cube[quadIndices[i][0]][0], v_cube[quadIndices[i][0]][1], v_cube[quadIndices[i][0]][2],
                    v_cube[quadIndices[i][1]][0], v_cube[quadIndices[i][1]][1], v_cube[quadIndices[i][1]][2],
                    v_cube[quadIndices[i][2]][0], v_cube[quadIndices[i][2]][1], v_cube[quadIndices[i][2]][2]);
        glVertex3fv(&v_cube[quadIndices[i][0]][0]);
        glVertex3fv(&v_cube[quadIndices[i][1]][0]);
        glVertex3fv(&v_cube[quadIndices[i][2]][0]);
        glVertex3fv(&v_cube[quadIndices[i][3]][0]);
    }
    glEnd();
}

static GLfloat v_trapezoid[8][3] =
{
    {0.0, 0.0, 0.0}, //0
    {0.0, 0.0, 3.0}, //1
    {3.0, 0.0, 3.0}, //2
    {3.0, 0.0, 0.0}, //3
    {0.5, 3.0, 0.5}, //4
    {0.5, 3.0, 2.5}, //5
    {2.5, 3.0, 2.5}, //6
    {2.5, 3.0, 0.5}  //7
};

static GLubyte TquadIndices[6][4] =
{
    {0, 1, 2, 3}, //bottom
    {4, 5, 6, 7}, //top
    {5, 1, 2, 6}, //front
    {0, 4, 7, 3}, // back is clockwise
    {2, 3, 7, 6}, //right
    {1, 5, 4, 0}  //left is clockwise
};

void drawTrapezoid(GLfloat difX, GLfloat difY, GLfloat difZ, GLfloat ambX, GLfloat ambY, GLfloat ambZ, GLfloat shine=50)
{
    GLfloat no_mat[] = { 0.0, 0.0, 0.0, 1.0 };
    GLfloat mat_ambient[] = { ambX, ambY, ambZ, 1.0 };
    GLfloat mat_diffuse[] = { difX, difY, difZ, 1.0 };
    GLfloat mat_specular[] = { 1.0, 1.0, 1.0, 1.0 };
    GLfloat mat_emission[] = {difX, difY, difZ, 0.0};
    GLfloat mat_shininess[] = {shine};

    glMaterialfv( GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv( GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv( GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv( GL_FRONT, GL_SHININESS, mat_shininess);
    
    if(switchLamp==true){
    glMaterialfv(GL_FRONT, GL_EMISSION, mat_emission);
    } else {
        glMaterialfv(GL_FRONT, GL_EMISSION, no_mat);
    }
    
    glBegin(GL_QUADS);
    for (GLint i = 0; i <6; i++)
    {
        getNormal3p(v_trapezoid[TquadIndices[i][0]][0], v_trapezoid[TquadIndices[i][0]][1], v_trapezoid[TquadIndices[i][0]][2],
        v_trapezoid[TquadIndices[i][1]][0], v_trapezoid[TquadIndices[i][1]][1], v_trapezoid[TquadIndices[i][1]][2],
        v_trapezoid[TquadIndices[i][2]][0], v_trapezoid[TquadIndices[i][2]][1], v_trapezoid[TquadIndices[i][2]][2]);
        
        glVertex3fv(&v_trapezoid[TquadIndices[i][0]][0]);
        glVertex3fv(&v_trapezoid[TquadIndices[i][1]][0]);
        glVertex3fv(&v_trapezoid[TquadIndices[i][2]][0]);
        glVertex3fv(&v_trapezoid[TquadIndices[i][3]][0]);
    }
    glEnd();
}


//Drawing pyramid *************************
static GLfloat v_pyramid[5][3] =
{
    {0.0, 0.0, 0.0},
    {0.0, 0.0, 2.0},
    {2.0, 0.0, 2.0},
    {2.0, 0.0, 0.0},
    {1.0, 4.0, 1.0}
};

static GLubyte p_Indices[4][3] =
{
    {4, 1, 2},
    {4, 2, 3},
    {4, 3, 0},
    {4, 0, 1}
};

static GLubyte PquadIndices[1][4] =
{
    {0, 3, 2, 1}
};

void drawpyramid(GLfloat difX, GLfloat difY, GLfloat difZ, GLfloat ambX, GLfloat ambY, GLfloat ambZ, GLfloat shine)
{
    GLfloat no_mat[] = { 0.0, 0.0, 0.0, 1.0 };
    GLfloat mat_ambient[] = { ambX, ambY, ambZ, 1.0 };
    GLfloat mat_diffuse[] = { difX, difY, difZ, 1.0 };
    GLfloat mat_specular[] = { 1.0, 1.0, 1.0, 1.0 };
    GLfloat mat_shininess[] = {shine};

    glMaterialfv( GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv( GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv( GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv( GL_FRONT, GL_SHININESS, mat_shininess);

    glBegin(GL_TRIANGLES);
    for (GLint i = 0; i <4; i++)
    {
        getNormal3p(v_pyramid[p_Indices[i][0]][0], v_pyramid[p_Indices[i][0]][1], v_pyramid[p_Indices[i][0]][2],
                    v_pyramid[p_Indices[i][1]][0], v_pyramid[p_Indices[i][1]][1], v_pyramid[p_Indices[i][1]][2],
                    v_pyramid[p_Indices[i][2]][0], v_pyramid[p_Indices[i][2]][1], v_pyramid[p_Indices[i][2]][2]);
        glVertex3fv(&v_pyramid[p_Indices[i][0]][0]);
        glVertex3fv(&v_pyramid[p_Indices[i][1]][0]);
        glVertex3fv(&v_pyramid[p_Indices[i][2]][0]);
    }
    glEnd();

    glBegin(GL_QUADS);
    for (GLint i = 0; i <1; i++)
    {
        getNormal3p(v_pyramid[PquadIndices[i][0]][0], v_pyramid[PquadIndices[i][0]][1], v_pyramid[PquadIndices[i][0]][2],
                    v_pyramid[PquadIndices[i][1]][0], v_pyramid[PquadIndices[i][1]][1], v_pyramid[PquadIndices[i][1]][2],
                    v_pyramid[PquadIndices[i][2]][0], v_pyramid[PquadIndices[i][2]][1], v_pyramid[PquadIndices[i][2]][2]);
        glVertex3fv(&v_pyramid[PquadIndices[i][0]][0]);
        glVertex3fv(&v_pyramid[PquadIndices[i][1]][0]);
        glVertex3fv(&v_pyramid[PquadIndices[i][2]][0]);
        glVertex3fv(&v_pyramid[PquadIndices[i][3]][0]);
    }
    glEnd();

}

void polygon(GLfloat difX, GLfloat difY, GLfloat difZ, GLfloat ambX, GLfloat ambY, GLfloat ambZ, GLfloat shine)
{
    GLfloat no_mat[] = { 0.0, 0.0, 0.0, 1.0 };
    GLfloat mat_ambient[] = { ambX, ambY, ambZ, 1.0 };
    GLfloat mat_diffuse[] = { difX, difY, difZ, 1.0 };
    GLfloat mat_specular[] = { 1.0, 1.0, 1.0, 1.0 };
    GLfloat mat_shininess[] = {shine};

    glMaterialfv( GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv( GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv( GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv( GL_FRONT, GL_SHININESS, mat_shininess);
    
    glBegin(GL_POLYGON);
    glVertex2f(0,0);
    glVertex2f(6,0);
    glVertex2f(5.8,1);
    glVertex2f(5.2,2);
    glVertex2f(5, 2.2);
    glVertex2f(4, 2.8);
    glVertex2f(3,3);
    glVertex2f(2, 2.8);
    glVertex2f(1, 2.2);
    glVertex2f(0.8, 2);
    glVertex2f(0.2,1);
    //glVertex2f(0,0);
    
    glEnd();
}

void polygonLine(GLfloat difX, GLfloat difY, GLfloat difZ, GLfloat ambX, GLfloat ambY, GLfloat ambZ, GLfloat shine)
{
    GLfloat no_mat[] = { 0.0, 0.0, 0.0, 1.0 };
    GLfloat mat_ambient[] = { ambX, ambY, ambZ, 1.0 };
    GLfloat mat_diffuse[] = { difX, difY, difZ, 1.0 };
    GLfloat mat_specular[] = { 1.0, 1.0, 1.0, 1.0 };
    GLfloat mat_shininess[] = {shine};

    glMaterialfv( GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv( GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv( GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv( GL_FRONT, GL_SHININESS, mat_shininess);
    glBegin(GL_LINE_STRIP);
    //glVertex2f(0,0);
    glVertex2f(6,0);
    glVertex2f(5.8,1);
    glVertex2f(5.2,2);
    glVertex2f(5, 2.2);
    glVertex2f(4, 2.8);
    glVertex2f(3,3);
    glVertex2f(2, 2.8);
    glVertex2f(1, 2.2);
    glVertex2f(0.8, 2);
    glVertex2f(0.2,1);
    glVertex2f(0,0);
    
    glEnd();
}

void drawSphere(GLfloat difX, GLfloat difY, GLfloat difZ, GLfloat ambX, GLfloat ambY, GLfloat ambZ, GLfloat shine=90)
{
    GLfloat no_mat[] = { 0.0, 0.0, 0.0, 1.0 };
    GLfloat mat_ambient[] = { ambX, ambY, ambZ, 1.0 };
    GLfloat mat_diffuse[] = { difX, difY, difZ, 1.0 };
    GLfloat mat_specular[] = { 1.0, 1.0, 1.0, 1.0 };
    GLfloat mat_shininess[] = {shine};

    glMaterialfv( GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv( GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv( GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv( GL_FRONT, GL_SHININESS, mat_shininess);
    
    glutSolidSphere (3.0, 20, 16);
}

void cupboard()
{
    // THAY Ð?I: Di chuy?n t? qu?n áo sát vào tu?ng sau (z=0.5)
    // T?a d? m?i s? là z = 0.5 (tu?ng) + 0.1 (kho?ng cách nh?) = 0.6
    float baseZ = 1.6f;

    // T? qu?n áo
    glPushMatrix();
    glTranslatef(4, 0, baseZ); // Thay d?i t?a d? Z ? dây
    glScalef(0.5, 1, 0.5);
    drawCube1(0.8, 0.7, 0.55, 0.4, 0.35, 0.27);
    glPopMatrix();
        
    // Các chi ti?t c?a t? cung du?c di chuy?n theo
    float frontZ = baseZ + 1.5; // M?t tru?c c?a t? (0.6 + 0.5*3)

    glPushMatrix();
    glTranslatef(4, 1, frontZ);
    glScalef(0.5, 0.01, 0.0001);
    drawCube1(0.2,0.2,0.2,  0.1, 0.1, 0.1);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(4, 0.5, frontZ);
    glScalef(0.5, 0.01, 0.0001);
    drawCube1(0.2,0.2,0.2,  0.1, 0.1, 0.1);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(4, 0, frontZ);
    glScalef(0.5, 0.01, 0.0001);
    drawCube1(0.2,0.2,0.2,  0.1, 0.1, 0.1);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(5.5, 0, frontZ);
    glScalef(0.01, 1, 0.0001);
    drawCube1(0.2,0.2,0.2,  0.1, 0.1, 0.1);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(4.75, 1, frontZ);
    glScalef(0.01, 0.67, 0.0001);
    drawCube1(0.2,0.2,0.2,  0.1, 0.1, 0.1);
    glPopMatrix();
    
    glPushMatrix();
    glTranslatef(4, 0, frontZ);
    glScalef(0.01, 1, 0.0001);
    drawCube1(0.2,0.2,0.2,  0.1, 0.1, 0.1);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(5, 1.4, frontZ);
    glScalef(0.02, 0.18, 0.01);
    drawCube1(0.75,0.75,0.75,  0.37, 0.37, 0.37);
    glPopMatrix();
    
    glPushMatrix();
    glTranslatef(5.02, 1.9, frontZ + 0.01);
    glScalef(0.02, 0.02, 0.01);
    drawSphere(0.75,0.75,0.75,  0.37, 0.37, 0.37,  10);
    glPopMatrix();
    
    glPushMatrix();
    glTranslatef(4.5, 1.4, frontZ);
    glScalef(0.02, 0.18, 0.01);
    drawCube1(0.75,0.75,0.75,  0.37, 0.37, 0.37);
    glPopMatrix();
    
    glPushMatrix();
    glTranslatef(4.52, 1.9, frontZ + 0.01);
    glScalef(0.02, 0.02, 0.01);
    drawSphere(0.75,0.75,0.75,  0.37, 0.37, 0.37,  10);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(4.5, 0.7, frontZ);
    glScalef(0.16, 0.02, 0.01);
    drawCube1(0.75,0.75,0.75,  0.37, 0.37, 0.37);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(4.5, 0.25, frontZ);
    glScalef(0.16, 0.02, 0.01);
    drawCube1(0.75,0.75,0.75,  0.37, 0.37, 0.37);
    glPopMatrix();
}

GLuint loadTexture(const char* filename)
{
    GLuint texture_id;
    glGenTextures(1, &texture_id);
    glBindTexture(GL_TEXTURE_2D, texture_id);

    // Thi?t l?p các tham s? texture wrapping và filtering
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // Load ?nh và t?o texture
    int width, height, nrChannels;
    unsigned char* data = stbi_load(filename, &width, &height, &nrChannels, 0);
    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        stbi_image_free(data);
        std::cout << "Load texture thanh cong: " << filename << std::endl;
    } else {
        std::cout << "Khong the load texture: " << filename << std::endl;
    }
    return texture_id;
}

void drawTexturedCube(GLuint textureID)
{
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textureID);

    // Thi?t l?p màu s?c v?t li?u (ánh sáng v?n ?nh hu?ng d?n texture)
    GLfloat mat_ambient[] = { 0.8, 0.8, 0.8, 1.0 };
    GLfloat mat_diffuse[] = { 1.0, 1.0, 1.0, 1.0 };
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);

    glBegin(GL_QUADS);
    for (GLint i = 0; i < 6; i++)
    {
        getNormal3p(v_cube[quadIndices[i][0]][0], v_cube[quadIndices[i][0]][1], v_cube[quadIndices[i][0]][2],
                    v_cube[quadIndices[i][1]][0], v_cube[quadIndices[i][1]][1], v_cube[quadIndices[i][1]][2],
                    v_cube[quadIndices[i][2]][0], v_cube[quadIndices[i][2]][1], v_cube[quadIndices[i][2]][2]);
        
        // Gán t?a d? texture cho t?ng d?nh
        glTexCoord2f(0.0f, 0.0f); glVertex3fv(&v_cube[quadIndices[i][0]][0]);
        glTexCoord2f(1.0f, 0.0f); glVertex3fv(&v_cube[quadIndices[i][1]][0]);
        glTexCoord2f(1.0f, 1.0f); glVertex3fv(&v_cube[quadIndices[i][2]][0]);
        glTexCoord2f(0.0f, 1.0f); glVertex3fv(&v_cube[quadIndices[i][3]][0]);
    }
    glEnd();

    glDisable(GL_TEXTURE_2D);
} 

void room()
{
     // Th?m
    glPushMatrix();
    glTranslatef(3, -0.2, 7);
    glScalef(1.3, 0.01, 1.7);
    drawCube1(0.7, 0.7, 0.7, 0.35, 0.35, 0.35);
    glPopMatrix();

    // Tu?ng
    glPushMatrix();
    glTranslatef(-1.5, -1, .5);
    glScalef(5, 2, 0.1);
    drawCube1(0.9, 0.9, 0.9, 0.45, 0.45, 0.45);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(-4.5, -1, 0);
    glScalef(1, 2, 5);
    drawCube1(0.9, 0.9, 0.9, 0.45, 0.45, 0.45);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(8, -1, 0);
    glScalef(0.2, 2, 5);
    drawCube1(0.9, 0.9, 0.9, 0.45, 0.45, 0.45);
    glPopMatrix();

    // Tr?n nhà
    glPushMatrix();
    glTranslatef(-2, 5.1, 0);
    glScalef(5, 0.1, 7);
    drawCube1(1.0, 1.0, 1.0, 0.5, 0.5, 0.5);
    glPopMatrix();

    // THAY Ð?I: V? sàn nhà b?ng texture
    glPushMatrix();
    glTranslatef(-5.0, -0.5, 0.0);
    glScalef(5, 0.1, 7);
    drawTexturedCube(wood_texture_id);
    glPopMatrix();
}

void bed()
{
    //bed headboard - Ð?u giu?ng màu xám d?m
    glPushMatrix();
    glScalef(0.1, 0.5, 0.9);
    glTranslatef(-2,-0.5,6.2);
    drawCube1(0.25,0.25,0.3,  0.12,0.12,0.15);
    glPopMatrix();
    
    //bed body - Thân giu?ng màu xám d?m
    glPushMatrix();
    glScalef(1, 0.2, 0.9);
    glTranslatef(0,-0.5,6.2);
    drawCube1(0.25, 0.25, 0.3,   0.12,0.12,0.15);
    glPopMatrix();
    
    //pillow right far - G?i và chan màu tr?ng
    glPushMatrix();
    glTranslatef(0.5,0.5,6);
    glRotatef(20, 0,0,1);
    glScalef(0.1, 0.15, 0.28);
    drawCube1(0.9, 0.9, 0.9,  0.45,0.45,0.45);
    glPopMatrix();
    
    //pillow left near
    glPushMatrix();
    glTranslatef(0.5,0.5,7.2);
    glRotatef(22, 0,0,1);
    glScalef(0.1, 0.15, 0.28);
    drawCube1(0.9, 0.9, 0.9,  0.45,0.45,0.45);
    glPopMatrix();
    
    //blanket
    glPushMatrix();
    glTranslatef(1.4,0.45,5.5);
    glScalef(0.5, 0.05, 0.95);
    drawCube1(0.85, 0.85, 0.85,  0.42,0.42,0.42);
    glPopMatrix();
    
    //blanket side left part
    glPushMatrix();
    glTranslatef(1.4,-0.3,8.16);
    glScalef(0.5, 0.25, 0.05);
    drawCube1(0.85, 0.85, 0.85,  0.42,0.42,0.42);
    glPopMatrix();
}

//====================================================================
// HÀM ÐÃ C?P NH?T: T? lùi v? sau, di?n tho?i có màn hình trong su?t
//====================================================================
void bedsideDrawer()
{
    // S?A Ð?I: Gi?m giá tr? Z d? lùi t? v? phía tu?ng (tu?ng ? z=0.5)
    float baseZ = 9.5f; // Giá tr? cu là 9.5f

    // --- Ph?n v? t? d?u giu?ng (GI? NGUYÊN) ---
    // T? d?u giu?ng
    glPushMatrix();
    glTranslatef(0.5, -0.1, baseZ);
    glScalef(0.12, 0.2, 0.23);
    drawCube1(0.9, 0.9, 0.9, 0.45, 0.45, 0.45);
    glPopMatrix();
      
    // Ngan kéo c?a t?
    glPushMatrix();
    glTranslatef(0.88, 0, baseZ + 0.1);
    glScalef(0.0001, 0.11, 0.18);
    drawCube1(0.8, 0.8, 0.8, 0.4, 0.4, 0.4);
    glPopMatrix();
      
    // Tay n?m t?
    glPushMatrix();
    glTranslatef(0.9, 0.15, baseZ + 0.35);
    glScalef(0.01, 0.02, 0.02);
    drawSphere(0.1, 0.1, 0.1, 0.05, 0.05, 0.05);
    glPopMatrix();

    // --- PH?N ÐI?N THO?I ÐÃ C?P NH?T ---
    float cabinetTopY = -0.1 + (0.2 * 3.0); // Tính t?a d? m?t trên c?a t?: y = 0.5
    
    // 1. V? thân di?n tho?i màu den (nhu cu)
    glPushMatrix();
    glTranslatef(0.6, cabinetTopY, baseZ + 0.3); // T?a d? Z du?c c?p nh?t theo baseZ m?i
    glScalef(0.03, 0.002, 0.06);
    drawCube1(0.1, 0.1, 0.1, 0.05, 0.05, 0.05);
    glPopMatrix();

    // 2. PH?N M?I: V? màn hình trong su?t lên trên
    // B?t ch? d? blending d? t?o hi?u ?ng trong su?t
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glPushMatrix();
    // D?ch màn hình lên trên thân máy m?t chút (tang Y) và vào gi?a d? t?o vi?n
    glTranslatef(0.605, cabinetTopY + 0.005, baseZ + 0.305); 
    glScalef(0.025, 0.001, 0.05); // Kích thu?c màn hình nh? hon thân máy m?t chút
    
    // V? kh?i h?p v?i màu xanh nh?t và d? trong su?t alpha = 0.4
    drawCube1(0.7, 0.8, 0.9, 0.35, 0.4, 0.45, 50, 0.4);
    glPopMatrix();

    // T?t ch? d? blending d? không ?nh hu?ng d?n các d?i tu?ng khác
    glDisable(GL_BLEND);
}


void lamp()
{
    //lamp base - Ð? dèn màu den
    glPushMatrix();
    glTranslatef(.6,0.5,8.95);
    glScalef(0.07, 0.02, 0.07);
    drawCube1(0.1,0.1,0.1,  0.05,0.05,0.05);
    glPopMatrix();
    
    //lamp stand - Thân dèn màu kim lo?i vàng d?ng
    glPushMatrix();
    glTranslatef(.7,0.35,9.05);
    glScalef(0.01, 0.2, 0.01);
    drawCube1(0.8,0.7,0.2,  0.4,0.35,0.1);
    glPopMatrix();
        
    //lamp shade - Ch?p dèn màu tr?ng ngà
    glPushMatrix();
    glTranslatef(.6,0.9,8.9);
    glScalef(0.08, 0.09, 0.08);
    drawTrapezoid(0.9, 0.9, 0.85,  0.45,0.45,0.42);
    glPopMatrix();
}

// ====================================================================
// S?A L?I: Hàm v? Poster "S.A.G" du?c vi?t l?i hoàn toàn, d?o ngu?c Z
// ====================================================================
void drawSAGPoster()
{
    // Màu xanh lá cho ch?
    GLfloat green_d[] = {0.1, 0.6, 0.2};
    GLfloat green_a[] = {0.05, 0.3, 0.1};

    // N?N Ð?
    glPushMatrix();
    glTranslatef(-1.0, 1.4, 4.6);
    glScalef(0.001, .65, .8);
    drawCube1(0.8, 0.0, 0.0, 0.4, 0.0, 0.0, 10);
    glPopMatrix();

    // S.A.G du?c v? theo th? t? Z gi?m d?n d? hi?n th? dúng
    
    // CH? S (Z l?n nh?t, ? xa nh?t, hi?n bên trái)
    // top bar
    glPushMatrix();
    glTranslatef(-0.99, 2.5, 6.0);
    glScalef(0.001, 0.03, 0.15);
    drawCube1(green_d[0], green_d[1], green_d[2], green_a[0], green_a[1], green_a[2]);
    glPopMatrix();
    // top-left vertical
    glPushMatrix();
    glTranslatef(-0.99, 2.3, 6.0);
    glScalef(0.001, 0.08, 0.03);
    drawCube1(green_d[0], green_d[1], green_d[2], green_a[0], green_a[1], green_a[2]);
    glPopMatrix();
    // middle bar
    glPushMatrix();
    glTranslatef(-0.99, 2.1, 6.0);
    glScalef(0.001, 0.03, 0.15);
    drawCube1(green_d[0], green_d[1], green_d[2], green_a[0], green_a[1], green_a[2]);
    glPopMatrix();
    // bottom-right vertical
    glPushMatrix();
    glTranslatef(-0.99, 1.9, 6.42);
    glScalef(0.001, 0.08, 0.03);
    drawCube1(green_d[0], green_d[1], green_d[2], green_a[0], green_a[1], green_a[2]);
    glPopMatrix();
     // bottom bar
    glPushMatrix();
    glTranslatef(-0.99, 1.8, 6.0);
    glScalef(0.001, 0.03, 0.15);
    drawCube1(green_d[0], green_d[1], green_d[2], green_a[0], green_a[1], green_a[2]);
    glPopMatrix();

    // D?U CH?M 1
    glPushMatrix();
    glTranslatef(-0.99, 1.8, 5.88);
    glScalef(0.001, 0.03, 0.03);
    drawCube1(green_d[0], green_d[1], green_d[2], green_a[0], green_a[1], green_a[2]);
    glPopMatrix();

    // CH? A
    // left leg
    glPushMatrix();
    glTranslatef(-0.99, 1.8, 5.5);
    glScalef(0.001, 0.26, 0.03);
    drawCube1(green_d[0], green_d[1], green_d[2], green_a[0], green_a[1], green_a[2]);
    glPopMatrix();
     // right leg
    glPushMatrix();
    glTranslatef(-0.99, 1.8, 5.75);
    glScalef(0.001, 0.26, 0.03);
    drawCube1(green_d[0], green_d[1], green_d[2], green_a[0], green_a[1], green_a[2]);
    glPopMatrix();
    // top bar
    glPushMatrix();
    glTranslatef(-0.99, 2.5, 5.5);
    glScalef(0.001, 0.03, 0.09);
    drawCube1(green_d[0], green_d[1], green_d[2], green_a[0], green_a[1], green_a[2]);
    glPopMatrix();
    // middle bar
    glPushMatrix();
    glTranslatef(-0.99, 2.15, 5.5);
    glScalef(0.001, 0.03, 0.09);
    drawCube1(green_d[0], green_d[1], green_d[2], green_a[0], green_a[1], green_a[2]);
    glPopMatrix();
    
    // D?U CH?M 2
    glPushMatrix();
    glTranslatef(-0.99, 1.8, 5.35);
    glScalef(0.001, 0.03, 0.03);
    drawCube1(green_d[0], green_d[1], green_d[2], green_a[0], green_a[1], green_a[2]);
    glPopMatrix();
    
    // CH? G (Z nh? nh?t, ? g?n nh?t, hi?n bên ph?i)
    // top bar
    glPushMatrix();
    glTranslatef(-0.99, 2.5, 4.8);
    glScalef(0.001, 0.03, 0.15);
    drawCube1(green_d[0], green_d[1], green_d[2], green_a[0], green_a[1], green_a[2]);
    glPopMatrix();
    // left vertical
    glPushMatrix();
    glTranslatef(-0.99, 1.8, 4.8);
    glScalef(0.001, 0.26, 0.03);
    drawCube1(green_d[0], green_d[1], green_d[2], green_a[0], green_a[1], green_a[2]);
    glPopMatrix();
    // bottom bar
    glPushMatrix();
    glTranslatef(-0.99, 1.8, 4.8);
    glScalef(0.001, 0.03, 0.15);
    drawCube1(green_d[0], green_d[1], green_d[2], green_a[0], green_a[1], green_a[2]);
    glPopMatrix();
    // right vertical
    glPushMatrix();
    glTranslatef(-0.99, 1.8, 5.22);
    glScalef(0.001, 0.12, 0.03);
    drawCube1(green_d[0], green_d[1], green_d[2], green_a[0], green_a[1], green_a[2]);
    glPopMatrix();
    // middle-right bar
    glPushMatrix();
    glTranslatef(-0.99, 2.1, 5.0);
    glScalef(0.001, 0.03, 0.08);
    drawCube1(green_d[0], green_d[1], green_d[2], green_a[0], green_a[1], green_a[2]);
    glPopMatrix();
}


void wardrobe()
{
    // Màu nâu d?m cho thân t?
    GLfloat brown_d[] = {0.5, 0.35, 0.2};
    GLfloat brown_a[] = {0.25, 0.17, 0.1};

    // wardrobe - Thân t?
    glPushMatrix();
    glTranslatef(0, 0, 4);
    glScalef(0.12, 0.6, 0.4);
    drawCube1(brown_d[0], brown_d[1], brown_d[2], brown_a[0], brown_a[1], brown_a[2]);
    glPopMatrix();
    
    // Các m?t ngan kéo v?n gi? màu g? s?i sáng cu d? t?o tuong ph?n
    
    // wardrobe's 1st drawer
    glPushMatrix();
    glTranslatef(0.36, 1.4, 4.05);
    glScalef(0.0001, 0.11, 0.38);
    drawCube1(0.8, 0.7, 0.55, 0.4, 0.35, 0.27);
    glPopMatrix();
    
    // wardrobe's 2nd drawer
    glPushMatrix();
    glTranslatef(0.36, 1, 4.05);
    glScalef(0.0001, 0.11, 0.38);
    drawCube1(0.8, 0.7, 0.55, 0.4, 0.35, 0.27);
    glPopMatrix();
    
    // wardrobe's 3rd drawer
    glPushMatrix();
    glTranslatef(0.36, 0.6, 4.05);
    glScalef(0.0001, 0.11, 0.38);
    drawCube1(0.8, 0.7, 0.55, 0.4, 0.35, 0.27);
    glPopMatrix();

    // wardrobe's 4th drawer
    glPushMatrix();
    glTranslatef(0.36, 0.2, 4.05);
    glScalef(0.0001, 0.11, 0.38);
    drawCube1(0.8, 0.7, 0.55, 0.4, 0.35, 0.27);
    glPopMatrix();
    
    // Các tay n?m ngan kéo (màu den)
    // wardrobe's 1st drawer handle
    glPushMatrix();
    glTranslatef(0.37, 1.5, 4.3);
    glScalef(0.01, 0.03, 0.2);
    drawCube1(0.1, 0.1, 0.1, 0.05, 0.05, 0.05);
    glPopMatrix();
    
    // wardrobe's 2nd drawer handle
    glPushMatrix();
    glTranslatef(0.37, 1.1, 4.3);
    glScalef(0.01, 0.03, 0.2);
    drawCube1(0.1, 0.1, 0.1, 0.05, 0.05, 0.05);
    glPopMatrix();
    
    // wardrobe's 3rd drawer handle
    glPushMatrix();
    glTranslatef(0.37, 0.7, 4.3);
    glScalef(0.01, 0.03, 0.2);
    drawCube1(0.1, 0.1, 0.1, 0.05, 0.05, 0.05);
    glPopMatrix();
    
    // wardrobe's 4th drawer handle
    glPushMatrix();
    glTranslatef(0.37, 0.3, 4.3);
    glScalef(0.01, 0.03, 0.2);
    drawCube1(0.1, 0.1, 0.1, 0.05, 0.05, 0.05);
    glPopMatrix();
}

void dressingTable()
{
    float baseZ = 1.5f;

    // Bàn trang di?m
    glPushMatrix();
    glTranslatef(5.9, 0, baseZ); // Thay d?i t?a d? Z ? dây
    glScalef(0.2, 0.2, 0.2);
    drawCube1(0.8, 0.7, 0.55,  0.4, 0.35, 0.27);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(7, 0, baseZ);
    glScalef(0.2, 0.2, 0.2);
    drawCube1(0.8, 0.7, 0.55,  0.4, 0.35, 0.27);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(5.9, 0.6, baseZ);
    glScalef(0.57, 0.1, 0.2);
    drawCube1(0.8, 0.7, 0.55,  0.4, 0.35, 0.27);
    glPopMatrix();
        
    float frontZ = baseZ + 0.6; // M?t tru?c c?a bàn (0.6 + 0.2*3)

    glPushMatrix();
    glTranslatef(5.9, 0.6, frontZ);
    glScalef(0.57, 0.01, 0.0001);
    drawCube1(0.1,0.1,0.1,  0.05,0.05,0.05);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(5.9, 0.9, frontZ);
    glScalef(0.57, 0.01, 0.0001);
    drawCube1(0.1,0.1,0.1,  0.05,0.05,0.05);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(6.5, 0.75, frontZ);
    glScalef(0.16, 0.02, 0.0001);
    drawCube1(0.1,0.1,0.1,  0.05,0.05,0.05);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(6.4, 0.1, frontZ);
    glScalef(0.02, 0.13, 0.0001);
    drawCube1(0.1,0.1,0.1,  0.05,0.05,0.05);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(7.1, 0.1, frontZ);
    glScalef(0.02, 0.13, 0.0001);
    drawCube1(0.1,0.1,0.1,  0.05,0.05,0.05);
    glPopMatrix();
        
    // C?m guong (d?t ? Z g?n tu?ng hon m?t chút)
    float mirrorBaseZ = baseZ + 0.1f;

    glPushMatrix();
    glTranslatef(6.2, 0.9, mirrorBaseZ);
    glScalef(0.36, 0.5, 0.0001);
    drawCube1(0.8, 0.9, 0.95,  0.4,0.45,0.47, 10);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(5.92, 0.9, mirrorBaseZ);
    glScalef(0.1, 0.48, 0.0001);
    drawCube1(0.8, 0.9, 0.95,  0.4,0.45,0.47, 10);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(5.92, 0.9, mirrorBaseZ + 0.01);
    glScalef(0.019, 0.48, 0.0001);
    drawCube1(0.1,0.1,0.1,  0.05,0.05,0.05);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(6.17, 0.9, mirrorBaseZ + 0.01);
    glScalef(0.019, 0.48, 0.0001);
    drawCube1(0.1,0.1,0.1,  0.05,0.05,0.05);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(5.92, 0.9, mirrorBaseZ + 0.01);
    glScalef(0.55, 0.019, 0.0001);
    drawCube1(0.1,0.1,0.1,  0.05,0.05,0.05);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(5.92, 2.3, mirrorBaseZ + 0.01);
    glScalef(0.1, 0.019, 0.0001);
    drawCube1(0.1,0.1,0.1,  0.05,0.05,0.05);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(7.25, 0.9, mirrorBaseZ);
    glScalef(0.1, 0.48, 0.0001);
    drawCube1(0.8, 0.9, 0.95,  0.4,0.45,0.47, 10);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(7.25, 2.3, mirrorBaseZ + 0.01);
    glScalef(0.1, 0.019, 0.0001);
    drawCube1(0.1,0.1,0.1,  0.05,0.05,0.05);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(7.25, 0.9, mirrorBaseZ + 0.01);
    glScalef(0.019, 0.48, 0.0001);
    drawCube1(0.1,0.1,0.1,  0.05,0.05,0.05);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(7.5, 0.9, mirrorBaseZ + 0.01);
    glScalef(0.019, 0.48, 0.0001);
    drawCube1(0.1,0.1,0.1,  0.05,0.05,0.05);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(6.2, 2.4, mirrorBaseZ);
    glScalef(0.18, 0.18, 1);
    //polygon(0.8, 0.9, 0.95,  0.4,0.45,0.47, 10);
    glPopMatrix();
        
    glPushMatrix();
    glTranslatef(6.2, 2.4, mirrorBaseZ + 0.01);
    glScalef(.18, .18, 1);
    //polygonLine(0.1,0.1,0.1,  0.05,0.05,0.05, 50);
    glPopMatrix();
}

void wallshelf()
{
    // T?a d? g?c c?a k? sách
    float baseX = 0.8f;
    float baseY = 1.8f;
    float baseZ = 0.6f; // THAY Ð?I: Di chuy?n k? sách sát vào tu?ng (z=0.5)
    float shelf_width = 1.8f;
    float shelf_bar_thickness = 0.15f;

    // Màu g? c?a k?
    float wood_d[] = {0.7, 0.5, 0.3};
    float wood_a[] = {0.35, 0.25, 0.15};

    // V? KHUNG K? SÁCH
    glPushMatrix();
    glTranslatef(baseX, baseY, baseZ);

    // Thanh d?c bên trái
    glPushMatrix();
    glScalef(0.05, 0.7, 0.2);
    drawCube1(wood_d[0], wood_d[1], wood_d[2], wood_a[0], wood_a[1], wood_a[2]);
    glPopMatrix();

    // Thanh d?c bên ph?i
    glPushMatrix();
    glTranslatef(shelf_width - shelf_bar_thickness, 0, 0);
    glScalef(0.05, 0.7, 0.2);
    drawCube1(wood_d[0], wood_d[1], wood_d[2], wood_a[0], wood_a[1], wood_a[2]);
    glPopMatrix();

    // T?m ván t?ng 1 (du?i cùng)
    glPushMatrix();
    glTranslatef(shelf_bar_thickness, 0.0, 0);
    glScalef(0.5, 0.02, 0.2);
    drawCube1(wood_d[0], wood_d[1], wood_d[2], wood_a[0], wood_a[1], wood_a[2]);
    glPopMatrix();

    // T?m ván t?ng 2
    glPushMatrix();
    glTranslatef(shelf_bar_thickness, 0.6, 0);
    glScalef(0.5, 0.02, 0.2);
    drawCube1(wood_d[0], wood_d[1], wood_d[2], wood_a[0], wood_a[1], wood_a[2]);
    glPopMatrix();

    // T?m ván t?ng 3
    glPushMatrix();
    glTranslatef(shelf_bar_thickness, 1.2, 0);
    glScalef(0.5, 0.02, 0.2);
    drawCube1(wood_d[0], wood_d[1], wood_d[2], wood_a[0], wood_a[1], wood_a[2]);
    glPopMatrix();

    // T?m ván t?ng 4 (trên cùng)
    glPushMatrix();
    glTranslatef(shelf_bar_thickness, 1.8, 0);
    glScalef(0.5, 0.02, 0.2);
    drawCube1(wood_d[0], wood_d[1], wood_d[2], wood_a[0], wood_a[1], wood_a[2]);
    glPopMatrix();

    glPopMatrix();


    // V? CÁC V?T PH?M TRANG TRÍ TRÊN K?
    
    // T?ng 1: Kh?i l?p phuong màu d?
    glPushMatrix();
    glTranslatef(baseX + 0.8, baseY + 0.06, baseZ + 0.2);
    glScalef(0.1, 0.1, 0.1);
    drawCube1(0.8, 0.1, 0.1, 0.4, 0.05, 0.05);
    glPopMatrix();

    // T?ng 2: Kh?i c?u màu xanh duong
    glPushMatrix();
    glTranslatef(baseX + 0.9, baseY + 0.78, baseZ + 0.3);
    glScalef(0.06, 0.06, 0.06);
    drawSphere(0.2, 0.2, 0.9, 0.1, 0.1, 0.45);
    glPopMatrix();
    
    // T?ng 3: Hình chóp màu vàng
    glPushMatrix();
    glTranslatef(baseX + 0.7, baseY + 1.26, baseZ + 0.1);
    glScalef(0.15, 0.12, 0.15);
    drawpyramid(0.9, 0.8, 0.2, 0.45, 0.4, 0.1, 50);
    glPopMatrix();

    // T?ng 4: Hình thang (ch?u cây) màu xanh lá
    glPushMatrix();
    glTranslatef(baseX + 0.8, baseY + 1.86, baseZ);
    glScalef(0.1, 0.1, 0.2);
    drawTrapezoid(0.2, 0.7, 0.2, 0.1, 0.35, 0.1);
    glPopMatrix();
}

void Clock()
{
    //Clock ************************************************************
        
        //clock body - Thân d?ng h? màu xám den
        glPushMatrix();
        glTranslatef(-0.9,1.8,7.87);
        glScalef(0.08, 0.25, 0.1);
        drawCube1(0.2,0.2,0.2,  0.1,0.1,0.1,  50);
        glPopMatrix();
        
        //clock body white - M?t d?ng h? màu tr?ng
        glPushMatrix();
        glTranslatef(-0.83,1.9,7.9);
        glScalef(0.06, 0.2, 0.08);
        drawCube1(0.95,0.95,0.95,  0.95,0.95,0.95);
        glPopMatrix();
        
        //clock hour handle - Kim d?ng h? màu den
        glPushMatrix();
        glTranslatef(-0.65,2.18,8.01);
        glRotatef(45, 1,0,0);
        glScalef(0.0001, 0.01, 0.04);
        drawCube1(0,0,0,  0,0,0);
        glPopMatrix();
        
       //clock minute handle
        glPushMatrix();
        glTranslatef(-0.65,2.18,8.01);
        glRotatef(90, 1,0,0);
        glScalef(0.0001, 0.012, 0.08);
        drawCube1(0,0,0,  0,0,0);
        glPopMatrix();
        
        //clock pendulum stick - Con l?c màu kim lo?i b?c
        glPushMatrix();
        glTranslatef(-0.7,2,8.1);
        glRotatef(theta, 1,0,0);
        glScalef(0.0001, 0.2, 0.03);
        drawCube1(0.7,0.7,0.7,  0.35,0.35,0.35);
        glPopMatrix();
        
        //clock pendulum ball
        glPushMatrix();
        glTranslatef(-0.72,1.42,z);
        glScalef(0.035, 0.035, 0.035);
        drawSphere(0.7,0.7,0.7, 0.35,0.35,0.35, 10);
        glPopMatrix();
        
        //clock top pyramid
        glPushMatrix();
        glTranslatef(-0.9,2.5,7.81);
        glScalef(0.16, 0.1, 0.2);
        drawpyramid(0.2,0.2,0.2,  0.1,0.1,0,  50);
        glPopMatrix();
}

void window()
{
    // --- KHUNG C?A S? CHÍNH (Bao quanh c? 2 cánh) ---
    // Khung d?c bên trái
    glPushMatrix();
    glTranslatef(-0.9, 1, 8.9);
    glScalef(0.04, 0.6, 0.0001);
    drawCube1(0.3, 0.3, 0.3, 0.15, 0.15, 0.15);
    glPopMatrix();
    
    // Khung d?c bên ph?i
    glPushMatrix();
    glTranslatef(-0.9, 1, 10.7); // Tang Z d? m? r?ng khung
    glScalef(0.04, 0.6, 0.0001);
    drawCube1(0.3, 0.3, 0.3, 0.15, 0.15, 0.15);
    glPopMatrix();
        
    // Khung ngang trên
    glPushMatrix();
    glTranslatef(-0.7, 2.7, 8.9);
    glScalef(0.0001, 0.05, 0.7); // Kéo dài thanh ngang
    drawCube1(0.3, 0.3, 0.3, 0.15, 0.15, 0.15);
    glPopMatrix();
        
    // Khung ngang du?i
    glPushMatrix();
    glTranslatef(-0.8, 1.02, 8.9);
    glScalef(0.0001, 0.02, 0.7); // Kéo dài thanh ngang
    drawCube1(0.3, 0.3, 0.3, 0.15, 0.15, 0.15);
    glPopMatrix();

    // Thanh d?c chia dôi ? gi?a
    glPushMatrix();
    glTranslatef(-0.87, 1.0, 9.8);
    glScalef(0.0001, 0.6, 0.02);
    drawCube1(0.1, 0.1, 0.1, 0.05, 0.05, 0.05, 5);
    glPopMatrix();

    // --- CÁNH C?A S? BÊN TRÁI ---
    // Kính trong su?t
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glPushMatrix();
    glTranslatef(-0.9, 1, 8.9);
    glScalef(0.0001, .6, .3);
    drawCube1(0.7, 0.8, 0.9, 0.35, 0.4, 0.45, 50, 0.3);
    glPopMatrix();
    glDisable(GL_BLEND);

    // Thanh ngang c?a cánh trái
    glPushMatrix();
    glTranslatef(-0.87, 1.8, 8.9);
    glScalef(0.0001, 0.02, 0.3);
    drawCube1(0.1, 0.1, 0.1, 0.05, 0.05, 0.05, 5);
    glPopMatrix();

    // --- CÁNH C?A S? BÊN PH?I ---
    // Kính trong su?t
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glPushMatrix();
    glTranslatef(-0.9, 1, 9.8); // D?ch sang ph?i
    glScalef(0.0001, .6, .3);
    drawCube1(0.7, 0.8, 0.9, 0.35, 0.4, 0.45, 50, 0.3);
    glPopMatrix();
    glDisable(GL_BLEND);

    // Thanh ngang c?a cánh ph?i
    glPushMatrix();
    glTranslatef(-0.87, 1.8, 9.8); // D?ch sang ph?i
    glScalef(0.0001, 0.02, 0.3);
    drawCube1(0.1, 0.1, 0.1, 0.05, 0.05, 0.05, 5);
    glPopMatrix();
}


void drawTableWithItems()
{
    // Bàn vuông
    glPushMatrix();
    
    // M?t bàn (màu xám d?m). Kích thu?c 1.5 x 1.5, cao 0.09
    glPushMatrix();
    glTranslatef(4.5, 0.8, 9.5);
    glScalef(0.5, 0.03, 0.5);
    drawCube1(0.2, 0.2, 0.2, 0.1, 0.1, 0.1);
    glPopMatrix();

    // S?a l?i v? trí 4 chân bàn cho chính xác
    // Kích thu?c chân bàn là 0.09 x 0.81 x 0.09
    
    // Chân bàn 1 (Sau, trái)
    glPushMatrix();
    glTranslatef(4.5, 0.0, 9.5);
    glScalef(0.03, 0.27, 0.03);
    drawCube1(0.2, 0.2, 0.2, 0.1, 0.1, 0.1);
    glPopMatrix();

    // Chân bàn 2 (Sau, ph?i)
    glPushMatrix();
    glTranslatef(5.91, 0.0, 9.5); // 4.5(start) + 1.5(width) - 0.09(leg_width) = 5.91
    glScalef(0.03, 0.27, 0.03);
    drawCube1(0.2, 0.2, 0.2, 0.1, 0.1, 0.1);
    glPopMatrix();

    // Chân bàn 3 (Tru?c, trái)
    glPushMatrix();
    glTranslatef(4.5, 0.0, 10.91); // 9.5(start) + 1.5(depth) - 0.09(leg_depth) = 10.91
    glScalef(0.03, 0.27, 0.03);
    drawCube1(0.2, 0.2, 0.2, 0.1, 0.1, 0.1);
    glPopMatrix();

    // Chân bàn 4 (Tru?c, ph?i)
    glPushMatrix();
    glTranslatef(5.91, 0.0, 10.91);
    glScalef(0.03, 0.27, 0.03);
    drawCube1(0.2, 0.2, 0.2, 0.1, 0.1, 0.1);
    glPopMatrix();
    
    glPopMatrix();

    // Các v?t th? trên bàn
    // T?a d? Y c?a m?t bàn là 0.8 + 0.09 = 0.89

    // Cu?n sách màu vàng
    glPushMatrix();
    glTranslatef(4.7, 0.89, 9.8);
    glScalef(0.2, 0.02, 0.3); // Kích thu?c sách
    drawCube1(0.9, 0.8, 0.2, 0.45, 0.4, 0.1); // Màu vàng
    glPopMatrix();

    // Chai nu?c màu xanh
    glPushMatrix();
    glTranslatef(5.5, 0.89, 10.2);
    glScalef(0.04, 0.1, 0.04); // Kích thu?c chai
    drawCube1(0.2, 0.5, 0.8, 0.1, 0.25, 0.4); // Màu xanh lam
    glPopMatrix();
}

//====================================================================
// HÀM ÐÃ S?A: V? qu?t tr?n v?i cánh nh? hon và g?n tâm hon
//====================================================================
void drawCeilingFan()
{
    // Màu kim lo?i cho qu?t
    GLfloat metal_d[] = {0.6, 0.6, 0.6};
    GLfloat metal_a[] = {0.3, 0.3, 0.3};

    glPushMatrix();
    // Di chuy?n toàn b? qu?t d?n v? trí trung tâm trên tr?n nhà
    glTranslatef(3.0, 4.8, 8.0);

    // Tr?c n?i v?i tr?n nhà
    glPushMatrix();
    glScalef(0.02, 0.1, 0.02);
    drawCube1(metal_d[0], metal_d[1], metal_d[2], metal_a[0], metal_a[1], metal_a[2]);
    glPopMatrix();

    // Ð?ng co trung tâm (hình c?u)
    glPushMatrix();
    glTranslatef(0, -0.3, 0);
    glScalef(0.08, 0.08, 0.08);
    drawSphere(metal_d[0], metal_d[1], metal_d[2], metal_a[0], metal_a[1], metal_a[2]);
    glPopMatrix();

    // --- Ph?n cánh qu?t s? xoay ---
    glPushMatrix();
    glTranslatef(0, -0.3, 0); // Di chuy?n v? tâm d?ng co
    glRotatef(fan_rotation, 0, 1, 0); // Áp d?ng phép xoay quanh tr?c Y

    // Màu cho cánh qu?t
    GLfloat blade_d[] = {0.8, 0.7, 0.55};
    GLfloat blade_a[] = {0.4, 0.35, 0.27};

    // Cánh 1
    glPushMatrix();
    // S?A Ð?I: Gi?m kho?ng cách t? tâm (t? 0.8 xu?ng 0.4)
    glTranslatef(0.4, 0, 0); 
    glRotatef(5, 0, 0, 1); 
    // S?A Ð?I: Gi?m chi?u dài cánh qu?t (scale X t? 0.5 xu?ng 0.3)
    glScalef(0.3, 0.01, 0.1); 
    drawCube1(blade_d[0], blade_d[1], blade_d[2], blade_a[0], blade_a[1], blade_a[2]);
    glPopMatrix();

    // Cánh 2 (xoay 90 d? t? cánh 1)
    glPushMatrix();
    glRotatef(90, 0, 1, 0);
    glTranslatef(0.4, 0, 0); // Áp d?ng thay d?i
    glRotatef(5, 0, 0, 1);
    glScalef(0.3, 0.01, 0.1); // Áp d?ng thay d?i
    drawCube1(blade_d[0], blade_d[1], blade_d[2], blade_a[0], blade_a[1], blade_a[2]);
    glPopMatrix();

    // Cánh 3 (xoay 180 d?)
    glPushMatrix();
    glRotatef(180, 0, 1, 0);
    glTranslatef(0.4, 0, 0); // Áp d?ng thay d?i
    glRotatef(5, 0, 0, 1);
    glScalef(0.3, 0.01, 0.1); // Áp d?ng thay d?i
    drawCube1(blade_d[0], blade_d[1], blade_d[2], blade_a[0], blade_a[1], blade_a[2]);
    glPopMatrix();

    // Cánh 4 (xoay 270 d?)
    glPushMatrix();
    glRotatef(270, 0, 1, 0);
    glTranslatef(0.4, 0, 0); // Áp d?ng thay d?i
    glRotatef(5, 0, 0, 1);
    glScalef(0.3, 0.01, 0.1); // Áp d?ng thay d?i
    drawCube1(blade_d[0], blade_d[1], blade_d[2], blade_a[0], blade_a[1], blade_a[2]);
    glPopMatrix();

    glPopMatrix(); // K?t thúc ph?n xoay

    glPopMatrix(); // K?t thúc toàn b? qu?t
}


void lightBulb1()
{
    GLfloat no_mat[] = { 0.0, 0.0, 0.0, 1.0 };
    GLfloat mat_ambient[] = { 0.7, 0.7, 0.7, 1.0 };
    GLfloat mat_ambient_color[] = { 0.8, 0.8, 0.2, 1.0 };
    // Thay d?i màu s?c v?t li?u c?a bóng dèn khi t?t sang màu tr?ng d?c
    GLfloat mat_diffuse[] = { 0.9, 0.9, 0.9, 1.0 };
    GLfloat mat_specular[] = { 1.0, 1.0, 1.0, 1.0 };
    GLfloat high_shininess[] = { 100.0 };
    // Thay d?i màu s?c phát sáng sang tr?ng tinh
    GLfloat mat_emission[] = {1.0, 1.0, 1.0, 0.0};
    
    glPushMatrix();
    glTranslatef (5, 5, 8);
    glScalef(0.2, 0.2, 0.2);
    glMaterialfv(GL_FRONT, GL_AMBIENT, no_mat);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, no_mat);
    glMaterialfv(GL_FRONT, GL_SHININESS, high_shininess);
    
    if(switchOne == true){
        glMaterialfv(GL_FRONT, GL_EMISSION, mat_emission);
    }else{
        glMaterialfv(GL_FRONT, GL_EMISSION, no_mat);
    }
    
    glutSolidSphere(1.0, 16, 16);
    glPopMatrix();
}

void lightBulb2()
{
    GLfloat no_mat[] = { 0.0, 0.0, 0.0, 1.0 };
    GLfloat mat_ambient[] = { 0.7, 0.7, 0.7, 1.0 };
    GLfloat mat_ambient_color[] = { 0.8, 0.8, 0.2, 1.0 };
    // Thay d?i màu s?c v?t li?u c?a bóng dèn khi t?t sang màu tr?ng d?c
    GLfloat mat_diffuse[] = { 0.9, 0.9, 0.9, 1.0 };
    GLfloat high_shininess[] = { 100.0 };
    // Thay d?i màu s?c phát sáng sang tr?ng tinh
    GLfloat mat_emission[] = {1.0, 1.0, 1.0, 1.0};
    
    glPushMatrix();
    glTranslatef (0,5,8);
    glScalef(0.2, 0.2, 0.2);
    glMaterialfv(GL_FRONT, GL_AMBIENT, no_mat);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, no_mat);
    glMaterialfv(GL_FRONT, GL_SHININESS, high_shininess);
    if(switchTwo == true){
        glMaterialfv(GL_FRONT, GL_EMISSION, mat_emission);
    }else{
        glMaterialfv(GL_FRONT, GL_EMISSION, no_mat);
    }
    glutSolidSphere(1.0, 16, 16);
    glPopMatrix();
}

void lightBulb3()
{
    GLfloat no_mat[] = { 0.0, 0.0, 0.0, 1.0 };
    GLfloat mat_ambient[] = { 0.7, 0.7, 0.7, 1.0 };
    GLfloat mat_ambient_color[] = { 0.8, 0.8, 0.2, 1.0 };
    GLfloat mat_diffuse[] = { 1.000, 0.843, 0.000, 1.0 };
    GLfloat high_shininess[] = { 100.0 };
    GLfloat mat_emission[] = {1,1,1, 1.0};
    
    glPushMatrix();
    glTranslatef (0.7, 1.5, 9.0);
    glScalef(0.2, 0.2, 0.2);
    glMaterialfv(GL_FRONT, GL_AMBIENT, no_mat);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, no_mat);
    glMaterialfv(GL_FRONT, GL_SHININESS, high_shininess);
    if(switchLamp == true){
        glMaterialfv(GL_FRONT, GL_EMISSION, mat_emission);
    }else{
        glMaterialfv(GL_FRONT, GL_EMISSION, no_mat);
    }
    glutSolidSphere(1.0, 16, 16);
    glPopMatrix();
}


void lightOne()
{
    glPushMatrix();
    GLfloat no_light[] = { 0.0, 0.0, 0.0, 1.0 };
    // Thay d?i màu s?c ánh sáng sang tr?ng và gi?m cu?ng d? ambient
    GLfloat light_ambient[]  = {0.3, 0.3, 0.3, 1.0};
    GLfloat light_diffuse[]  = { 1.0, 1.0, 1.0, 1.0 };
    GLfloat light_specular[] = { 1.0, 1.0, 1.0, 1.0 };
    GLfloat light_position[] = { 5.0, 5.0, 8.0, 1.0 };
    
    if(amb1 == true){glLightfv( GL_LIGHT0, GL_AMBIENT, light_ambient);}
    else{glLightfv( GL_LIGHT0, GL_AMBIENT, no_light);}
    
    if(diff1 == true){glLightfv( GL_LIGHT0, GL_DIFFUSE, light_diffuse);}
    else{glLightfv( GL_LIGHT0, GL_DIFFUSE, no_light);}
    
    if(spec1 == true){glLightfv( GL_LIGHT0, GL_SPECULAR, light_specular);}
    else{glLightfv( GL_LIGHT0, GL_SPECULAR, no_light);}
   
    glLightfv( GL_LIGHT0, GL_POSITION, light_position);
    glPopMatrix();
}

void lightTwo()
{
    glPushMatrix();
    GLfloat no_light[] = { 0.0, 0.0, 0.0, 1.0 };
    // Thay d?i màu s?c ánh sáng sang tr?ng và gi?m cu?ng d? ambient
    GLfloat light_ambient[]  = {0.3, 0.3, 0.3, 1.0};
    GLfloat light_diffuse[]  = { 1.0, 1.0, 1.0, 1.0 };
    GLfloat light_specular[] = { 1.0, 1.0, 1.0, 1.0 };
    GLfloat light_position[] = { 0.0, 5.0, 8.0, 1.0 };
    
    if(amb2 == true){glLightfv( GL_LIGHT1, GL_AMBIENT, light_ambient);}
    else{glLightfv( GL_LIGHT1, GL_AMBIENT, no_light);}
    
    if(diff2 == true){glLightfv( GL_LIGHT1, GL_DIFFUSE, light_diffuse);}
    else{glLightfv( GL_LIGHT1, GL_DIFFUSE, no_light);}
    
    if(spec2 == true){glLightfv( GL_LIGHT1, GL_SPECULAR, light_specular);}
    else{glLightfv( GL_LIGHT1, GL_SPECULAR, no_light);}
    
    glLightfv( GL_LIGHT1, GL_POSITION, light_position);
    glPopMatrix();
}

void lampLight()
{
    glPushMatrix();
    GLfloat no_light[] = { 0.0, 0.0, 0.0, 1.0 };
    // Thay d?i màu s?c ánh sáng dèn bàn sang tr?ng ?m và gi?m cu?ng d? ambient
    GLfloat light_ambient[]  = {0.4, 0.4, 0.3, 1.0};
    GLfloat light_diffuse[]  = { 1.0, 1.0, 0.8, 1.0 };
    GLfloat light_specular[] = { 1.0, 1.0, 1.0, 1.0 };
    GLfloat light_position[] = { 0.7, 1.5, 9.0, 1.0 };
    
    if(amb3 == true){glLightfv( GL_LIGHT2, GL_AMBIENT, light_ambient);}
    else{glLightfv( GL_LIGHT2, GL_AMBIENT, no_light);}
    
    if(diff3 == true){glLightfv( GL_LIGHT2, GL_DIFFUSE, light_diffuse);}
    else{glLightfv( GL_LIGHT2, GL_DIFFUSE, no_light);}
    
    if(spec3 == true){glLightfv( GL_LIGHT2, GL_SPECULAR, light_specular);}
    else{glLightfv( GL_LIGHT2, GL_SPECULAR, no_light);}

    glLightfv( GL_LIGHT2, GL_POSITION, light_position);
    GLfloat spot_direction[] = { 0.3, -1, -0.8 };
    glLightfv(GL_LIGHT2, GL_SPOT_DIRECTION, spot_direction);
    glLightf( GL_LIGHT2, GL_SPOT_CUTOFF, 35.0);
    glPopMatrix();
}


void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);

    glMatrixMode( GL_PROJECTION );
    glLoadIdentity();
    gluPerspective(60,1,1,100);

    glMatrixMode( GL_MODELVIEW );
    glLoadIdentity();
    
    // C?p nh?t gluLookAt v?i h? th?ng camera m?i
    dirX = cos(yaw * M_PI/180.0) * cos(pitch * M_PI/180.0);
    dirY = sin(pitch * M_PI/180.0);
    dirZ = sin(yaw * M_PI/180.0) * cos(pitch * M_PI/180.0);
    float norm = sqrt(dirX*dirX + dirY*dirY + dirZ*dirZ);
    dirX /= norm;
    dirY /= norm;
    dirZ /= norm;
    gluLookAt(eyeX, eyeY, eyeZ, eyeX + dirX, eyeY + dirY, eyeZ + dirZ, 0,1,0);
    
    glEnable(GL_LIGHTING);
    lightOne();
    lightTwo();
    lampLight();
    
    //---V? các d?i tu?ng trong phòng---
    room();
    bed();
    bedsideDrawer();
    lamp();
    drawSAGPoster();
    wallshelf();
    wardrobe();
    cupboard();
    dressingTable();
    Clock();
    window();
    drawTableWithItems();

    // G?I HÀM V? QU?T TR?N
    drawCeilingFan();

    //---V? các bóng dèn---
    lightBulb1();
    lightBulb2();
    //lightBulb3();
    glDisable(GL_LIGHTING);
    
    glFlush();
    glutSwapBuffers();
}

// ====================================================================
// S?A L?I & KHÔI PH?C: Hàm di?u khi?n bàn phím d?y d?
// ====================================================================
void myKeyboardFunc( unsigned char key, int x, int y )
{
    float moveSpeed = 0.5f;

    switch ( key )
    {
        // Ði?u khi?n di chuy?n
        case 'w':
            eyeX += dirX * moveSpeed;
            eyeZ += dirZ * moveSpeed;
            break;
        case 's':
            eyeX -= dirX * moveSpeed;
            eyeZ -= dirZ * moveSpeed;
            break;
        case 'a':
            // Di chuy?n sang trái (vuông góc v?i hu?ng nhìn)
            eyeX += dirZ * moveSpeed;
            eyeZ -= dirX * moveSpeed;
            break;
        case 'd':
             // Di chuy?n sang ph?i (vuông góc v?i hu?ng nhìn)
            eyeX -= dirZ * moveSpeed;
            eyeZ += dirX * moveSpeed;
            break;
        case 'e':
             eyeY += moveSpeed;
             break;
        case 'q':
             eyeY -= moveSpeed;
             break;

        // Ði?u khi?n B?T/T?T toàn b? dèn
        case '1':
            if(switchOne == false) { switchOne = true; amb1=true; diff1=true; spec1=true; glEnable( GL_LIGHT0); }
            else { switchOne = false; glDisable( GL_LIGHT0); }
            break;
        case '2':
            if(switchTwo == false) { switchTwo = true; amb2=true; diff2=true; spec2=true; glEnable( GL_LIGHT1); }
            else { switchTwo = false; glDisable( GL_LIGHT1); }
            break;
        case '3':
            if(switchLamp == false) { switchLamp = true; amb3=true; diff3=true; spec3=true; glEnable( GL_LIGHT2); }
            else { switchLamp = false; glDisable( GL_LIGHT2); }
            break;

        // Ði?u khi?n thành ph?n ánh sáng (khôi ph?c)
        case'4': //turn on/off ambient light 1
            if(amb1 == false) {amb1=true; break;}
            else{amb1=false; break;}
        case'5':
            if(diff1 == false) {diff1=true; break;}
            else{diff1=false; break;}
        case'6':
            if(spec1 == false) {spec1=true; break;}
            else{spec1=false; break;}
        case'7': //turn on/off ambient light 2
            if(amb2 == false) {amb2=true; break;}
            else{amb2=false; break;}
        case'8':
            if(diff2 == false) {diff2=true; break;}
            else{diff2=false; break;}
        case'9':
            if(spec2 == false) {spec2=true; break;}
            else{spec2=false; break;}
        
        // Ði?u khi?n thành ph?n dèn bàn (d?i phím d? không trùng)
        case'z': //turn on/off ambient lamp light
            if(amb3 == false) {amb3=true; break;}
            else{amb3=false; break;}
        case'x':
            if(diff3 == false) {diff3=true; break;}
            else{diff3=false; break;}
        case'c':
            if(spec3 == false) {spec3=true; break;}
            else{spec3=false; break;}

        case 27:    // Phím Escape d? thoát
            exit(1);
    }
    glutPostRedisplay();
}


void mouseCallback(int x, int y) {
    if (firstMouse) {
        lastX = x;
        lastY = y;
        firstMouse = false;
        return;
    }

    float xoffset = x - lastX;
    float yoffset = lastY - y;
    lastX = x;
    lastY = y;

    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    // Gi?i h?n góc nhìn d?c d? tránh camera b? l?t
    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    glutPostRedisplay();
}


void animate(int);

void fullScreen(int w, int h)
{
    if (h == 0)
        h = 1;
    float ratio = (GLfloat)w / (GLfloat)h;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glViewport(0, 0, w, h);
    gluPerspective(60, ratio, 1, 500);
    glMatrixMode(GL_MODELVIEW);
}

void init()
{
    glShadeModel(GL_SMOOTH);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);
    
    // Load texture vân g? sau khi ng? c?nh OpenGL dã s?n sàng
    wood_texture_id = loadTexture("wood.jpg");
}

int main (int argc, char **argv)
{
    glutInit(&argc, argv);
    
    std::cout<<"========== Dieu khien Camera =========="<< std::endl;
    std::cout<<"W, S: Di chuyen toi / lui"<<std::endl;
    std::cout<<"A, D: Di chuyen ngang trai / phai"<<std::endl;
    std::cout<<"E, Q: Bay len / Ha xuong"<<std::endl;
    std::cout<<"CHUOT: Nhin xung quanh"<<std::endl;
    std::cout<<"ESC: Thoat"<<std::endl;
    std::cout<<"      "<<std::endl;
    std::cout<<"========== Dieu khien Anh sang ==========" <<std::endl;
    std::cout<<"1, 2, 3: Bat/Tat Den 1, Den 2, Den Ban"<<std::endl;
    std::cout<<"------"<<std::endl;
    std::cout<<"Den 1 -> 4: Ambient, 5: Diffuse, 6: Specular"<<std::endl;
    std::cout<<"Den 2 -> 7: Ambient, 8: Diffuse, 9: Specular"<<std::endl;
    std::cout<<"Den Ban -> Z: Ambient, X: Diffuse, C: Specular"<<std::endl;
    std::cout<<"      "<<std::endl;
    
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    glutInitWindowPosition(100,100);
    glutInitWindowSize(windowHeight, windowWidth);
    glutCreateWindow("Modern Bedroom");

   	init();
 	
    glutReshapeFunc(fullScreen);
    glutDisplayFunc(display);
    glutKeyboardFunc(myKeyboardFunc);
    
    glutPassiveMotionFunc(mouseCallback);
    glutSetCursor(GLUT_CURSOR_NONE);
    
    glutTimerFunc(16, animate, 0);

    glutMainLoop();

    return 0;
}


void animate(int val)
{
    // Ho?t c?nh con l?c d?ng h?
    if(redFlag == true)
    {
        theta += 0.5;
        z -= 0.005;
        
        if(theta >= 210)
        {
            redFlag = false;
        }
    }
    else if(redFlag == false)
    {
        theta -= 0.5;
        z += 0.005;
        
        if(theta <= 150)
        {
            redFlag = true;
        }
    }
    
    // C?P NH?T HO?T C?NH QUAY CHO QU?T TR?N
    fan_rotation += 2.0f; // T?c d? quay, có th? di?u ch?nh
    if (fan_rotation > 360.0f) {
        fan_rotation -= 360.0f; // Reset góc quay d? tránh s? quá l?n
    }
    
    glutPostRedisplay();
    glutTimerFunc(16, animate, 0); // G?i l?i hàm animate sau kho?ng 16ms
}
