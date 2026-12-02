#include "tiro.h"
#define DISTANCIA_MAX 400

void Tiro::DesenhaTiro(GLfloat x, GLfloat y, GLfloat z)
{
    glPushMatrix();

    glTranslatef(x, y, z);
    //Desenha_colisao();
    glTranslatef(0, 1, -1);
    glRotatef(90, 1.0f, .0f, .0f);

    glEnable(GL_TEXTURE_2D);
    //glDisable(GL_LIGHTING);
    glBindTexture(GL_TEXTURE_2D, tiro_textura);
    if (tiro_mesh)
    {
        tiro_mesh->draw();
    }
    glDisable(GL_TEXTURE_2D);
   // glEnable(GL_LIGHTING);

    glPopMatrix();
}

void Tiro::Move(GLfloat time)
{
    gX += dx * gVel * time;
    gY += dy * gVel * time;
    gZ += dz * gVel * time;
}

bool Tiro::Valido(int distanciaMax)
{
    float distancia = sqrt(pow(gX - gXInit, 2) + pow(gY - gYInit, 2) + pow(gZ - gZInit, 2));

    if (distancia > distanciaMax)
    {
        return false;
    }
    return true;
}

void Tiro::Desenha_colisao()
{

    glPushAttrib(GL_ENABLE_BIT | GL_LINE_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glColor3f(1.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);

    // Retângulo no chão (X: [-largura/2, +largura/2], Y: [0, altura])
    glPushMatrix();
    // glScalef(radiusTiro, radiusTiro, radiusTiro);
    glutWireSphere(radiusTiro, 20, 20);
    glPopMatrix();

    glPopAttrib();
}