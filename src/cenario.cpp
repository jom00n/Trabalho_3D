#include "cenario.h"

void Desenha_horizonte_cilindro(GLuint texture, GLUquadric *quad_ceu)
{
    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT);

    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture);
    glColor3f(1.0f, 1.0f, 1.0f);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, 0x812F);

    float raio = 420.0f;
    float altura = 420.0f;

    gluCylinder(quad_ceu, raio, raio, altura, 48, 1);

    glDisable(GL_TEXTURE_2D);
    glColor3f(0.70f, 0.96f, 0.91f);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, altura);
    gluDisk(quad_ceu, 0.0, raio, 48, 1);
    glPopMatrix();

    glPopAttrib();
}

void Desenha_chao(GLuint texture, float largura_arena, float altura_arena)
{
    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    GLfloat mat_ambient[] = {0.4f, 0.4f, 0.4f, 1.0f};
    GLfloat mat_diffuse[] = {1.0f, 1.0f, 1.0f, 1.0f};
    GLfloat mat_specular[] = {0.1f, 0.1f, 0.1f, 1.0f};
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);

    // Centraliza o gramado gigante na arena para preencher todo o cilindro
    float cx = largura_arena / 2.0f;
    float cy = altura_arena / 2.0f;
    float meio_lado = 500.0f;
    float repeticao = 1.0f; // 1.0f ocupa o chão inteiro uma única vez (use 2.0f ou 4.0f se quiser repetições bem grandes)

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f);
    glVertex3f(cx - meio_lado, cy - meio_lado, 0.0f);
    glTexCoord2f(repeticao, 0.0f);
    glVertex3f(cx + meio_lado, cy - meio_lado, 0.0f);
    glTexCoord2f(repeticao, repeticao);
    glVertex3f(cx + meio_lado, cy + meio_lado, 0.0f);
    glTexCoord2f(0.0f, repeticao);
    glVertex3f(cx - meio_lado, cy + meio_lado, 0.0f);
    glEnd();

    glPopAttrib();
}

void Desenha_borda_arena(GLuint texture, float largura, float altura)
{
    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_COLOR_BUFFER_BIT);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

    // tentar deixar o meio transparente
    glEnable(GL_ALPHA_TEST);
    glAlphaFunc(GL_GREATER, 0.5f);

    GLfloat mat_ambient[] = {0.4f, 0.4f, 0.4f, 1.0f};
    GLfloat mat_diffuse[] = {1.0f, 1.0f, 1.0f, 1.0f};
    GLfloat mat_specular[] = {0.1f, 0.1f, 0.1f, 1.0f};
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);

    float z_borda = 0.2f;

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, z_borda);
    glTexCoord2f(1.0f, 0.0f);
    glVertex3f(largura, 0.0f, z_borda);
    glTexCoord2f(1.0f, 1.0f);
    glVertex3f(largura, altura, z_borda);
    glTexCoord2f(0.0f, 1.0f);
    glVertex3f(0.0f, altura, z_borda);
    glEnd();

    glPopAttrib();
}