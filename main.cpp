#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include "src/jogador.h"
#include "src/camera.h"
#include "configuracoes.h"
#include "src/imageloader.h"
#include "src/cenario.h"
#include "src/objloader.h"
#include "src/barril.h"
#include <memory>
#include <array>
#include <time.h>
#include "src/inimigo.h"

#define QTD_TIROS 25

// Key status
int keyStatus[256];

// texturs
GLuint textura_fundo;
GLuint textura_chao;
GLuint textura_borda;
GLuint textura_jogador;
GLuint textura_arma;
GLuint textura_tiro;
GLuint textura_barril;
GLuint textura_inimigo;
GLuint textura_inimigo2;

GLUquadric *quad_ceu = gluNewQuadric();

// XML info
Jogo informacoes_jogo = ler_configuracoes();
int tamanho_janela = 500;

// jogador
char *jogador_mesh_path = "obj/bob_esponja/idle/idle####.obj";
int qtd_frames_idle = 60;
char *jogador_mesh_path_andar = "obj/bob_esponja/andar/Andar####.obj";
char *jogador_mesh_path_andar_lado = "obj/bob_esponja/andando_lado/anda_lado####.obj";
int qtd_frames_andar_lado = 44;

int qtd_frames_andar = 30;
char *arma_mesh_path = "obj/arma/arma.obj";
// danca
char *danca1_mesh_path = "obj/bob_esponja/danca1/hiphop####.obj";
int qtd_frames_danca1 = 143;

// inmigo1
char *inimigo_mesh_path_andar = "obj/patrick/andar/andar####.obj";
meshes inimigo_mesh;
int mov_inimigo_andar = 0;
int i_olho_inimigo = 542;

// danca
meshes inimigo_danca_mesh;
char *danca2_mesh_path = "obj/patrick/danca1/hiphop####.obj";
int qtd_frames_danca2 = 143;

// inimigo2
char *inimigo2_mesh_path_andar = "obj/picadinho/andando/andando####.obj";
meshes inimigo2_mesh;
int mov_inimigo2_andar = 0;
int i_olho_inimigo2 = 542; // ver

// barris
int maximo_barris = (informacoes_jogo.arena.altura / 2) / informacoes_jogo.barril.altura;
std::vector<std::unique_ptr<Barril>> barril;
float tempo_ultimo_barril = 0;
int qtd_barris = informacoes_jogo.barril.nParaGanhar;
int barris_destruidos = 0;
char *barril_mesh_path = "obj/barril/Barril.obj";
mesh barril_mesh;

// tiro
char *tiro_mesh_path = "obj/amburg/krabbypatty.obj";
std::array<std::unique_ptr<Tiro>, QTD_TIROS> tiro;
std::array<std::unique_ptr<Tiro>, QTD_TIROS> tiro_inimigo;
mesh tiro_mesh;

Jogador jogador(informacoes_jogo.jogador.raioCorpo, informacoes_jogo.jogador.altura,
                informacoes_jogo.jogador.velocidade, jogador_mesh_path,
                qtd_frames_idle, jogador_mesh_path_andar, qtd_frames_andar, jogador_mesh_path_andar_lado, qtd_frames_andar_lado, danca1_mesh_path, qtd_frames_danca1, arma_mesh_path);
// camera olho
int i_olho = 3020;
int i_olho_frente = 3233;
// ccamera arma
int arma = 141;
int arma_frente = 315;

// camera
GLfloat camera_x = 0;
GLfloat camera_y = 0;
GLfloat camera_z = informacoes_jogo.jogador.altura;
Camera camera(camera_x, camera_y, camera_z, jogador.Obtem_x(), jogador.Obtem_y(), informacoes_jogo.jogador.altura);

GLfloat camera_x2 = 0;
GLfloat camera_y2 = 0;
GLfloat camera_z2 = informacoes_jogo.inimigo.altura;
Camera camera_inimigo(camera_x2, camera_y2, camera_z2, 0, 0, 0);

// luz noite pos
GLfloat pos_x;
GLfloat pos_y;
GLfloat pos_z;

// posição mouse
int last_mouse_x = 250; // Começa no meio da tela (500/2)
int last_mouse_y = 450;
int button_down = 0;

// Ângulos da arma relativos ao corpo do jogador
float arma_angulo_horizontal = 0.0f;
float arma_angulo_vertical = 0.0f;
float sensibilidade = 0.5f;

// incrementos
float inc_theta = 0.1;
float inc = 0.01;
int anda_lado = 0;

// comandos
int pause = 1;
int imortal = 1;
int jogando = 0;
int noite = -1;
int flag_mudanca_tempo = 0;
int venceu = 0;
int perdeu = 0;
int reiniciar = 0;

GLuint LoadTextureRAW(const char *filename)
{

    GLuint texture;

    Image *image = loadBMP(filename);

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    //    glTexEnvf( GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE,GL_REPLACE );
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D,               // Always GL_TEXTURE_2D
                 0,                           // 0 for now
                 GL_RGB,                      // Format OpenGL uses for image
                 image->width, image->height, // Width and height
                 0,                           // The border of the image
                 GL_RGB,                      // GL_RGB, because pixels are stored in RGB format
                 GL_UNSIGNED_BYTE,            // GL_UNSIGNED_BYTE, because pixels are stored
                                              // as unsigned numbers
                 image->pixels);              // The actual pixel data
    delete image;

    return texture;
}

void desenha_circulo(float pos_x, float pos_y, float raio, int num_segments)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(pos_x, pos_y); // centro
    for (int i = 0; i <= num_segments; i++)
    {
        float angle = 2.0f * M_PI * i / num_segments;
        float x = raio * cos(angle);
        float y = raio * sin(angle);
        glVertex2f(pos_x + x, pos_y + y);
    }
    glEnd();
}

void desenha_mini_map()
{
    float tam_map = tamanho_janela / 4;

    int pos_x = tamanho_janela - tam_map - 10;
    int pos_y = 10;

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_VIEWPORT_BIT | GL_COLOR_BUFFER_BIT | GL_LINE_BIT);

    glViewport(pos_x, pos_y, tam_map, tam_map);

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(-2.0, informacoes_jogo.arena.largura + 2.0, -2.0, informacoes_jogo.arena.altura + 2.0, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // fundo trasnparent
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(1.0f, 1.0f, 1.0f, 0.05f);
    glBegin(GL_QUADS);
    glVertex2f(.0, .0);
    glVertex2f(informacoes_jogo.arena.largura, .0);
    glVertex2f(informacoes_jogo.arena.largura, informacoes_jogo.arena.altura);
    glVertex2f(0, informacoes_jogo.arena.altura);
    glEnd();

    // borda
    glColor3f(1.0f, 1.0f, 1.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(0, 0);
    glVertex2f(informacoes_jogo.arena.largura, 0);
    glVertex2f(informacoes_jogo.arena.largura, informacoes_jogo.arena.altura);
    glVertex2f(0, informacoes_jogo.arena.altura);
    glEnd();

    // jogador
    glColor3f(.0f, 1.0f, 0.0f);
    desenha_circulo(jogador.Obtem_x(), jogador.Obtem_y(), jogador.Obtem_raio(), 20);

    // barris
    glColor3f(1.0f, 0.0f, 0.0f);
    for (const auto &b : barril)
    {
        if (b)
        {
            desenha_circulo(b->Obtem_x(), b->Obtem_y(), informacoes_jogo.barril.largura / 2.0f, 20);
        }
    }

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glPopAttrib();
}

void init()
{
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glShadeModel(GL_FLAT);
    glEnable(GL_CULL_FACE);
    glEnable(GL_LIGHTING);

    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);
    glEnable(GL_LIGHT2);

    glEnable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_NORMALIZE);

    /// luz1
    GLfloat lightAmbient[] = {0.8f, 0.8f, 0.8f, 1.0f};
    GLfloat lightDiffuse[] = {0.85f, 0.85f, 0.85f, 1.0f};
    GLfloat lightSpecular[] = {0.10f, 0.10f, 0.10f, 1.0f};

    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecular);

    // luz2
    GLfloat light1Ambient[] = {0.0f, 0.0f, 0.0f, 1.0f};
    GLfloat light1Diffuse[] = {0.45f, 0.45f, 0.45f, 1.0f};
    GLfloat light1Specular[] = {0.0f, 0.0f, 0.0f, 1.0f};

    glLightfv(GL_LIGHT1, GL_AMBIENT, light1Ambient);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, light1Diffuse);
    glLightfv(GL_LIGHT1, GL_SPECULAR, light1Specular);

    // luz 3, lanterna
    GLfloat light2Ambient[] = {0.0f, 0.0f, 0.0f, 1.0f};
    GLfloat light2Diffuse[] = {1.0f, 0.9f, 0.7f, 1.0f};
    GLfloat light2Specular[] = {0.8f, 0.8f, 0.8f, 1.0f};

    glLightfv(GL_LIGHT2, GL_AMBIENT, light2Ambient);
    glLightfv(GL_LIGHT2, GL_DIFFUSE, light2Diffuse);
    glLightfv(GL_LIGHT2, GL_SPECULAR, light2Specular);

    glLightf(GL_LIGHT2, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT2, GL_LINEAR_ATTENUATION, .0015f);
    // glLightf(GL_LIGHT2, GL_QUADRATIC_ATTENUATION, .0005f);

    // cone de luz
    glLightf(GL_LIGHT2, GL_SPOT_CUTOFF, 15.0f);
    glLightf(GL_LIGHT2, GL_SPOT_EXPONENT, 25.0f);

    GLfloat matPadrao[] = {1.0f, 1.0f, 1.0f, 1.0f};
    GLfloat matSemBrilho[] = {.0f, .0f, .0f, 1.0f};
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, matPadrao);
    glMaterialfv(GL_FRONT, GL_SPECULAR, matSemBrilho);

    // texturas
    textura_fundo = LoadTextureRAW("image/fundo.bmp");
    textura_chao = LoadTextureRAW("image/chao.bmp");
    textura_borda = LoadTextureRAW("image/borda.bmp");
    textura_tiro = LoadTextureRAW("obj/amburg/amburg.bmp");
    textura_jogador = LoadTextureRAW("obj/bob_esponja/chr_sb05.bmp");
    textura_arma = LoadTextureRAW("obj/arma/arma.bmp");
    textura_barril = LoadTextureRAW("obj/barril/barril.bmp");
    textura_inimigo = LoadTextureRAW("obj/patrick/patrick.bmp");
    textura_inimigo2 = LoadTextureRAW("obj/picadinho/picadinho.bmp");

    jogador.atribui_textura_jogador(textura_jogador);
    jogador.atribui_textura_arma(textura_arma);

    tiro_mesh.loadMesh(tiro_mesh_path);
    barril_mesh.loadMesh(barril_mesh_path);
    inimigo_mesh.loadMeshAnim(inimigo_mesh_path_andar, qtd_frames_andar);
    inimigo2_mesh.loadMeshAnim(inimigo2_mesh_path_andar, qtd_frames_andar);
    inimigo_danca_mesh.loadMeshAnim(danca2_mesh_path, qtd_frames_danca2);

    quad_ceu = gluNewQuadric();
    gluQuadricTexture(quad_ceu, GL_TRUE);
    gluQuadricOrientation(quad_ceu, GLU_INSIDE);

    glViewport(0, 0, tamanho_janela,
               tamanho_janela);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(50,
                   (GLfloat)tamanho_janela / (GLfloat)tamanho_janela,
                   0.05 /*near*/, 800 /*far*/);
}

void RasterChars(GLfloat x, GLfloat y, GLfloat z, const char *text, double r, double g, double b)
{
    glPushAttrib(GL_ENABLE_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_DEPTH_TEST);

    glColor3f(r, g, b);
    glRasterPos3f(x, y, z);
    for (const char *c = text; *c != '\0'; c++)
    {
        glutBitmapCharacter(GLUT_BITMAP_9_BY_15, *c);
    }

    glPopAttrib();
}

void PrintText(GLfloat x, GLfloat y, GLfloat z, const char *text, double r, double g, double b)
{

    glMatrixMode(GL_PROJECTION);

    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, 1, 0, 1, -1, 1);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    RasterChars(x, y, .0f, text, r, g, b);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

void keyup(unsigned char key, int x, int y)
{
    keyStatus[(int)(key)] = 0;
    glutPostRedisplay();
}

void mouseMotion(int x, int y)
{
    if (button_down == 1 && camera.get_modo_atual() == 3)
    {
        camera.rotaciona_terceira_pesssoa(x - last_mouse_x, y - last_mouse_y);
    }
    float dx = x - last_mouse_x;
    float dy = y - last_mouse_y;

    last_mouse_x = x;
    last_mouse_y = y;

    arma_angulo_horizontal -= dx * sensibilidade;
    arma_angulo_vertical -= dy * sensibilidade;

    jogador.Mira_horizontal(arma_angulo_horizontal);
    jogador.Mira_vertical(arma_angulo_vertical);

    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y)
{
    if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN)
    {
        printf("Mouse click at (%d, %d)\n", x, y);
        button_down = 1;
    }
    if (button == GLUT_RIGHT_BUTTON && state == GLUT_UP)
    {
        button_down = 0;
    }

    // atirar
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        for (auto &t : tiro)
        {
            if (t == nullptr)
            {
                t.reset(jogador.Atira(informacoes_jogo.inimigo.velocidadeTiro, &tiro_mesh, textura_tiro));
                break;
            }
        }
    }

    glutPostRedisplay();
}

void desenha_mundo()
{
    if (noite == -1)
    {
        // dia
        glEnable(GL_LIGHT0);
        glEnable(GL_LIGHT1);
        glDisable(GL_LIGHT2);

        GLfloat dia[] = {0.2f, 0.2f, 0.2f, 1.0f};
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, dia);

        GLfloat light_position[] = {-0.30, -0.70, 1.0, 0.0};
        glLightfv(GL_LIGHT0, GL_POSITION, light_position);

        GLfloat light1_position[] = {0.30, 0.70, 0.6, 0.0};
        glLightfv(GL_LIGHT1, GL_POSITION, light1_position);
    }
    else
    {
        // noite
        glDisable(GL_LIGHT0);
        glDisable(GL_LIGHT1);
        glEnable(GL_LIGHT2);

        GLfloat amb_noite[] = {0.05f, 0.05f, 0.08f, 1.0f};
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, amb_noite);

        GLfloat m_arma[16];
        int i_ponta_arma = 329;

        jogador.obtem_matriz_arma(m_arma, i_ponta_arma, 0.0, -2.0f, .0f);

        GLfloat light2_position[] = {m_arma[12], m_arma[13], m_arma[14], 1.0f};

        float dx = -m_arma[4];
        float dy = -m_arma[5];
        float dz = -m_arma[6];

        float norm = sqrt(dx * dx + dy * dy + dz * dz);
        if (norm > 0.0f)
        {
            dx /= norm;
            dy /= norm;
            dz /= norm;
        }

        GLfloat light2_dir[] = {dx, dy, dz};
        glLightfv(GL_LIGHT2, GL_POSITION, light2_position);
        glLightfv(GL_LIGHT2, GL_SPOT_DIRECTION, light2_dir);
    }

    Desenha_cena(textura_chao, textura_borda, textura_fundo, quad_ceu, noite, informacoes_jogo.arena.largura, informacoes_jogo.arena.altura);

    for (const auto &b : barril)
    {
        if (b)
            b->Desenha(noite);
    }

    for (auto &t : tiro)
    {
        if (t)
        {
            t->Desenha();
        }
    }

    for (auto &t : tiro_inimigo)
    {
        if (t)
        {
            t->Desenha();
        }
    }

    jogador.Desenha();
}

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glViewport(0, 0, tamanho_janela, tamanho_janela);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(50, (GLfloat)tamanho_janela / (GLfloat)tamanho_janela, 0.05 /*near*/, 800 /*far*/);

    GLfloat m_arma[16];
    jogador.obtem_matriz_arma(m_arma, arma, 0.0f, 0.0f, 0.2f); // 0.01

    camera.atualizar(camera_x, camera_y, camera_z, jogador.Obtem_angulo(), jogador.retorna_mesh_jogador(), jogador.retorna_mesh_arma(),
                     i_olho, i_olho_frente, m_arma);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    camera.aplicar();

    desenha_mundo();

    if (!jogando)
    {
        PrintText(.33, .5, 0, "Aperte [J] para jogar", .0f, .0f, .0f);
    }
    else
    {

        PrintText(0.05, 0.97, 0, "Barris restantes: ", 1.0f, 1.0f, 1.0f);
        PrintText(0.4, 0.97, 0, std::to_string(qtd_barris).c_str(), 1.0f, 1.0f, 1.0f);

        PrintText(0.05, 0.94, 0, "Barris destruidos: ", 1.0f, 1.0f, 1.0f);
        PrintText(0.4, 0.94, 0, std::to_string(barris_destruidos).c_str(), 1.0f, 1.0f, 1.0f);
    }

    desenha_mini_map();

    if (venceu == 1)
    {
        PrintText(.33, .7, 0, "Parabens, voce ganhou!", 1.0f, 1.0f, 1.0f);
        PrintText(.33, .65, 0, "Aperte R para reiniciar", 1.0f, 1.0f, 1.0f);
        pause = -1;
    }
    else if (perdeu == 1)
    {
        PrintText(.4, .7, 0, "Game Over", 1.0f, 1.0f, 1.0f);
        PrintText(.33, .65, 0, "Aperte R para reiniciar", 1.0f, 1.0f, 1.0f);
    }

    // visao inimigo
    int altura_visao_inimigo = 200;
    glViewport(0, tamanho_janela, tamanho_janela, altura_visao_inimigo);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(50, (GLfloat)tamanho_janela / (GLfloat)altura_visao_inimigo, 0.05, 800);

    Inimigo *i = nullptr;
    int prox = 9999;
    for (const auto &b : barril)
    {
        if (b && b.get()->Obtem_inimigo())
        {
            if (b.get()->Obtem_inimigo()->Obtem_y() < prox)
            {
                prox = b.get()->Obtem_inimigo()->Obtem_y();
                i = b.get()->Obtem_inimigo();
            }
        }
    }
    if (i)
    {
        float x = i->Obtem_x();
        float y = i->Obtem_y();
        float z = informacoes_jogo.inimigo.altura + informacoes_jogo.barril.altura;
        if(noite == 1)
        {
            y -= 18;
            z -= 5;

        }
        else{
            y -= 5;
        }
        camera_inimigo.atualiza_camera_alvo(x, y, z, jogador.Obtem_x(), jogador.Obtem_y(), informacoes_jogo.jogador.altura);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        camera_inimigo.aplicar();

        desenha_mundo();
    }
    else
    {
        PrintText(.4, .5, 0, "Out of order", 1.0f, 1.0f, 1.0f);
    }

    glutSwapBuffers();
}

void keyPress(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'j':
    case 'J':
        jogando = 1;
        break;
    case '1':
        camera.mudar_camera(1);
        break;
    case '2':
        camera.mudar_camera(2);
        break;
    case '3':
        camera.mudar_camera(3);
        break;
    case 'r':
    case 'R':
        if (venceu == 1 || perdeu == 1)
        {
            reiniciar = 1;
        }
        break;
    case 'p':
    case 'P':
        pause *= -1;
        break;
    case 'n':
    case 'N':
        noite *= -1;
        break;
    case 'i':
    case 'I':
        imortal *= -1;
        break;
    case 'a':
    case 'A':
        keyStatus[(int)('a')] = 1;
        break;
    case 'd':
    case 'D':
        keyStatus[(int)('d')] = 1;
        break;
    case 'w':
    case 'W':
        keyStatus[(int)('w')] = 1;
        break;
    case 's':
    case 'S':
        keyStatus[(int)('s')] = 1;
        break;
    case 'q':
    case 'Q':
        keyStatus[(int)('q')] = 1;
        break;
    case 'e':
    case 'E':
        keyStatus[(int)('e')] = 1;
        break;
    case '+':
        camera.alterar_zoom(-10.0f, informacoes_jogo.jogador.raioCorpo, informacoes_jogo.arena.largura); // Aproxima (diminui o raio)
        break;
    case '-':
        camera.alterar_zoom(10.0f, informacoes_jogo.jogador.raioCorpo, informacoes_jogo.arena.largura); // Afasta (aumenta o raio)
        break;
    case 27:
        exit(0);
    }

    glutPostRedisplay();
}

void idle()
{
    // correção de tempo
    static GLdouble previous_time = glutGet(GLUT_ELAPSED_TIME);
    GLdouble current_time, time_diference;
    // Pega o tempo que passou do inicio da aplicacao
    current_time = glutGet(GLUT_ELAPSED_TIME);
    time_diference = current_time - previous_time;
    previous_time = current_time;

    int dir_anim = 0;
    camera_x = jogador.Obtem_x();
    camera_y = jogador.Obtem_y();

    if (reiniciar == 1 && (venceu == 1 || perdeu == 1))
    {

        reiniciar = 0;
        venceu = 0;
        perdeu = 0;
        jogando = 0;
        pause = 1;
        qtd_barris = informacoes_jogo.barril.nParaGanhar;
        barris_destruidos = 0;

        for (auto &b : barril)
        {
            if (b)
            {
                Inimigo *i = b.get()->Obtem_inimigo();
                if (i)
                {
                    i->para_danca();
                }
            }
        }
        barril.clear();
        barril.resize(maximo_barris);
        for (auto &t : tiro)
        {
            t.reset();
        }
        for (auto &t : tiro_inimigo)
        {
            t.reset();
        }

        jogador.reseta_posicao(100, 100);
    }

    // comando para começar o jogo
    if (jogando)
    {
        if (pause == 1)
        {

            // cria barril
            if ((tempo_ultimo_barril + 3000 < current_time))
            {
                for (auto &b : barril)
                {
                    if (b == nullptr)
                    {
                        float x = rand() % ((int)informacoes_jogo.arena.largura - (int)informacoes_jogo.barril.largura);
                        if (x - informacoes_jogo.barril.largura / 2 < 0)
                        {
                            x = informacoes_jogo.barril.largura / 2;
                        }
                        if (rand() % 2 == 0)
                        {
                            Inimigo *inimigo = new Inimigo(x, informacoes_jogo.arena.altura - informacoes_jogo.inimigo.raioCorpo, informacoes_jogo.inimigo.raioCorpo, informacoes_jogo.inimigo.altura,
                                                           informacoes_jogo.barril.velocidade, &inimigo_mesh, &inimigo2_mesh, &inimigo_danca_mesh, &jogador.retorna_mesh_arma(), 0);
                            inimigo->atribui_textura_arma(textura_arma);
                            inimigo->atribui_textura_inimigo(textura_inimigo);
                            inimigo->atribui_textura_inimigo2(textura_inimigo2);
                            inimigo->definir_vertices_arma(7166, 7155);
                            b.reset(new Barril(informacoes_jogo.barril, x, informacoes_jogo.arena.altura, inimigo, &barril_mesh));
                            b.get()->atribui_textura_barril(textura_barril);
                        }
                        else
                        {
                            // sem inimigo
                            b.reset(new Barril(informacoes_jogo.barril, x, informacoes_jogo.arena.altura, nullptr, &barril_mesh));
                            b.get()->atribui_textura_barril(textura_barril);
                        }

                        tempo_ultimo_barril = current_time;

                        break;
                    }
                }
            }

            // barril
            for (auto &b : barril)
            {
                if (b)
                {
                    // move barril
                    b->Move(inc, time_diference, informacoes_jogo.arena.largura, informacoes_jogo.arena.altura);
                    // verifica colisao barril - jogador
                    if (b.get()->Obtem_y() < -10)
                    {
                        b.reset();
                        continue;
                    }
                    if (imortal == 1)
                    {
                        if (b->Atingiu(jogador))
                        {
                            perdeu = 1;
                        }
                    }
                    // inimigo atira
                    Inimigo *inimigo = b.get()->Obtem_inimigo();
                    if (inimigo)
                    {
                        inimigo->Mira(jogador.Obtem_x(), jogador.Obtem_y(), jogador.obtem_altura() / 2.0f, noite);

                        float tempo_entre_tiros = 1000.0 / informacoes_jogo.inimigo.tirosPorSegundo;
                        float tempo_ultimo_tiro = inimigo->Obtem_ultimoTiro();
                        if (tempo_ultimo_tiro + tempo_entre_tiros < current_time)
                        {
                            for (auto &t : tiro_inimigo)
                            {
                                if (t == nullptr)
                                {
                                    t.reset(inimigo->Atira(informacoes_jogo.inimigo.velocidadeTiro, &tiro_mesh, textura_tiro, noite));
                                    inimigo->altera_ultimoTiro(current_time);
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }

        // chaves de movimento
        if (keyStatus[(int)('w')])
        {
            jogador.Move(inc, time_diference, informacoes_jogo.arena.largura, informacoes_jogo.arena.altura / 2);
            dir_anim = 1;
        }
        if (keyStatus[(int)('s')])
        {
            jogador.Move(-inc, time_diference, informacoes_jogo.arena.largura, informacoes_jogo.arena.altura / 2);
            dir_anim = -1;
        }
        if (keyStatus[(int)('a')])
        {
            jogador.Roda_jogador(inc_theta, time_diference);
        }
        if (keyStatus[(int)('d')])
        {
            jogador.Roda_jogador(-inc_theta, time_diference);
        }
        if (keyStatus[(int)('q')])
        {
            // jogador.Roda_jogador(-inc_theta, time_diference);
            jogador.jogador_anda_lado(-inc, time_diference, informacoes_jogo.arena.largura, informacoes_jogo.arena.altura / 2);
            anda_lado = -1;
        }
        if (keyStatus[(int)('e')])
        {
            // jogador.Roda_jogador(-inc_theta, time_diference);
            jogador.jogador_anda_lado(inc, time_diference, informacoes_jogo.arena.largura, informacoes_jogo.arena.altura / 2);
            anda_lado = 1;
        }

        // tiro inimigo move e colide
        for (auto &t : tiro_inimigo)
        {
            if (t)
            {
                t->Move(time_diference);
                if (imortal == 1)
                {
                    // Trata colisao tiro - jogador
                    if (jogador.Atingido(t.get()))
                    {
                        perdeu = 1;
                        t.reset();
                    }
                }

                if (t && !t->Valido(informacoes_jogo.arena.altura))
                {
                    t.reset();
                }
            }
        }

        // tiro jogador move e colide
        for (auto &t : tiro)
        {
            if (t)
            {
                t->Move(time_diference);

                // Trata colisao tiro - barril
                for (auto &b : barril)
                {
                    if (b)
                    {
                        if (!venceu && !perdeu)
                        {
                            if (b->Atingido(t.get()))
                            {
                                if (b->Obtem_numeroTiros() > 1)
                                {
                                    b->Reduz_numeroTiros();
                                }
                                else
                                {
                                    b.reset();
                                    qtd_barris--;
                                    barris_destruidos++;
                                    if (qtd_barris <= 0)
                                    {
                                        venceu = 1;
                                    }
                                }
                                t.reset();
                                break;
                            }
                        }
                    }
                }

                // colisão inimigo - tiro ?

                if (t && !t->Valido(informacoes_jogo.arena.altura + 10))
                {
                    t.reset();
                }
            }
        }
    }
    if (venceu == 1)
    {
        jogador.Atualiza_aniamcao(time_diference, dir_anim, 1);
    }
    else
    {
        jogador.Atualiza_aniamcao(time_diference, dir_anim, 0, anda_lado);
    }
    if (perdeu == 1)
    {
        pause = -1;
        for (auto &b : barril)
        {
            if (b)
            {
                Inimigo *inimigo = b.get()->Obtem_inimigo();
                if (inimigo)
                {
                    inimigo->danca();
                    inimigo->Atualiza_animacao(time_diference, 1);
                }
            }
        }
    }

    anda_lado = 0;

    glutPostRedisplay();
}

int main(int argc, char **argv)
{
    srand(time(NULL));
    // inicializa barris e inimigos
    barril.resize(maximo_barris);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE |
                        GLUT_RGB |
                        GLUT_DEPTH);
    glutInitWindowSize(tamanho_janela, tamanho_janela + 200);
    glutInitWindowPosition(100, 100);
    glutCreateWindow(argv[0]);
    init();
    glutIdleFunc(idle);
    glutKeyboardFunc(keyPress);
    glutDisplayFunc(display);
    glutPassiveMotionFunc(mouseMotion);
    glutMotionFunc(mouseMotion);
    glutMouseFunc(mouse);
    glutKeyboardUpFunc(keyup);
    glutMainLoop();
    return 0;
}
