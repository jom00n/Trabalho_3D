#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

void Desenha_chao(GLuint texture, float largura, float altura);

void Desenha_horizonte_cilindro(GLuint texture, GLUquadric* quad_ceu, int tempo);

void Desenha_borda_arena(GLuint texture, float largura, float altura);

void Desenha_cena(GLuint textura_chao, GLuint textura_borda, GLuint textura_fundo, GLUquadric* quad_ceu, int noite, float largura_arena, float altura_arena);