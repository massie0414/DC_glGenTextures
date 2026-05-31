#include <kos.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glkos.h>

KOS_INIT_FLAGS(INIT_DEFAULT);

static uint16_t image[16];

int main(int argc, char **argv)
{
    glKosInit();

    for(int i = 0; i < 16; i++)
    {
        // RGBA5551
        // R=0, G=0, B=0, A=1
        image[i] = 0xFF01;   // 不透明な黒
    }

    GLuint tex;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA,
        4,
        4,
        0,
        GL_RGBA,
        GL_UNSIGNED_SHORT_5_5_5_1,
        image
    );

    glEnable(GL_TEXTURE_2D);

    while(1)
    {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glBindTexture(GL_TEXTURE_2D, tex);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

        glBegin(GL_QUADS);

        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(-0.8f, -0.8f, 0.0f);

        glTexCoord2f(1.0f, 1.0f);
        glVertex3f( 0.8f, -0.8f, 0.0f);

        glTexCoord2f(1.0f, 0.0f);
        glVertex3f( 0.8f,  0.8f, 0.0f);

        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(-0.8f,  0.8f, 0.0f);

        glEnd();

        glKosSwapBuffers();
    }

    return 0;
}