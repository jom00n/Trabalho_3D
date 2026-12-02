#ifndef INIMIGO_H
#define INIMIGO_H

#include <GL/gl.h>
#include <GL/glut.h>
#include "../configuracoes.h"
#include <math.h>
#include "objloader.h"
#include "transformacoes.h"
#include "tiro.h"

class Inimigo
{
    GLfloat gX;
    GLfloat gY;
    GLfloat gThetaArmaX;
    GLfloat gThetaArmaY;
    GLfloat gThetaInimigo;
    GLfloat altura;
    GLfloat raioCorpo;
    GLfloat velocidade;

    meshes *inimigo_mesh;
    meshes *inimigo2_mesh;
    GLuint textura_inimigo;
    GLuint textura_inimigo2;

    meshes *inimigo_danca_mesh;
    int mov_danca;
    int dancando;

    int mov_andar;
    int frame_atual;
    float tempo_anim;
    float duracao_frames;
    GLfloat ultimoTiro;

    mesh *arma_mesh;
    GLuint textura_arma;

    int pontoPosicaoArma;
    int pontoPosicaoArma2;
    int pontoArmaAponta;

    void Desenha_inimigo(float gX, float gY, float gThetaArmaX, float gThetaArmaY, float gThetaInimigo, float raioCorpo, float altura, GLuint textura_inimigo, GLuint textura_arma, int tempo);
    void Desenha_personagem(float gX, float gY, float gThetaInimigo, float raioCorpo, float altura, GLuint textura_inimigo, int tempo);
    void Desenha_arma(float gThetaArmaX, float gThetaArmaY, float raioCorpo, GLuint textura_arma);

public:
    Inimigo(GLfloat x, GLfloat y, GLfloat raioCorpo, GLfloat altura, GLfloat velocidade,
            meshes *inimigo_mesh, meshes *inimigo2_mesh, meshes *inimigo_danca_mesh, mesh *arma_mesh, int mov_andar = 0)
    {
        gX = x;
        gY = y;
        gThetaArmaX = 0.0f;
        gThetaArmaY = 0.0f;
        gThetaInimigo = -90.0f;
        this->raioCorpo = raioCorpo;
        this->altura = altura;
        this->velocidade = velocidade;
        this->ultimoTiro = 0;

        // anda
        this->inimigo_mesh = inimigo_mesh;
        this->mov_andar = mov_andar;

        // danca
        this->inimigo_danca_mesh = inimigo_danca_mesh;
        this->mov_danca = 0;
        this->dancando = 0;

        this->frame_atual = 0;
        this->tempo_anim = 0.0f;
        this->duracao_frames = 1000.0f / 30.0f;

        this->inimigo2_mesh = inimigo2_mesh;
        this->arma_mesh = arma_mesh;
        this->textura_inimigo = 0;
        this->textura_inimigo2 = 0;
        this->textura_arma = 0;

        this->pontoPosicaoArma = 879;
        this->pontoPosicaoArma2 = 40;
        this->pontoArmaAponta = 2762;
    }

    void Desenha(float altura, int tempo)
    {
        Desenha_inimigo(gX, gY, gThetaArmaX, gThetaArmaY, gThetaInimigo, raioCorpo, altura, textura_inimigo, textura_arma, tempo);
    }

    Tiro *Atira(float vel, mesh *tiro_mesh, GLuint textura, int noite);

    void Atualiza_animacao(GLfloat time_diference, int dir);

    void Atualiza_posicao(GLfloat x, GLfloat y);

    void Mira(GLfloat x, GLfloat y, GLfloat altura, int noite);

    void Roda_inimigo(GLfloat theta, GLfloat time);

    void Move(GLfloat dir, GLfloat time, GLfloat limite_largura, GLfloat limite_altura);

    bool Atingido(Tiro *tiro = nullptr);

    void obtem_matriz_arma(GLfloat m[16], int i_arma, float offX = 0.0f, float offY = 0.0f, float offZ = 0.0f, int noite = -1);

    void aplica_matriz_base_arma(int noite);

    void aplica_matriz_arma(int noite);

    void Desenha_circulo_colisao(GLfloat raio);

    void definir_vertices_arma(int pos, int aponta)
    {
        pontoPosicaoArma = pos;
        pontoArmaAponta = aponta;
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
        return gThetaInimigo;
    }

    GLfloat obtem_arma_angulo()
    {
        return gThetaArmaX;
    }

    GLfloat obtem_arma_elevacao()
    {
        return gThetaArmaY;
    }

    GLfloat obtem_raio()
    {
        return raioCorpo;
    }

    void atribui_textura_inimigo(GLuint textura)
    {
        this->textura_inimigo = textura;
    }

    void atribui_textura_arma(GLuint textura)
    {
        this->textura_arma = textura;
    }

    void atribui_textura_inimigo2(GLuint textura)
    {
        this->textura_inimigo2 = textura;
    }

    mesh &retorna_mesh_inimigo()
    {
        int f = frame_atual % (int)inimigo_mesh->vecMeshes[mov_andar].size();
        return inimigo_mesh->vecMeshes[mov_andar][f];
    }

    mesh &retorna_mesh_inimigo2()
    {
        int f = frame_atual % (int)inimigo2_mesh->vecMeshes[mov_andar].size();
        return inimigo2_mesh->vecMeshes[mov_andar][f];
    }

    mesh &retorna_mesh_arma()
    {
        return *arma_mesh;
    }

    GLfloat Obtem_ultimoTiro()
    {
        return ultimoTiro;
    }

    void danca()
    {
        if (!dancando)
        {
            frame_atual = 0;
            tempo_anim = 0.0f;
            dancando = 1;
        }
    }

    void para_danca()
    {
        dancando = 0;
    }

    void altera_ultimoTiro(GLfloat tempo)
    {
        ultimoTiro = tempo;
    }
};

#endif
