#include <GL/glut.h>
#include <GL/glu.h>
#include <cmath>
#include <cstdlib>
#include <iostream>

// Camera variables
float cameraX = 5.0f, cameraY = 3.0f, cameraZ = 8.0f;
float cameraAngleX = -20.0f, cameraAngleY = 0.0f;
int mouseX, mouseY;
bool mouseDown = false;

// Animation variables
float fanRotation = 0.0f;
float lightIntensity = 0.8f;
float lightDirection = 1.0f;
float sofaCushionPress = 0.0f;
float sofaCushionDirection = 1.0f;

// Texture IDs
GLuint floorTexture, wallTexture, woodTexture, fabricTexture, metalTexture;

// Create a simple procedural texture
GLuint createTexture(int width, int height, int type) {
    GLuint textureID;
    unsigned char* data = new unsigned char[width * height * 3];
    
    for (int i = 0; i < width * height * 3; i += 3) {
        switch(type) {
            case 0: // Floor - dark marble pattern
                data[i] = 40 + (rand() % 20);     // R
                data[i+1] = 40 + (rand() % 20);   // G
                data[i+2] = 50 + (rand() % 20);   // B
                break;
            case 1: // Wall - light texture
                data[i] = 180 + (rand() % 20);    // R
                data[i+1] = 180 + (rand() % 20);  // G
                data[i+2] = 185 + (rand() % 20);  // B
                break;
            case 2: // Wood - brown pattern
                data[i] = 100 + (rand() % 50);    // R
                data[i+1] = 60 + (rand() % 30);   // G
                data[i+2] = 30 + (rand() % 20);   // B
                break;
            case 3: // Fabric - white with subtle pattern
                data[i] = 240 + (rand() % 15);    // R
                data[i+1] = 240 + (rand() % 15);  // G
                data[i+2] = 245 + (rand() % 10);  // B
                break;
            case 4: // Metal - dark metallic
                data[i] = 20 + (rand() % 15);     // R
                data[i+1] = 20 + (rand() % 15);   // G
                data[i+2] = 25 + (rand() % 15);   // B
                break;
        }
    }
    
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    
    delete[] data;
    return textureID;
}

void initTextures() {
    floorTexture = createTexture(128, 128, 0);
    wallTexture = createTexture(128, 128, 1);
    woodTexture = createTexture(128, 128, 2);
    fabricTexture = createTexture(128, 128, 3);
    metalTexture = createTexture(128, 128, 4);
}

void drawTexturedCube(float x, float y, float z, float width, float height, float depth, GLuint texture) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture);
    
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(width, height, depth);
    
    glBegin(GL_QUADS);
    // Front face
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-0.5f, -0.5f, 0.5f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(0.5f, -0.5f, 0.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.5f, 0.5f, 0.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-0.5f, 0.5f, 0.5f);
    
    // Back face
    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-0.5f, -0.5f, -0.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-0.5f, 0.5f, -0.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(0.5f, 0.5f, -0.5f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.5f, -0.5f, -0.5f);
    
    // Top face
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-0.5f, 0.5f, -0.5f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-0.5f, 0.5f, 0.5f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(0.5f, 0.5f, 0.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.5f, 0.5f, -0.5f);
    
    // Bottom face
    glNormal3f(0.0f, -1.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-0.5f, -0.5f, -0.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(0.5f, -0.5f, -0.5f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.5f, -0.5f, 0.5f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-0.5f, -0.5f, 0.5f);
    
    // Right face
    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(0.5f, -0.5f, -0.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.5f, 0.5f, -0.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(0.5f, 0.5f, 0.5f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.5f, -0.5f, 0.5f);
    
    // Left face
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-0.5f, -0.5f, -0.5f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-0.5f, -0.5f, 0.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-0.5f, 0.5f, 0.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-0.5f, 0.5f, -0.5f);
    glEnd();
    
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);
}

void drawRoom() {
    // Advanced material properties
    GLfloat mat_ambient[] = {0.3f, 0.3f, 0.35f, 1.0f};
    GLfloat mat_diffuse[] = {0.7f, 0.7f, 0.75f, 1.0f};
    GLfloat mat_specular[] = {0.5f, 0.5f, 0.5f, 1.0f};
    GLfloat mat_shininess[] = {50.0f};
    
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
    
    // Floor with texture
    drawTexturedCube(0.0f, -0.1f, 0.0f, 12.0f, 0.2f, 10.0f, floorTexture);
    
    // Walls with texture
    drawTexturedCube(0.0f, 3.0f, -5.0f, 12.0f, 6.0f, 0.2f, wallTexture); // Back wall
    drawTexturedCube(-6.0f, 3.0f, 0.0f, 0.2f, 6.0f, 10.0f, wallTexture);  // Left wall
    drawTexturedCube(6.0f, 3.0f, 0.0f, 0.2f, 6.0f, 10.0f, wallTexture);   // Right wall
    
    // Ceiling
    drawTexturedCube(0.0f, 6.0f, 0.0f, 12.0f, 0.2f, 10.0f, wallTexture);
    
    // Ceiling recess with blending effect
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.6f, 0.6f, 0.7f, 0.9f);
    drawTexturedCube(0.0f, 5.5f, 0.0f, 6.0f, 0.4f, 4.0f, wallTexture);
    
    // Animated LED strip lighting with pulsing effect
    glColor4f(0.8f + 0.2f * sin(lightIntensity), 0.4f, 0.8f + 0.2f * sin(lightIntensity), 0.8f);
    drawTexturedCube(0.0f, 5.3f, -2.0f, 5.8f, 0.05f, 0.3f, metalTexture);
    drawTexturedCube(0.0f, 5.3f, 2.0f, 5.8f, 0.05f, 0.3f, metalTexture);
    drawTexturedCube(-2.9f, 5.3f, 0.0f, 0.3f, 0.05f, 3.8f, metalTexture);
    drawTexturedCube(2.9f, 5.3f, 0.0f, 0.3f, 0.05f, 3.8f, metalTexture);
    glDisable(GL_BLEND);
    glColor3f(1.0f, 1.0f, 1.0f);
}

void drawAnimatedSofa() {
    // Sofa with high-quality material properties
    GLfloat sofa_ambient[] = {0.25f, 0.25f, 0.25f, 1.0f};
    GLfloat sofa_diffuse[] = {0.95f, 0.95f, 0.95f, 1.0f};
    GLfloat sofa_specular[] = {0.8f, 0.8f, 0.8f, 1.0f};
    GLfloat sofa_shininess[] = {100.0f};
    
    glMaterialfv(GL_FRONT, GL_AMBIENT, sofa_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, sofa_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, sofa_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, sofa_shininess);
    
    // Animated cushion compression
    float cushionOffset = sofaCushionPress * 0.05f;
    
    // Main sofa body with fabric texture
    drawTexturedCube(-1.0f, 0.8f - cushionOffset, 2.0f, 4.0f, 0.4f, 1.2f, fabricTexture);
    drawTexturedCube(-1.0f, 1.5f, 2.5f, 4.0f, 1.0f, 0.3f, fabricTexture);
    drawTexturedCube(-2.8f, 1.2f, 2.0f, 0.8f, 0.8f, 1.2f, fabricTexture);
    drawTexturedCube(0.8f, 1.2f, 2.0f, 0.8f, 0.8f, 1.2f, fabricTexture);
    
    // Ottoman with slight animation
    drawTexturedCube(-1.0f, 0.4f - cushionOffset * 0.5f, 0.5f, 3.5f, 0.3f, 1.0f, fabricTexture);
}

void drawCoffeeTable() {
    // Metallic material properties
    GLfloat metal_ambient[] = {0.1f, 0.1f, 0.1f, 1.0f};
    GLfloat metal_diffuse[] = {0.2f, 0.2f, 0.2f, 1.0f};
    GLfloat metal_specular[] = {0.9f, 0.9f, 0.9f, 1.0f};
    GLfloat metal_shininess[] = {128.0f};
    
    glMaterialfv(GL_FRONT, GL_AMBIENT, metal_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, metal_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, metal_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, metal_shininess);
    
    // Table with metallic texture
    drawTexturedCube(1.5f, 0.9f, 0.5f, 2.5f, 0.1f, 1.2f, metalTexture);
    drawTexturedCube(0.5f, 0.45f, 0.0f, 0.15f, 0.8f, 0.15f, metalTexture);
    drawTexturedCube(2.5f, 0.45f, 0.0f, 0.15f, 0.8f, 0.15f, metalTexture);
    drawTexturedCube(0.5f, 0.45f, 1.0f, 0.15f, 0.8f, 0.15f, metalTexture);
    drawTexturedCube(2.5f, 0.45f, 1.0f, 0.15f, 0.8f, 0.15f, metalTexture);
}

void drawCarpet() {
    // Carpet with soft material properties
    GLfloat carpet_ambient[] = {0.05f, 0.1f, 0.2f, 1.0f};
    GLfloat carpet_diffuse[] = {0.2f, 0.4f, 0.7f, 1.0f};
    GLfloat carpet_specular[] = {0.1f, 0.1f, 0.1f, 1.0f};
    GLfloat carpet_shininess[] = {10.0f};
    
    glMaterialfv(GL_FRONT, GL_AMBIENT, carpet_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, carpet_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, carpet_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, carpet_shininess);
    
    drawTexturedCube(0.0f, 0.05f, 1.0f, 6.0f, 0.05f, 4.0f, fabricTexture);
}

void drawBookshelf() {
    // Wood material properties
    GLfloat wood_ambient[] = {0.2f, 0.15f, 0.1f, 1.0f};
    GLfloat wood_diffuse[] = {0.4f, 0.3f, 0.2f, 1.0f};
    GLfloat wood_specular[] = {0.3f, 0.2f, 0.1f, 1.0f};
    GLfloat wood_shininess[] = {25.0f};
    
    glMaterialfv(GL_FRONT, GL_AMBIENT, wood_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, wood_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, wood_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, wood_shininess);
    
    // Bookshelf with wood texture
    drawTexturedCube(3.0f, 2.0f, -4.8f, 2.5f, 3.0f, 0.4f, woodTexture);
    drawTexturedCube(3.0f, 1.0f, -4.7f, 2.3f, 0.1f, 0.2f, woodTexture);
    drawTexturedCube(3.0f, 1.8f, -4.7f, 2.3f, 0.1f, 0.2f, woodTexture);
    drawTexturedCube(3.0f, 2.6f, -4.7f, 2.3f, 0.1f, 0.2f, woodTexture);
    drawTexturedCube(3.0f, 3.4f, -4.7f, 2.3f, 0.1f, 0.2f, woodTexture);
    
    // Animated books with slight swaying
    float bookSway = sin(fanRotation * 0.1f) * 0.02f;
    
    glPushMatrix();
    glTranslatef(bookSway, 0, 0);
    glColor3f(0.8f, 0.2f, 0.2f);
    drawTexturedCube(2.2f, 1.15f, -4.6f, 0.3f, 0.2f, 0.1f, fabricTexture);
    glPopMatrix();
    
    glPushMatrix();
    glTranslatef(-bookSway, 0, 0);
    glColor3f(0.2f, 0.8f, 0.2f);
    drawTexturedCube(2.6f, 1.15f, -4.6f, 0.3f, 0.2f, 0.1f, fabricTexture);
    glPopMatrix();
    
    glColor3f(0.2f, 0.2f, 0.8f);
    drawTexturedCube(3.0f, 1.15f, -4.6f, 0.3f, 0.2f, 0.1f, fabricTexture);
    glColor3f(1.0f, 1.0f, 1.0f);
}

void drawWallArt() {
    // Picture frames with transformation matrices
    glPushMatrix();
    
    // Apply slight rotation to frames for dynamic effect
    glTranslatef(-3.0f, 2.5f, -4.9f);
    glRotatef(sin(fanRotation * 0.05f) * 2.0f, 0, 0, 1);
    glTranslatef(3.0f, -2.5f, 4.9f);
    
    drawTexturedCube(-3.0f, 2.5f, -4.9f, 1.2f, 0.8f, 0.05f, metalTexture);
    glColor3f(0.8f, 0.3f, 0.2f);
    drawTexturedCube(-3.0f, 2.5f, -4.85f, 1.0f, 0.6f, 0.02f, fabricTexture);
    glColor3f(1.0f, 1.0f, 1.0f);
    
    glPopMatrix();
    
    // Second picture with different rotation
    glPushMatrix();
    glTranslatef(-1.0f, 2.2f, -4.9f);
    glRotatef(sin(fanRotation * 0.03f + 1.0f) * 1.5f, 0, 0, 1);
    glTranslatef(1.0f, -2.2f, 4.9f);
    
    drawTexturedCube(-1.0f, 2.2f, -4.9f, 0.8f, 0.6f, 0.05f, metalTexture);
    glColor3f(0.2f, 0.6f, 0.8f);
    drawTexturedCube(-1.0f, 2.2f, -4.85f, 0.6f, 0.4f, 0.02f, fabricTexture);
    glColor3f(1.0f, 1.0f, 1.0f);
    
    glPopMatrix();
    
    // Large artwork with subtle movement
    glPushMatrix();
    glTranslatef(5.9f, 2.5f, 1.0f);
    glRotatef(sin(fanRotation * 0.02f) * 0.5f, 1, 0, 0);
    glTranslatef(-5.9f, -2.5f, -1.0f);
    
    drawTexturedCube(5.9f, 2.5f, 1.0f, 0.05f, 1.5f, 2.0f, metalTexture);
    glColor3f(0.9f, 0.4f, 0.3f);
    drawTexturedCube(5.85f, 2.5f, 1.0f, 0.02f, 1.3f, 1.8f, fabricTexture);
    glColor3f(1.0f, 1.0f, 1.0f);
    
    glPopMatrix();
}

void drawFloorLamp() {
    // Lamp with metallic properties
    GLfloat lamp_ambient[] = {0.1f, 0.1f, 0.1f, 1.0f};
    GLfloat lamp_diffuse[] = {0.3f, 0.3f, 0.3f, 1.0f};
    GLfloat lamp_specular[] = {0.7f, 0.7f, 0.7f, 1.0f};
    GLfloat lamp_shininess[] = {80.0f};
    
    glMaterialfv(GL_FRONT, GL_AMBIENT, lamp_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, lamp_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, lamp_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, lamp_shininess);
    
    drawTexturedCube(-3.5f, 2.5f, 3.5f, 0.1f, 5.0f, 0.1f, metalTexture);
    drawTexturedCube(-3.5f, 0.2f, 3.5f, 0.5f, 0.3f, 0.5f, metalTexture);
    
    // Lamp shade with transparency and glow effect
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glColor4f(0.9f, 0.9f, 0.85f, 0.8f);
    drawTexturedCube(-3.5f, 4.5f, 3.5f, 0.8f, 0.6f, 0.8f, fabricTexture);
    glDisable(GL_BLEND);
    glColor3f(1.0f, 1.0f, 1.0f);
}

void drawCeilingFan() {
    glPushMatrix();
    glTranslatef(0.0f, 5.8f, 0.0f);
    
    // Fan motor
    drawTexturedCube(0.0f, 0.0f, 0.0f, 0.4f, 0.2f, 0.4f, metalTexture);
    
    // Rotating fan blades
    glRotatef(fanRotation, 0.0f, 1.0f, 0.0f);
    
    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glRotatef(i * 90.0f, 0.0f, 1.0f, 0.0f);
        glTranslatef(0.8f, 0.0f, 0.0f);
        drawTexturedCube(0.0f, 0.0f, 0.0f, 1.4f, 0.05f, 0.3f, woodTexture);
        glPopMatrix();
    }
    
    glPopMatrix();
}

void setupAdvancedLighting() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);
    glEnable(GL_LIGHT2);
    
    // Main ceiling light with dynamic intensity
    GLfloat light0_pos[] = {0.0f, 5.0f, 0.0f, 1.0f};
    GLfloat light0_ambient[] = {0.2f, 0.2f, 0.3f, 1.0f};
    GLfloat light0_diffuse[] = {0.8f * lightIntensity, 0.8f * lightIntensity, 0.9f * lightIntensity, 1.0f};
    GLfloat light0_specular[] = {1.0f, 1.0f, 1.0f, 1.0f};
    
    glLightfv(GL_LIGHT0, GL_POSITION, light0_pos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light0_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light0_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light0_specular);
    
    // Purple LED accent lighting with animation
    GLfloat light1_pos[] = {0.0f, 5.3f, 0.0f, 1.0f};
    GLfloat purple_intensity = 0.3f + 0.2f * sin(lightIntensity);
    GLfloat light1_ambient[] = {0.1f, 0.05f, 0.1f, 1.0f};
    GLfloat light1_diffuse[] = {0.6f * purple_intensity, 0.3f * purple_intensity, 0.6f * purple_intensity, 1.0f};
    GLfloat light1_specular[] = {0.4f, 0.2f, 0.4f, 1.0f};
    
    glLightfv(GL_LIGHT1, GL_POSITION, light1_pos);
    glLightfv(GL_LIGHT1, GL_AMBIENT, light1_ambient);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, light1_diffuse);
    glLightfv(GL_LIGHT1, GL_SPECULAR, light1_specular);
    
    // Floor lamp light
    GLfloat light2_pos[] = {-3.5f, 4.5f, 3.5f, 1.0f};
    GLfloat light2_ambient[] = {0.1f, 0.1f, 0.05f, 1.0f};
    GLfloat light2_diffuse[] = {0.4f, 0.4f, 0.3f, 1.0f};
    GLfloat light2_specular[] = {0.3f, 0.3f, 0.2f, 1.0f};
    GLfloat light2_attenuation = 0.1f;
    
    glLightfv(GL_LIGHT2, GL_POSITION, light2_pos);
    glLightfv(GL_LIGHT2, GL_AMBIENT, light2_ambient);
    glLightfv(GL_LIGHT2, GL_DIFFUSE, light2_diffuse);
    glLightfv(GL_LIGHT2, GL_SPECULAR, light2_specular);
    glLightf(GL_LIGHT2, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT2, GL_LINEAR_ATTENUATION, light2_attenuation);
    glLightf(GL_LIGHT2, GL_QUADRATIC_ATTENUATION, 0.01f);
    glEnable(GL_LIGHT2);
}

void updateAnimations() {
    // Fan rotation animation
    fanRotation += 2.0f;
    if (fanRotation > 360.0f) fanRotation -= 360.0f;
    
    // Light intensity pulsing
    lightIntensity += lightDirection * 0.02f;
    if (lightIntensity > 1.2f) {
        lightIntensity = 1.2f;
        lightDirection = -1.0f;
    } else if (lightIntensity < 0.6f) {
        lightIntensity = 0.6f;
        lightDirection = 1.0f;
    }
    
    // Sofa cushion animation
    sofaCushionPress += sofaCushionDirection * 0.01f;
    if (sofaCushionPress > 1.0f) {
        sofaCushionPress = 1.0f;
        sofaCushionDirection = -1.0f;
    } else if (sofaCushionPress < 0.0f) {
        sofaCushionPress = 0.0f;
        sofaCushionDirection = 1.0f;
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    
    // Advanced camera transformations
    glRotatef(cameraAngleX, 1.0f, 0.0f, 0.0f);
    glRotatef(cameraAngleY, 0.0f, 1.0f, 0.0f);
    glTranslatef(-cameraX, -cameraY, -cameraZ);
    
    // Setup advanced lighting with animations
    setupAdvancedLighting();
    
    // Update animations
    updateAnimations();
    
    // Enable smooth shading
    glShadeModel(GL_SMOOTH);
    
    // Draw all room elements with advanced rendering
    drawRoom();
    drawCarpet();
    drawAnimatedSofa();
    drawCoffeeTable();
    drawBookshelf();
    drawWallArt();
    drawFloorLamp();
    drawCeilingFan();
    
    glutSwapBuffers();
}

void reshape(int width, int height) {
    if (height == 0) height = 1;
    
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    
    // Advanced perspective with fog effect
    gluPerspective(60.0, (float)width/height, 0.1, 100.0);
    
    // Enable fog for depth perception
    glEnable(GL_FOG);
    glFogi(GL_FOG_MODE, GL_EXP2);
    glFogf(GL_FOG_DENSITY, 0.02f);
    GLfloat fogColor[] = {0.1f, 0.1f, 0.15f, 1.0f};
    glFogfv(GL_FOG_COLOR, fogColor);
    
    glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char key, int x, int y) {
    float moveSpeed = 0.5f;
    
    switch (key) {
        case 'w': case 'W':
            // Forward movement with camera orientation
            cameraX -= sin(cameraAngleY * M_PI / 180.0f) * moveSpeed;
            cameraZ -= cos(cameraAngleY * M_PI / 180.0f) * moveSpeed;
            break;
        case 's': case 'S':
            // Backward movement
            cameraX += sin(cameraAngleY * M_PI / 180.0f) * moveSpeed;
            cameraZ += cos(cameraAngleY * M_PI / 180.0f) * moveSpeed;
            break;
        case 'a': case 'A':
            // Strafe left
            cameraX -= cos(cameraAngleY * M_PI / 180.0f) * moveSpeed;
            cameraZ += sin(cameraAngleY * M_PI / 180.0f) * moveSpeed;
            break;
        case 'd': case 'D':
            // Strafe right
            cameraX += cos(cameraAngleY * M_PI / 180.0f) * moveSpeed;
            cameraZ -= sin(cameraAngleY * M_PI / 180.0f) * moveSpeed;
            break;
        case 'q': case 'Q':
            cameraY += moveSpeed;
            break;
        case 'e': case 'E':
            cameraY -= moveSpeed;
            break;
        case 'f': case 'F':
            // Toggle fog
            if (glIsEnabled(GL_FOG)) {
                glDisable(GL_FOG);
            } else {
                glEnable(GL_FOG);
            }
            break;
        case 'l': case 'L':
            // Toggle lighting
            if (glIsEnabled(GL_LIGHTING)) {
                glDisable(GL_LIGHTING);
            } else {
                glEnable(GL_LIGHTING);
            }
            break;
        case 't': case 'T':
            // Toggle textures
            static bool texturesEnabled = true;
            texturesEnabled = !texturesEnabled;
            if (texturesEnabled) {
                glEnable(GL_TEXTURE_2D);
            } else {
                glDisable(GL_TEXTURE_2D);
            }
            break;
        case 'r': case 'R':
            // Reset camera position
            cameraX = 5.0f; cameraY = 3.0f; cameraZ = 8.0f;
            cameraAngleX = -20.0f; cameraAngleY = 0.0f;
            break;
        case 27: // ESC key
            exit(0);
            break;
    }
    glutPostRedisplay();
}

void specialKeys(int key, int x, int y) {
    float rotSpeed = 5.0f;
    
    switch (key) {
        case GLUT_KEY_UP:
            cameraAngleX -= rotSpeed;
            break;
        case GLUT_KEY_DOWN:
            cameraAngleX += rotSpeed;
            break;
        case GLUT_KEY_LEFT:
            cameraAngleY -= rotSpeed;
            break;
        case GLUT_KEY_RIGHT:
            cameraAngleY += rotSpeed;
            break;
    }
    
    // Limit vertical rotation
    if (cameraAngleX > 90.0f) cameraAngleX = 90.0f;
    if (cameraAngleX < -90.0f) cameraAngleX = -90.0f;
    
    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        mouseDown = (state == GLUT_DOWN);
        mouseX = x;
        mouseY = y;
    }
}

void mouseMotion(int x, int y) {
    if (mouseDown) {
        float sensitivity = 0.5f;
        cameraAngleY += (x - mouseX) * sensitivity;
        cameraAngleX += (y - mouseY) * sensitivity;
        
        // Limit vertical rotation
        if (cameraAngleX > 90.0f) cameraAngleX = 90.0f;
        if (cameraAngleX < -90.0f) cameraAngleX = -90.0f;
        
        mouseX = x;
        mouseY = y;
        glutPostRedisplay();
    }
}

void timer(int value) {
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0); // ~60 FPS animation
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1200, 800);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Advanced 3D Living Room - FreeGLUT");
    
    // Advanced OpenGL setup
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_NORMALIZE);
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    
    // Enable advanced features
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
    
    // Anti-aliasing
    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_POLYGON_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    glHint(GL_POLYGON_SMOOTH_HINT, GL_NICEST);
    
    // Initialize textures
    initTextures();
    
    // Callback functions
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouse);
    glutMotionFunc(mouseMotion);
    glutTimerFunc(16, timer, 0);
    
    printf("=== ADVANCED 3D LIVING ROOM CONTROLS ===\n");
    printf("Movement:\n");
    printf("  WASD: Move forward/back/strafe\n");
    printf("  Q/E: Move up/down\n");
    printf("  Arrow Keys: Look around\n");
    printf("  Mouse: Look around (hold left button and drag)\n\n");
    printf("Advanced Features:\n");
    printf("  F: Toggle fog effect\n");
    printf("  L: Toggle lighting\n");
    printf("  T: Toggle textures\n");
    printf("  R: Reset camera position\n\n");
    printf("Animations:\n");
    printf("  - Rotating ceiling fan\n");
    printf("  - Pulsing LED lights\n");
    printf("  - Animated sofa cushions\n");
    printf("  - Swaying picture frames\n");
    printf("  - Moving books\n\n");
    printf("Rendering Features:\n");
    printf("  - Procedural textures\n");
    printf("  - Advanced lighting (3 light sources)\n");
    printf("  - Material properties\n");
    printf("  - Transparency/Blending\n");
    printf("  - Fog effects\n");
    printf("  - Smooth shading\n\n");
    printf("ESC: Exit\n");
    printf("==========================================\n");
    
    glutMainLoop();
    return 0;
}
