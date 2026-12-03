#include "camera.h"

void Camera::atualiza_camera_olho(float x, float y, float z, float jog_angulo, mesh &jogador, int i_olho, int i_olho_frente)
{
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // transf do jogador
    glTranslatef(x, y, 0);
    glRotatef(jog_angulo, .0f, .0f, 1.0f);
    glRotatef(90, .0f, .0f, 1.0f);
    glRotatef(90, 1.0f, .0f, .0f);
    //glScalef(8.0f, 8.0f, 8.0f);

    ChangeCoordSys(jogador.vertsPos[i_olho_frente].x, jogador.vertsPos[i_olho].y, jogador.vertsPos[i_olho_frente].z,
                   jogador.vertsPos[i_olho].x, jogador.vertsPos[i_olho].y, jogador.vertsPos[i_olho].z,
                   0.0, 1.0, 0.0); // verificar

    // ajustes
    float off_frente = 0.09f;
    float off_cima = .50f;
    glTranslatef(0.0f, off_frente, off_cima);

    GLfloat m[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, m);
    glPopMatrix();

    eye_x = m[12];
    eye_y = m[13];
    eye_z = m[14];

    float dir_x = m[4];
    float dir_y = m[5];
    float dir_z = m[6];
    float norm = sqrt(dir_x * dir_x + dir_y * dir_y + dir_z * dir_z);
    if (norm > 0.0f)
    {
        dir_x /= norm;
        dir_y /= norm;
        dir_z /= norm;
    }

    center_x = eye_x + dir_x;
    center_y = eye_y + dir_y;
    center_z = eye_z + dir_z;


}

void Camera::atualiza_camera_terceira_pessoa(float x, float y, float z)
{

    float theta = angulo_orbita_z * M_PI / 180.0f; // Horizontal plano xy
    float phi = angulo_orbita_y * M_PI / 180.0f;   // Vertical plano xz

    // A câmera olha para o jogador
    center_x = x;
    center_y = y;
    center_z = z;

    eye_x = center_x + raio_zoom * cos(phi) * cos(theta);
    eye_y = center_y + raio_zoom * cos(phi) * sin(theta);
    eye_z = center_z + raio_zoom * sin(phi);
}

void Camera::rotaciona_terceira_pesssoa(float delta_x, float delta_y)
{
    angulo_orbita_z -= delta_x;
    angulo_orbita_y += delta_y;

    if (angulo_orbita_y > 60.0f)
        angulo_orbita_y = 60.0f;
    if (angulo_orbita_y < -60.0f)
        angulo_orbita_y = -60.0f;
}

void Camera::atualiza_camera_alvo(float ex, float ey, float ez, float cx, float cy, float cz){


    float x = cx - ex;
    float y = cy - ey;
    float z = cz - ez;
    float norm = sqrt(x * x + y * y + z * z);

    float ajuste = 3.0f;

    if(norm > 0.0f){
        ex += (x/=norm) * ajuste;
        ey += (y/=norm) * ajuste;
        ez += (z/=norm) * ajuste;
    }
    

    eye_x = ex;
    eye_y = ey;
    eye_z = ez;

    center_x = cx;
    center_y = cy;
    center_z = cz;

    up_x = 0.0f;
    up_y = 0.0f;
    up_z = 1.0f;
}

void Camera::atualiza_camera_arma(const GLfloat m[16])
{
    eye_x = m[12];
    eye_y = m[13];
    eye_z = m[14];

    float dir_x = -m[4];
    float dir_y = -m[5];
    float dir_z = -m[6];

    float norm = sqrt(dir_x * dir_x + dir_y * dir_y + dir_z * dir_z);
    if (norm > 0.0f)
    {
        dir_x /= norm;
        dir_y /= norm;
        dir_z /= norm;
    }

    center_x = eye_x + dir_x;
    center_y = eye_y + dir_y;
    center_z = eye_z + dir_z;

    // Mantém o horizonte sempre nivelado
    up_x = 0.0f;
    up_y = 0.0f;
    up_z = 1.0f;
}