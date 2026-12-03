#include "jogador.h"

void Jogador::Desenha_personagem(float gX, float gY, float gThetaJogador, float raioCorpo, float altura, GLuint textura_jogador)
{
    glPushMatrix();

    // glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textura_jogador);

    glRotatef(90, 0.0f, 0.0f, 1.0f);
    glRotatef(90, 1.0f, 0.0f, 0.0f);

    jogador_mesh.drawCurrent(); // Desenha o modelo 3D

    glDisable(GL_TEXTURE_2D);
    // glEnable(GL_LIGHTING);
    glPopMatrix();
}

void Jogador::Desenha_arma(float gThetaArmaX, float gThetaArmaY, float raioCorpo, GLuint textura_arma)
{
    glPushMatrix();

    GLfloat mat_arma[] = {0.5f, 0.5f, 0.5f, 1.0f};          // Cor cinza para a arma
    GLfloat mat_specular_arma[] = {0.8f, 0.8f, 0.8f, 1.0f}; // Cor branca
    GLfloat mat_shininess_arma[] = {50.0f};

    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_arma);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular_arma);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess_arma);

    glRotatef(gThetaArmaX, 0.0, 0.0, 1.0);
    glRotatef(gThetaArmaY, 0.0, 1.0, 0.0);
    glRotatef(-90.0f, 0.0f, 0.0f, 1.0f);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textura_arma);
    // glScalef(6.0f, 6.0f, 6.0f);
    arma_mesh.draw(); // Desenha o modelo 3D da arma
    glDisable(GL_TEXTURE_2D);

    glPopMatrix();
}

void Jogador::Desenha_jogador(float gX, float gY, float gThetaArmaX, float gThetaArmaY, float gThetaJogador, float raioCorpo, float altura, GLuint textura_jogador, GLuint textura_arma)
{
    // personagem
    glPushMatrix();
    glTranslatef(gX, gY, 0.2f);
    // Desenha_circulo_colisao(raioCorpo);
    glRotatef(gThetaJogador, 0.0f, 0.0f, 1.0f);

    Desenha_personagem(gX, gY, gThetaJogador, raioCorpo, altura, textura_jogador);
    glPopMatrix();

    // Arma e camera juntas
    if (jogador_mesh.currentMovID != mov_danca)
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
        arma_mesh.draw();
        glDisable(GL_TEXTURE_2D);

        glPopAttrib();
        glPopMatrix();
    }
}

void Jogador::Mira_vertical(GLfloat angulo)
{
    if (angulo > 30.0f)
        angulo = 30.0f;
    else if (angulo < -30.0f)
        angulo = -30.0f;
    gThetaArmaY = angulo;
}

void Jogador::Mira_horizontal(GLfloat angulo)
{
    if (angulo > 30.0f)
        angulo = 30.0f;
    else if (angulo < -30.0f)
        angulo = -30.0f;
    gThetaArmaX = angulo;
}

void Jogador::Roda_jogador(GLfloat theta, GLfloat time)
{
    gThetaJogador += theta * time;
}

void Jogador::Move(GLfloat dir, GLfloat time, GLfloat limite_largura, GLfloat limite_altura)
{
    float radiano = (gThetaJogador)*M_PI / 180.0f;

    float proximo_x = gX + cos(radiano) * velocidade * dir * time;
    float proximo_y = gY + sin(radiano) * velocidade * dir * time;

    // testa a parede (Eixo X)
    if ((proximo_x - raioCorpo > 0) && (proximo_x + raioCorpo < limite_largura))
    {
        gX = proximo_x;
    }

    // testa a parede (Eixo Y)
    if ((proximo_y - raioCorpo > 0) && (proximo_y + raioCorpo < limite_altura))
    {
        gY = proximo_y;
    }
}

void Jogador::jogador_anda_lado(GLfloat dir, GLfloat time, GLfloat limite_largura, GLfloat limite_altura)
{
    float radiano = (gThetaJogador - 90.0f) * M_PI / 180.0f;

    float proximo_x = gX + cos(radiano) * velocidade * dir * time;
    float proximo_y = gY + sin(radiano) * velocidade * dir * time;

    // testa a parede (Eixo X)
    if ((proximo_x - raioCorpo > 0) && (proximo_x + raioCorpo < limite_largura))
    {
        gX = proximo_x;
    }

    // testa a parede (Eixo Y)
    if ((proximo_y - raioCorpo > 0) && (proximo_y + raioCorpo < limite_altura))
    {
        gY = proximo_y;
    }
}

bool Jogador::Atingido(Tiro *tiro)
{
    float x_t = 0, y_t = 0, z_t;
    tiro->GetPos(x_t, y_t, z_t);
    float raio_tiro = tiro->Obtem_raio();

    if (x_t + raio_tiro < gX - (altura / 2.0f) + 2.0f || x_t - raio_tiro > gX + (raioCorpo / 2.0f) + 2.0f)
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

void Jogador::aplica_matriz_arma()
{
    int pontoPosicaoArma = 879;
    int pontoArmaAponta = 2762;

    glTranslatef(gX, gY, 0.0f);
    glRotatef(gThetaJogador, 0.0f, 0.0f, 1.0f);
    glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
    glRotatef(90.0f, 1.0f, 0.0f, .0f);

    mesh &mesh_atual = retorna_mesh_jogador();

    ChangeCoordSys(
        mesh_atual.vertsPos[pontoArmaAponta].x,
        mesh_atual.vertsPos[pontoPosicaoArma].y,
        mesh_atual.vertsPos[pontoArmaAponta].z,
        mesh_atual.vertsPos[pontoPosicaoArma].x,
        mesh_atual.vertsPos[pontoPosicaoArma].y,
        mesh_atual.vertsPos[pontoPosicaoArma].z,
        0.0f, 1.0f, .0f);

    if (jogador_mesh.currentMovID == mov_idle)
    {
        glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
    }

    glRotatef(gThetaArmaX, 0.0f, 0.0f, 1.0f);  // horizontal
    glRotatef(-gThetaArmaY, 0.0f, 1.0f, 0.0f); // vertical
    glRotatef(90.0f, 0.0f, 0.0f, 1.0f);        // alinhamento fixo do .obj da arma

    glScalef(4.0f, 4.0f, 4.0f);
}

void Jogador::obtem_matriz_arma(GLfloat m[16], int i_arma, float offX, float offY, float offZ)
{
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    aplica_matriz_arma();

    // Vai para o topo da própria arma
    glTranslatef(
        arma_mesh.vertsPos[i_arma].x + offX,
        arma_mesh.vertsPos[i_arma].y + offY,
        arma_mesh.vertsPos[i_arma].z + offZ);

    glGetFloatv(GL_MODELVIEW_MATRIX, m);
    glPopMatrix();
}

void Jogador::Atualiza_aniamcao(GLfloat time_diference, int dir, int dancando, int andando_lado)
{
    int mov_alvo;
    int passo;

    if (dancando)
    {
        mov_alvo = mov_danca;
        passo = 1;
    }
    else if (andando_lado != 0)
    {
        mov_alvo = mov_andar_lado;
        passo = andando_lado;
    }
    else if (dir == 0)
    {
        mov_alvo = mov_idle;
        passo = 1;
    }
    else
    {
        mov_alvo = mov_andar;
        passo = dir;
    }

    // reinicia o frame na transição de estado
    if (jogador_mesh.currentMovID != mov_alvo)
    {
        jogador_mesh.drawInit(mov_alvo);
        tempo_anim = 0.0f;
    }

    int total_frames = (int)jogador_mesh.vecMeshes[jogador_mesh.currentMovID].size();
    if (total_frames <= 1)
    {
        return;
    }

    tempo_anim += time_diference;
    while (tempo_anim >= duracao_frames)
    {
        tempo_anim -= duracao_frames;
        jogador_mesh.currentFrame += passo;

        if (jogador_mesh.currentFrame >= total_frames)
        {
            jogador_mesh.currentFrame = 0;
        }
        else if (jogador_mesh.currentFrame < 0)
        {
            jogador_mesh.currentFrame = total_frames - 1;
        }
    }
}

Tiro *Jogador::Atira(float vel, mesh *tiro_mesh, GLuint textura)
{
    GLfloat m[16];
    int i_ponta_cano = 329; // 359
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

void Jogador::Desenha_circulo_colisao(GLfloat raio)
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
        glVertex3f(raio * cos(angulo), raio * sin(angulo), 0);
    }
    glEnd();

    // Círculo do topo
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < segmentos; i++)
    {
        float angulo = 2.0f * M_PI * i / segmentos;
        glVertex3f(raio * cos(angulo), raio * sin(angulo), altura);
    }
    glEnd();

    // Linhas verticais (12 arestas ao redor do cilindro)
    glBegin(GL_LINES);
    for (int i = 0; i < segmentos; i += 3)
    {
        float angulo = 2.0f * M_PI * i / segmentos;
        float cx = raio * cos(angulo);
        float cy = raio * sin(angulo);
        glVertex3f(cx, cy, 0);
        glVertex3f(cx, cy, altura);
    }

    glPopAttrib();
}
