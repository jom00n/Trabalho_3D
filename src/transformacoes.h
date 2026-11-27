#ifndef TRANSFORMACOES_H
#define TRANSFORMACOES_H

#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <math.h>

void ChangeCoordSys(
        GLdouble ax, GLdouble ay, GLdouble az, 
        GLdouble bx, GLdouble by, GLdouble bz, 
        GLdouble upx, GLdouble upy, GLdouble upz);

void cross(float a[3], float b[3], float out[3]);

void normalize(float a[3]);

void DrawAxes(double size);

#endif // TRANSFORMACOES_H
