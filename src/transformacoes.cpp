#include "transformacoes.h"

//Funcao auxiliar para normalizar um vetor a/|a|
void normalize(float a[3])
{
    double norm = sqrt(a[0]*a[0]+a[1]*a[1]+a[2]*a[2]); 
    a[0] /= norm;
    a[1] /= norm;
    a[2] /= norm;
}

void DrawAxes(double size)
{
    GLfloat mat_ambient_r[] = { 1.0, 0.0, 0.0, 1.0 };
    GLfloat mat_ambient_g[] = { 0.0, 1.0, 0.0, 1.0 };
    GLfloat mat_ambient_b[] = { 0.0, 0.0, 1.0, 1.0 };
    GLfloat no_mat[] = { 0.0, 0.0, 0.0, 1.0 };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, 
            no_mat);
    glMaterialfv(GL_FRONT, GL_SPECULAR, no_mat);
    glMaterialfv(GL_FRONT, GL_SHININESS, no_mat);

    //x axis
    glPushMatrix();
        glMaterialfv(GL_FRONT, GL_EMISSION, mat_ambient_r);
        glColor3fv(mat_ambient_r);
        glScalef(size, size*0.1, size*0.1);
        glTranslatef(0.5, 0, 0); // put in one end
        glutSolidCube(1.0);
    glPopMatrix();

    //y axis
    glPushMatrix();
        glMaterialfv(GL_FRONT, GL_EMISSION, mat_ambient_g);
        glColor3fv(mat_ambient_g);
        glRotatef(90,0,0,1);
        glScalef(size, size*0.1, size*0.1);
        glTranslatef(0.5, 0, 0); // put in one end
        glutSolidCube(1.0);
    glPopMatrix();

    //z axis
    glPushMatrix();
        glMaterialfv(GL_FRONT, GL_EMISSION, mat_ambient_b);
        glColor3fv(mat_ambient_b);
        glRotatef(-90,0,1,0);
        glScalef(size, size*0.1, size*0.1);
        glTranslatef(0.5, 0, 0); // put in one end
        glutSolidCube(1.0);
    glPopMatrix();
    
}

//Funcao auxiliar para fazer o produto vetorial entre dois vetores a x b = out
void cross(float a[3], float b[3], float out[3])
{
    out[0] = a[1]*b[2] - a[2]*b[1];
    out[1] = a[2]*b[0] - a[0]*b[2];
    out[2] = a[0]*b[1] - a[1]*b[0];
}

void ChangeCoordSys(
        GLdouble ax, GLdouble ay, GLdouble az, 
        GLdouble bx, GLdouble by, GLdouble bz, 
        GLdouble upx, GLdouble upy, GLdouble upz)
{
    // 1. O novo eixo Y é o vetor de B para A (A - B)
    float Y[3] = { (float)(ax - bx), (float)(ay - by), (float)(az - bz) };
    normalize(Y);

    // Vetor UP temporário
    float UP[3] = { (float)upx, (float)upy, (float)upz };
    normalize(UP); // Normalizar por precaução

    // 2. O novo eixo X é ortogonal a Y e UP (Y x UP)
    float X[3];
    cross(Y, UP, X);
    normalize(X);

    // 3. O novo eixo Z é ortogonal a X e Y (X x Y)
    float Z[3];
    cross(X, Y, Z);
    normalize(Z);

    // 4. Monta a matriz 4x4 em ordem de colunas (Column-Major)
    // Coluna 0: Vetor X
    // Coluna 1: Vetor Y
    // Coluna 2: Vetor Z
    // Coluna 3: Posição (Translação para B)
    GLfloat m[4][4] = { 
        X[0], X[1], X[2], 0.0f,
        Y[0], Y[1], Y[2], 0.0f,
        Z[0], Z[1], Z[2], 0.0f,
        (float)bx, (float)by, (float)bz, 1.0f 
    };

    glMultMatrixf(&m[0][0]);
}