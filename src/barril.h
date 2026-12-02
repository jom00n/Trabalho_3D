#ifndef BARRIL_H
#define BARRIL_H

#include <GL/gl.h>
#include "../configuracoes.h"
#include "tiro.h"
#include "inimigo.h"
#include "jogador.h"
#include <math.h>

class Barril
{
    GLfloat gX;
    GLfloat gY;
    GLfloat altura;
    GLfloat largura;
    GLint numeroTiros;
    GLint nParaGanhar;
    GLfloat velocidade;
    Inimigo *inimigo;
    mesh *barril_mesh;
    GLuint textura;
    GLfloat angulo;

private:
    void Desenha_texto(const char *text, GLfloat x, GLfloat y, GLfloat z, GLfloat R, GLfloat G, GLfloat B, int tempo);
    void Desenha_barril(GLfloat x, GLfloat y, int tempo);
    void Desenha_colisao(GLfloat largura, GLfloat altura);

public:
    Barril(Barril_ barril, GLfloat x, GLfloat y, Inimigo *inimigo, mesh *barril_mesh)
    {
        this->gX = x;
        this->gY = y;
        this->altura = barril.altura;
        this->largura = barril.largura;
        this->numeroTiros = barril.numeroTiros;
        this->nParaGanhar = barril.nParaGanhar;
        this->velocidade = barril.velocidade;
        angulo = 0;
        this->barril_mesh = barril_mesh;
        this->textura = 0;

        if (inimigo != nullptr)
        {
            this->inimigo = inimigo;
        }
        else
        {
            this->inimigo = nullptr;
        }
    };

    void Desenha(int tempo)
    {
        Desenha_barril(gX, gY, tempo);
        if (inimigo != nullptr)
        {
            inimigo->Desenha(altura, tempo);
        }
    };

    void Move(float inc, GLfloat time, float limite_largura, float limite_altura);

    bool Atingido(Tiro *tiro);

    int Obtem_numeroTiros()
    {
        return numeroTiros;
    };

    bool Atingiu(Jogador &jogador);
    void Reduz_numeroTiros();
    Inimigo *Obtem_inimigo();

    void atribui_textura_barril(GLuint textura)
    {
        this->textura = textura;
    }

    float Obtem_y(){
        return gY;
    }    
    float Obtem_x(){
        return gX;
    }
};

#endif