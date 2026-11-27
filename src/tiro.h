#ifndef TIRO_H
#define TIRO_H

#include <GL/gl.h>
#include <GL/glu.h>
#include "objloader.h"
#include "transformacoes.h"

#define radiusTiro 8

class Tiro
{
    GLfloat gXInit;
    GLfloat gYInit;
    GLfloat gZInit;

    GLfloat gX;
    GLfloat gY;
    GLfloat gZ;

    GLfloat dx;
    GLfloat dy;
    GLfloat dz;

    GLfloat gVel;

    mesh *tiro_mesh;
    GLuint tiro_textura;

private:
    void DesenhaTiro(GLfloat x, GLfloat y, GLfloat z);

public:
    Tiro(GLfloat x, GLfloat y, GLfloat z, GLfloat dx, GLfloat dy, GLfloat dz, GLfloat vel, mesh *mesh)
    {
        gXInit = x;
        gYInit = y;
        gZInit = z;
        gX = x;
        gY = y;
        gZ = z;
        this->dx = dx;
        this->dy = dy;
        this->dz = dz;
        tiro_mesh = mesh;
        tiro_textura = 0;
        gVel = vel;
    };
    void Desenha()
    {
        DesenhaTiro(gX, gY, gZ);
    };
    void Move(GLfloat time);
    bool Valido(int distanciaMax);
    void GetPos(GLfloat &xOut, GLfloat &yOut, GLfloat &zOut)
    {
        xOut = gX;
        yOut = gY;
        zOut = gZ;
    };
    float Obtem_raio()
    {
        return radiusTiro;
    };

    void atribui_textura(GLuint textura)
    {
        tiro_textura = textura;
    }
    void Desenha_colisao();
};

#endif