#ifndef JOGADOR_H
#define JOGADOR_H

#include <GL/gl.h>
#include <GL/glut.h>
#include "../configuracoes.h"
#include <math.h>
#include "objloader.h"
#include "transformacoes.h"
#include "tiro.h"

class Jogador
{
    GLfloat gX;
    GLfloat gY;
    GLfloat gThetaArmaX;
    GLfloat gThetaArmaY;
    GLfloat gThetaJogador;
    GLfloat altura;
    GLfloat raioCorpo;
    GLfloat velocidade;

    // Malha e textura do jogador
    meshes jogador_mesh;
    GLuint textura_jogador;
    int mov_andar;
    int mov_idle;
    int mov_danca;
    int mov_andar_lado;
    float tempo_anim;
    float duracao_frames;

    // malha e textura da arma
    mesh arma_mesh;
    GLuint textura_arma;

    void Desenha_jogador(float gX, float gY, float gThetaArmaX, float gThetaArmaY, float gThetaJogador, float raioCorpo, float altura,  GLuint textura_jogador, GLuint textura_arma);
    void Desenha_personagem(float gX, float gY, float gThetaJogador, float raioCorpo, float altura, GLuint textura_jogador);
    void Desenha_arma(float gThetaArmaX, float gThetaArmaY, float raioCorpo, GLuint textura_arma);

public:
    Jogador(GLfloat raioCorpo, GLfloat altura, GLfloat velocidade, char *jogador_mesh_path, int qtd_frames_idle, char *jogador_mesh_path_andar, int qtd_frames, char *jogador_mesh_path_andar_lado, int qtd_frames_andar_lado, char *danca1_mesh_path, int qtd_frames_danca1, char *arma_mesh_path)
    {
        gX = 100;
        gY = 100;
        gThetaArmaX = 0;
        gThetaArmaY = 0;
        gThetaJogador = 90;
        this->raioCorpo = raioCorpo;
        this->altura = altura;
        this->velocidade = velocidade;
        mov_andar = jogador_mesh.loadMeshAnim(jogador_mesh_path_andar, qtd_frames);
        mov_idle = jogador_mesh.loadMeshAnim(jogador_mesh_path, qtd_frames_idle);
        mov_danca = jogador_mesh.loadMeshAnim(danca1_mesh_path, qtd_frames_danca1);
        mov_andar_lado = jogador_mesh.loadMeshAnim(jogador_mesh_path_andar_lado, qtd_frames_andar_lado);
        jogador_mesh.drawInit(mov_idle);
        tempo_anim = .0f;
        duracao_frames = 1000.0f/30.0f;

        arma_mesh.loadMesh(arma_mesh_path);
        this->textura_jogador = 0; // Inicializa a textura como nula
        this->textura_arma = 0;    // Inicializa a textura da arma como nula
    }

    void Desenha()
    {
        Desenha_jogador(gX, gY, gThetaArmaX, gThetaArmaY, gThetaJogador, raioCorpo, altura, textura_jogador, textura_arma);
    }

    Tiro *Atira(float vel, mesh * tiro_mesh, GLuint textura);

    void Atualiza_aniamcao(GLfloat time_diference, int dir, int dancando = 0, int andando_lado = 0);

    void Mira_vertical(GLfloat angulo);
    
    void Mira_horizontal(GLfloat angulo);

    void Roda_jogador(GLfloat theta, GLfloat time);

    void jogador_anda_lado(GLfloat dir, GLfloat time, GLfloat limite_largura, GLfloat limite_altura);

    void Move(GLfloat dir, GLfloat time, GLfloat limite_largura, GLfloat limite_altura);

    bool Atingido(Tiro *tiro);

    void obtem_matriz_arma(GLfloat m[16], int i_arma, float offx = 0.0f, float offY = 0.0f, float offZ = 0.0f);

    void aplica_matriz_arma();

    void Desenha_circulo_colisao(GLfloat raio);

    void reseta_posicao(GLfloat x, GLfloat y)
    {
        gX = x;
        gY = y;
        gThetaArmaX = 0;
    }

    GLfloat Obtem_x()
    {
        return gX;
    }
    GLfloat Obtem_y()
    {
        return gY;
    }
    GLfloat Obtem_angulo()
    {
        return gThetaJogador;
    }
    GLfloat obtem_arma_angulo()
    {
        return gThetaArmaX;
    }
    GLfloat obtem_arma_elevacao()
    {
        return gThetaArmaY;
    }

    GLfloat obtem_raio(){
        return raioCorpo;
    }
        GLfloat obtem_altura(){
        return altura;
    }

    void atribui_textura_jogador(GLuint textura)
    {
        this->textura_jogador = textura;
        this->jogador_mesh.texID = textura;
    }

    void atribui_textura_arma(GLuint textura)
    {
        this->textura_arma = textura;
    }

    mesh &retorna_mesh_jogador()
    {
        return (jogador_mesh.vecMeshes[jogador_mesh.currentMovID][jogador_mesh.currentFrame]);
    }

    mesh &retorna_mesh_arma()
    {
        return (arma_mesh);
    }

    int Obtem_raio(){
        return raioCorpo;
    }

};

#endif