#include "cenario.h"

void Desenha_horizonte_cilindro(GLuint texture, GLUquadric *quad_ceu, int tempo)
{
    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT);

    if (tempo == -1)
    {
        glDisable(GL_LIGHTING);
    }
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture);
    glColor3f(1.0f, 1.0f, 1.0f);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, 0x812F);

    float raio = 420.0f;
    float altura = 420.0f;

    gluCylinder(quad_ceu, raio, raio, altura, 96, 64);

    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);

    if (tempo == -1)
    {
        glColor3f(0.70f, 0.96f, 0.91f);
    }
    else
    {
        glColor3f(.0f, .0f, .0f);
    }

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, altura-2.0f);
    gluDisk(quad_ceu, 0.0, raio+5.0f, 96, 32);
    glPopMatrix();

    glPopAttrib();
}

static void Desenha_plano_subdividido(float x0, float y0, float x1, float y1, float z,
                                      float u0, float v0, float u1, float v1,
                                      int subdiv_x, int subdiv_y)
{
    float dx = (x1 - x0) / subdiv_x;
    float dy = (y1 - y0) / subdiv_y;
    float du = (u1 - u0) / subdiv_x;
    float dv = (v1 - v0) / subdiv_y;

    glNormal3f(0.0f, 0.0f, 1.0f);

    glBegin(GL_QUADS);
    for (int i = 0; i < subdiv_x; i++)
    {
        float xa = x0 + i * dx;
        float xb = xa + dx;
        float ua = u0 + i * du;
        float ub = ua + du;

        for (int j = 0; j < subdiv_y; j++)
        {
            float ya = y0 + j * dy;
            float yb = ya + dy;
            float va = v0 + j * dv;
            float vb = va + dv;

            glTexCoord2f(ua, va);
            glVertex3f(xa, ya, z);

            glTexCoord2f(ub, va);
            glVertex3f(xb, ya, z);

            glTexCoord2f(ub, vb);
            glVertex3f(xb, yb, z);

            glTexCoord2f(ua, vb);
            glVertex3f(xa, yb, z);
        }
    }
    glEnd();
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

    Desenha_plano_subdividido(cx - meio_lado, cy - meio_lado, cx + meio_lado, cx + meio_lado, .0f, .0f, .0f, repeticao, repeticao, 100, 100);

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

    Desenha_plano_subdividido(.0f, .0f, largura, altura, z_borda, .0f, .0f, 1.0f, 1.0f, 60, 60);

    glPopAttrib();
}

void Desenha_cena(GLuint textura_chao, GLuint textura_borda, GLuint textura_fundo, GLUquadric* quad_ceu, int noite, float largura_arena, float altura_arena)
{
    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_COLOR_BUFFER_BIT);

    glPushMatrix();

    glTranslatef(largura_arena / 2.0f, altura_arena / 2.0f, -10.0f);
    glRotatef(180, 0, 0, 1);
    Desenha_horizonte_cilindro(textura_fundo, quad_ceu, noite);

    glPopMatrix();
    
    Desenha_chao(textura_chao, largura_arena, altura_arena);
    Desenha_borda_arena(textura_borda, largura_arena, altura_arena);

    glPopAttrib();
}