#ifndef CAMERA
#define CAMERA

#include <GL/gl.h>
#include <GL/glu.h>

#include <math.h>
#include "transformacoes.h"
#include "objloader.h"

class Camera
{
private:
    // Posição da câmera
    float eye_x, eye_y, eye_z;
    // Para onde olha
    float center_x, center_y, center_z;
    // Vetor Cima
    float up_x, up_y, up_z;
    // Variáveis exclusivas para a cera 3
    float angulo_orbita_y;
    float angulo_orbita_z;
    float raio_zoom;

    int modo_atual;

    void atualiza_camera_olho(float x, float y, float z, float jog_angulo, mesh &jogador, int i_olho, int i_olho_frente);
    void atualiza_camera_arma(const GLfloat m[16]);
    void atualiza_camera_terceira_pessoa(float x, float y, float z);

public:
    Camera(float x, float y, float z, float center_x, float center_y, float center_z)
    {
        modo_atual = 1;
        up_x = 0.0;
        up_y = 0.0;
        up_z = 1.0;
        eye_x = x;
        eye_y = y;
        eye_z = z;
        this->center_x = center_x;
        this->center_y = center_y;
        this->center_z = center_z;
        raio_zoom = 100.0f;
        angulo_orbita_y = 20.0f;
        angulo_orbita_z = 270.0f;
    }

    void mudar_camera(int modo)
    {
        this->modo_atual = modo;
    }

    void atualizar(float x, float y, float z, float jog_angulo, mesh &jogador, mesh &arma, int i_olho, int i_olho_frente, const GLfloat m[16])
    {
        up_x = .0;
        up_y = .0f;
        up_z = 1.0f;

        switch (modo_atual)
        {
        case 1:
            atualiza_camera_olho(x, y, z, jog_angulo, jogador, i_olho, i_olho_frente);
            break;
        case 2:
            atualiza_camera_arma(m);
            break;
        case 3:
            atualiza_camera_terceira_pessoa(x, y, z);
            break;
        default:
            break;
        }
    }

    void rotaciona_terceira_pesssoa(float delta_x, float delta_y);

    void aplicar()
    {
        gluLookAt(eye_x, eye_y, eye_z,
                  center_x, center_y, center_z,
                  up_x, up_y, up_z);
    }

    int get_modo_atual()
    {
        return modo_atual;
    }

    void atualiza_camera_alvo(float ex, float ey, float ez,
                          float cx, float cy, float cz);

    void alterar_zoom(float delta, float zoom_min, float zoom_max)
    {
        raio_zoom += delta;
        if (raio_zoom < zoom_min)
            raio_zoom = zoom_min;
        if (raio_zoom > zoom_max)
            raio_zoom = zoom_max;
    }
};

#endif