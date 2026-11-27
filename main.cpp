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

GLUquadric *quad_ceu = gluNewQuadric();

// XML info
Jogo informacoes_jogo = ler_configuracoes();

// jogador
char *jogador_mesh_path = "obj/bob_esponja/idle/idle####.obj";
int qtd_frames_idle = 60;
char *jogador_mesh_path_andar = "obj/bob_esponja/andar/Andar####.obj";
int qtd_frames_andar = 30;
char *arma_mesh_path = "obj/arma/arma.obj";
// mesh jogador_mesh;

// inmigo
char *inimigo_mesh_path_andar = "obj/patrick/andar/andar####.obj";
meshes inimigo_mesh;
int mov_inimigo_andar = 0;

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
                qtd_frames_idle, jogador_mesh_path_andar, qtd_frames_andar, arma_mesh_path);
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
Camera camera(camera_x, camera_y, camera_z, 0, 0, 0);

// posição mouse
int last_mouse_x = 250; // Começa no meio da tela (500/2)
int last_mouse_y = 250;
int button_down = 0;

// Ângulos da arma relativos ao corpo do jogador
float arma_angulo_horizontal = 0.0f;
float arma_angulo_vertical = 0.0f;
float sensibilidade = 0.5f;

// incrementos
float inc_theta = 0.1;
float inc = 0.01;

// comandos
int pause = 1;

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

void init(int windowSize)
{
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glShadeModel(GL_FLAT);
    glEnable(GL_CULL_FACE);
    glEnable(GL_LIGHTING);

    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);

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

    jogador.atribui_textura_jogador(textura_jogador);
    jogador.atribui_textura_arma(textura_arma);

    tiro_mesh.loadMesh(tiro_mesh_path);
    barril_mesh.loadMesh(barril_mesh_path);
    inimigo_mesh.loadMeshAnim(inimigo_mesh_path_andar, qtd_frames_andar);

    quad_ceu = gluNewQuadric();
    gluQuadricTexture(quad_ceu, GL_TRUE);
    gluQuadricOrientation(quad_ceu, GLU_INSIDE);

    glViewport(0, 0, (GLsizei)windowSize,
               (GLsizei)windowSize);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(50,
                   (GLfloat)windowSize / (GLfloat)windowSize,
                   0.05 /*near*/, 800 /*far*/);
}

void RasterChars(GLfloat x, GLfloat y, GLfloat z, const char *text, double r, double g, double b)
{
    glPushAttrib(GL_ENABLE_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glColor3f(r, g, b);
    glRasterPos3f(x, y, z);
    const char *tmpStr;
    tmpStr = text;
    while (*tmpStr)
    {
        glutBitmapCharacter(GLUT_BITMAP_9_BY_15, *tmpStr);
        tmpStr++;
    }
    glPopAttrib();
}

void PrintText(GLfloat x, GLfloat y, const char *text, double r, double g, double b)
{

    glMatrixMode(GL_PROJECTION);

    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, 1, 0, 1, -1, 1);
    RasterChars(x, y, 0, text, r, g, b);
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

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT);

    // glMatrixMode(GL_MODELVIEW);
    // glLoadIdentity();

    GLfloat m_arma[16];
    jogador.obtem_matriz_arma(m_arma, arma, 0.0f, 0.0f, 0.2f); // 0.01

    camera.atualizar(camera_x, camera_y, camera_z, jogador.Obtem_angulo(), jogador.retorna_mesh_jogador(), jogador.retorna_mesh_arma(),
                     i_olho, i_olho_frente, m_arma);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    camera.aplicar();

    GLfloat light_position[] = {-0.30, -0.70, 1.0, 0.0};
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);

    GLfloat light1_position[] = {0.30, 0.70, 0.6, 0.0};
    glLightfv(GL_LIGHT1, GL_POSITION, light1_position);

    // fundo
    glPushMatrix();
    // glScalef(70,70,1);
    glTranslatef(informacoes_jogo.arena.largura / 2.0f, informacoes_jogo.arena.altura / 2.0f, -10.0f);
    glRotatef(180, 0, 0, 1);
    Desenha_horizonte_cilindro(textura_fundo, quad_ceu);
    glPopMatrix();

    Desenha_chao(textura_chao, informacoes_jogo.arena.largura, informacoes_jogo.arena.altura);
    Desenha_borda_arena(textura_borda, informacoes_jogo.arena.largura, informacoes_jogo.arena.altura);

    for (const auto &b : barril)
    {
        if (b)
            b->Desenha();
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

    glutSwapBuffers();
}

void keyPress(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'j':
    case 'J':
        keyStatus[(int)('j')] = 1;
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
    case 't':
    case 'T':
        keyStatus[(int)('t')] = 1;
        break;
    case 'p':
    case 'P':
        pause *= -1;
        break;
    case 'n':
    case 'N':
        keyStatus[(int)('n')] = 1;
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
                                                       informacoes_jogo.barril.velocidade, &inimigo_mesh, &jogador.retorna_mesh_arma(), 0);
                        inimigo->atribui_textura_arma(textura_arma);
                        inimigo->atribui_textura_inimigo(textura_inimigo);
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
                if (b->Atingiu(jogador))
                {
                    printf("Game Over\n");
                    exit(0);
                }
                // inimigo atira
                Inimigo *inimigo = b.get()->Obtem_inimigo();
                if (inimigo)
                {
                    inimigo->Mira(jogador.Obtem_x(), jogador.Obtem_y(), jogador.obtem_altura() / 2 - 25);

                    float tempo_entre_tiros = 1000.0 / informacoes_jogo.inimigo.tirosPorSegundo;
                    float tempo_ultimo_tiro = inimigo->Obtem_ultimoTiro();
                    if (tempo_ultimo_tiro + tempo_entre_tiros < current_time)
                    {
                        for (auto &t : tiro_inimigo)
                        {
                            if (t == nullptr)
                            {
                                t.reset(inimigo->Atira(informacoes_jogo.inimigo.velocidadeTiro, &tiro_mesh, textura_tiro));
                                inimigo->altera_ultimoTiro(current_time);
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    camera_x = jogador.Obtem_x();
    camera_y = jogador.Obtem_y();

    int dir_anim = 0;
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

    // tiro inimigo move e colide
    for (auto &t : tiro_inimigo)
    {
        if (t)
        {
            t->Move(time_diference);

            // Trata colisao tiro - jogador
            if (jogador.Atingido(t.get()))
            {
                printf("Game Over\n");
                exit(0);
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
                                printf("Parabens, voce ganhou!\n");
                                exit(0);
                            }
                        }
                        t.reset();
                        break;
                    }
                }
            }

            if (t && !t->Valido(informacoes_jogo.arena.altura + 10))
            {
                t.reset();
            }
        }
    }

    jogador.Atualiza_aniamcao(time_diference, dir_anim);

    glutPostRedisplay();
}

int main(int argc, char **argv)
{
    int windowSize = 500;
    srand(time(NULL));
    // inicializa barris e inimigos
    barril.resize(maximo_barris);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE |
                        GLUT_RGB |
                        GLUT_DEPTH);
    glutInitWindowSize(windowSize, windowSize);
    glutInitWindowPosition(100, 100);
    glutCreateWindow(argv[0]);
    init(windowSize);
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
