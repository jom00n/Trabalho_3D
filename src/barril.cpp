#include "barril.h"

void Barril::Desenha_texto(const char *text, GLfloat x, GLfloat y, GLfloat z, GLfloat R, GLfloat G, GLfloat B, int tempo)
{
    glPushAttrib(GL_ENABLE_BIT);
    if (tempo == -1)
    {
        glDisable(GL_LIGHTING);
    }


    glDisable(GL_TEXTURE_2D);

    glColor3f(R, G, B);
    glRasterPos3f(x, y, z);
    for (const char *c = text; *c != '\0'; c++)
    {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }

    glPopAttrib();
}

void Barril::Desenha_barril(GLfloat x, GLfloat y, int tempo)
{
    glPushMatrix();

    glTranslatef(x, y, 0);
    // Desenha_colisao(largura, altura);
    glTranslatef(0, 0, (altura / 2.0f) + 2.0f);

    glRotatef(angulo, 1.0f, .0f, .0f);
    glRotatef(90, .0f, .0f, 1.0f);
    glScalef(15, 15, 15);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textura);

    if (barril_mesh)
    {
        barril_mesh->draw();
    }

    glDisable(GL_TEXTURE_2D);
    glPopMatrix();

    glPushMatrix();

    glTranslatef(x, y, 0);
    glTranslatef(0, 0, (altura / 2) + 2);
    glScalef(15, 15, 15);
    char texto[3];
    sprintf(texto, "%d", numeroTiros);
    Desenha_texto(texto, 0, -1, 1.0f, 1.0f, 1.0f, 1.0f, tempo);

    glPopMatrix();
}

void Barril::Move(float inc, GLfloat time, float limite_largura, float limite_altura)
{

    float dy = velocidade * time * inc;
    gY -= dy;

    float cir = altura * M_PI;
    angulo += (360 * dy) / cir;
    angulo = fmod(angulo, 360.0f);

    if (inimigo != nullptr)
    {
        inimigo->Atualiza_posicao(gX, gY);
        inimigo->Atualiza_animacao(time, -1);
    }
}

bool Barril::Atingiu(Jogador &jogador)
{

    float x_j = jogador.Obtem_x();
    float y_j = jogador.Obtem_y();
    float raio_j = jogador.obtem_raio();

    if ((x_j + raio_j) > (gX - largura / 2.0f) && (x_j - raio_j) < (gX + largura / 2.0f) &&
        (y_j + raio_j) > (gY - altura / 2.0f) && (y_j - raio_j) < (gY + altura / 2.0f))
    {
        return true;
    }
    return false;
}

Inimigo *Barril::Obtem_inimigo()
{
    return inimigo;
}

void Barril::Desenha_colisao(GLfloat largura, GLfloat altura)
{
    float meia_larg = largura / 2.0f;

    glPushAttrib(GL_ENABLE_BIT | GL_LINE_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glColor3f(1.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);

    // Retângulo no chão (X: [-largura/2, +largura/2], Y: [0, altura])
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, altura / 2.0f);
    glScalef(largura, altura, altura);
    glutWireCube(1.0f);
    glPopMatrix();

    glPopAttrib();
}

void Barril::Reduz_numeroTiros()
{
    numeroTiros--;
}

bool Barril::Atingido(Tiro *tiro)
{
    float x_t = 0, y_t = 0, z_t;
    tiro->GetPos(x_t, y_t, z_t);
    float raio_tiro = tiro->Obtem_raio();

    if (x_t + raio_tiro < gX - (largura / 2.0f) + 2.0f || x_t - raio_tiro > gX + (largura / 2.0f) + 2.0f)
    {
        return false;
    }

    float distancia = sqrt(pow((y_t - gY), 2) + pow((z_t - altura / 2.0f), 2));
    if (distancia < ((altura / 2) + raio_tiro))
    {
        return true;
    }
    return false;
}