#include "inimigo.h"

void Inimigo::Desenha_personagem(float gX, float gY, float gThetaInimigo, float raioCorpo, float altura, GLuint textura_inimigo)
{
    if (!inimigo_mesh || mov_andar < 0 || mov_andar >= (int)inimigo_mesh->vecMeshes.size())
    {
        return;
    }
    if (inimigo_mesh->vecMeshes[mov_andar].empty())
    {
        return;
    }

    glPushMatrix();

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textura_inimigo);

    glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);

    inimigo_mesh->vecMeshes[mov_andar][frame_atual].draw();

    glDisable(GL_TEXTURE_2D);
    glPopMatrix();
}

void Inimigo::Desenha_arma(float gThetaArmaX, float gThetaArmaY, float raioCorpo, GLuint textura_arma)
{
    if (!arma_mesh)
    {
        return;
    }

    glPushMatrix();

    GLfloat mat_arma[] = {0.5f, 0.5f, 0.5f, 1.0f};
    GLfloat mat_specular_arma[] = {0.8f, 0.8f, 0.8f, 1.0f};
    GLfloat mat_shininess_arma[] = {50.0f};

    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_arma);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular_arma);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess_arma);

    glRotatef(gThetaArmaX, 0.0f, 0.0f, 1.0f);
    glRotatef(gThetaArmaY, 0.0f, 1.0f, 0.0f);
    glRotatef(-90.0f, 0.0f, 0.0f, 1.0f);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textura_arma);
    arma_mesh->draw();
    glDisable(GL_TEXTURE_2D);

    glPopMatrix();
}

void Inimigo::Desenha_inimigo(float gX, float gY, float gThetaArmaX, float gThetaArmaY, float gThetaInimigo, float raioCorpo, float altura, GLuint textura_inimigo, GLuint textura_arma)
{
    // Personagem
    glPushMatrix();
    glTranslatef(gX, gY, altura + 2);
    Desenha_circulo_colisao(raioCorpo);
    glRotatef(gThetaInimigo, 0.0f, 0.0f, 1.0f);
    glScalef(10, 10, 10);

    Desenha_personagem(gX, gY, gThetaInimigo, raioCorpo, altura, textura_inimigo);
    glPopMatrix();

    // Arma acoplada a mao do inimigo
    if (arma_mesh)
    {
        glPushMatrix();
        glPushAttrib(GL_LIGHTING_BIT);
        aplica_matriz_arma();

        GLfloat mat_arma[] = {0.5f, 0.5f, 0.5f, 1.0f};
        GLfloat mat_specular_arma[] = {0.8f, 0.8f, 0.8f, 1.0f};
        GLfloat mat_shininess_arma[] = {50.0f};
        glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_arma);
        glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular_arma);
        glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess_arma);

        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, textura_arma);
        arma_mesh->draw();
        glDisable(GL_TEXTURE_2D);

        glPopAttrib();
        glPopMatrix();
    }
}

void Inimigo::Mira(GLfloat x, GLfloat y, GLfloat altura)
{

    GLfloat m[16];
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    aplica_matriz_base_arma();
    glGetFloatv(GL_MODELVIEW_MATRIX, m);
    glPopMatrix();

    const GLfloat base_Arma_X = m[12];
    const GLfloat base_Arma_Y = m[13];
    const GLfloat base_Arma_Z = m[14];

    const GLfloat dx = x - base_Arma_X;
    const GLfloat dy = y - base_Arma_Y;
    const GLfloat dz = altura - base_Arma_Z;

    const GLfloat local_X = dx * m[0] + dy * m[1] + dz * m[2];
    const GLfloat local_Y = dx * m[4] + dy * m[5] + dz * m[6];
    const GLfloat local_Z = dx * m[8] + dy * m[9] + dz * m[10];

    const GLfloat dist_XY = sqrt(local_X * local_X + local_Y * local_Y);

    gThetaArmaX = atan2(-local_Y, -local_X) * 180.0 / M_PI;
    if (gThetaArmaX > 60)
        gThetaArmaX = 60;
    if (gThetaArmaX < -60)
        gThetaArmaX = -60;
    gThetaArmaY = -atan2(local_Z, dist_XY) * 180.0 / M_PI;
    if (gThetaArmaY > 60)
        gThetaArmaX = 60;
    if (gThetaArmaY < -60)
        gThetaArmaX = -60;
}

void Inimigo::Roda_inimigo(GLfloat theta, GLfloat time)
{
    gThetaInimigo += theta * time;
}

void Inimigo::Atualiza_posicao(GLfloat x, GLfloat y)
{
    gX = x;
    gY = y;
}

bool Inimigo::Atingido(Tiro *tiro)
{
    return false;
}

void Inimigo::aplica_matriz_base_arma()
{
    if (!inimigo_mesh || mov_andar < 0 || mov_andar >= (int)inimigo_mesh->vecMeshes.size())
    {
        return;
    }
    if (inimigo_mesh->vecMeshes[mov_andar].empty())
    {
        return;
    }

    glTranslatef(gX, gY, 0.0f);
    glRotatef(gThetaInimigo, 0.0f, 0.0f, 1.0f);
    glScalef(10.0f, 10.0f, 10.0f);
    glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);

    mesh &mesh_atual = retorna_mesh_inimigo();

    ChangeCoordSys(
        mesh_atual.vertsPos[pontoArmaAponta].x,
        mesh_atual.vertsPos[pontoPosicaoArma].y,
        mesh_atual.vertsPos[pontoArmaAponta].z,
        mesh_atual.vertsPos[pontoPosicaoArma].x,
        mesh_atual.vertsPos[pontoPosicaoArma].y,
        mesh_atual.vertsPos[pontoPosicaoArma].z,
        0.0f, 1.0f, 0.0f);
}

void Inimigo::aplica_matriz_arma()
{
    aplica_matriz_base_arma();

    glRotatef(gThetaArmaX, 0.0f, 0.0f, 1.0f);  // horizontal
    glRotatef(-gThetaArmaY, 0.0f, 1.0f, 0.0f); // vertical
    glRotatef(-90.0f, 0.0f, 0.0f, 1.0f);       // alinhamento fixo do .obj da arma

    glTranslatef(0.0f, 0.0f, 2.0f);
    glScalef(.4f, .4f, .4f);
}

void Inimigo::obtem_matriz_arma(GLfloat m[16], int i_arma, float offX, float offY, float offZ)
{
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    aplica_matriz_arma();

    if (arma_mesh)
    {
        glTranslatef(
            arma_mesh->vertsPos[i_arma].x + offX,
            arma_mesh->vertsPos[i_arma].y + offY,
            arma_mesh->vertsPos[i_arma].z + offZ);
    }

    glGetFloatv(GL_MODELVIEW_MATRIX, m);
    glPopMatrix();
}

void Inimigo::Atualiza_animacao(GLfloat time_diference, int dir)
{
    if (!inimigo_mesh || mov_andar < 0 || mov_andar >= (int)inimigo_mesh->vecMeshes.size())
    {
        return;
    }

    int total_frames = (int)inimigo_mesh->vecMeshes[mov_andar].size();
    if (total_frames <= 1)
    {
        return;
    }

    // Sem animacao de idle: se dir == 0, pausa no frame atual
    if (dir == 0)
    {
        tempo_anim = 0.0f;
        return;
    }

    int passo = (dir > 0) ? 1 : -1;

    tempo_anim += time_diference;
    while (tempo_anim >= duracao_frames)
    {
        tempo_anim -= duracao_frames;
        frame_atual += passo;

        if (frame_atual >= total_frames)
        {
            frame_atual = 0;
        }
        else if (frame_atual < 0)
        {
            frame_atual = total_frames - 1;
        }
    }
}

Tiro *Inimigo::Atira(float vel, mesh *tiro_mesh, GLuint textura)
{
    GLfloat m[16];
    int i_ponta_cano = 329;
    obtem_matriz_arma(m, i_ponta_cano, 0.0f, -2.0f, 0.0f);

    float x0 = m[12];
    float y0 = m[13];
    float z0 = m[14];

    float dx = -m[4];
    float dy = -m[5];
    float dz = -m[6];

    float norm = sqrt(dx * dx + dy * dy + dz * dz);
    if (norm > 0.0f)
    {
        dx /= norm;
        dy /= norm;
        dz /= norm;
    }

    Tiro *t = new Tiro(x0, y0, z0, dx, dy, dz, vel, tiro_mesh);
    t->atribui_textura(textura);
    return t;
}

void Inimigo::Desenha_circulo_colisao(GLfloat raio)
{
    int segmentos = 36;

    glPushAttrib(GL_ENABLE_BIT | GL_LINE_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 0.0f); // Amarelo para diferenciar do jogador
    glLineWidth(2.0f);

    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < segmentos; i++)
    {
        float angulo = 2.0f * M_PI * i / segmentos;
        float cx = raio * cos(angulo);
        float cy = raio * sin(angulo);
        glVertex3f(cx, cy, 0.2f);
    }
    glEnd();

    glPopAttrib();
}
