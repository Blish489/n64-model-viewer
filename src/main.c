#include <libdragon.h>
#include <GL/gl.h>
#include <GL/gl_integration.h>
#include <math.h>
#include <stdio.h>
#include "models.h"

#define SCREEN_W 320
#define SCREEN_H 240

static float rotation_y = 0.0f;
static unsigned int display_mode = 0; /* 0=model 1, 1=model 2, 2=both */

static void draw_mesh(const MeshVertex *mesh, unsigned int count) {
    glBegin(GL_TRIANGLES);
    for (unsigned int i=0; i<count; ++i) {
        glNormal3f(mesh[i].nx, mesh[i].ny, mesh[i].nz);
        glVertex3f(mesh[i].x, mesh[i].y, mesh[i].z);
    }
    glEnd();
}

static void draw_shadow(float x, float z, float radius_x, float radius_z) {
    glDisable(GL_LIGHTING);
    glColor4f(0.10f, 0.10f, 0.10f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(x, -1.28f, z);
    for (int i=0; i<=24; ++i) {
        float a=(float)i*6.28318530718f/24.0f;
        glVertex3f(x+cosf(a)*radius_x, -1.28f, z+sinf(a)*radius_z);
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

static void draw_one(const MeshVertex *mesh, unsigned int count, float x) {
    glPushMatrix();
    glTranslatef(x, 0.0f, 0.0f);
    draw_shadow(0.0f, 0.0f, 0.95f, 0.48f);
    glRotatef(rotation_y, 0.0f, 1.0f, 0.0f);
    glColor3f(0.66f, 0.66f, 0.66f);
    draw_mesh(mesh, count);
    glPopMatrix();
}

static void setup_lighting(void) {
    const GLfloat ambient[4]  = {0.24f, 0.24f, 0.24f, 1.0f};
    const GLfloat diffuse[4]  = {0.88f, 0.88f, 0.88f, 1.0f};
    const GLfloat direction[4]= {-0.45f, 0.85f, 0.55f, 0.0f};
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_POSITION, direction);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);
}

int main(void) {
    display_init(RESOLUTION_320x240, DEPTH_16_BPP, 3, GAMMA_NONE,
                 ANTIALIAS_RESAMPLE_FETCH_ALWAYS);
    rdpq_init();
    surface_t zbuffer = surface_alloc(FMT_IA16, SCREEN_W, SCREEN_H);
    gl_init();
    joypad_init();
    rdpq_text_register_font(1, rdpq_font_load_builtin(FONT_BUILTIN_DEBUG_MONO));

    bool gl_setup = false;

    uint64_t fps_start = get_ticks();
    unsigned int fps_frames = 0;
    float app_fps = 0.0f;

    while (1) {
        joypad_poll();
        joypad_buttons_t pressed = joypad_get_buttons_pressed(JOYPAD_PORT_1);
        /* N64 pads have no physical SELECT button; START and L are used as cycle inputs. */
        if (pressed.start || pressed.l) display_mode = (display_mode + 1) % 3;

        surface_t *fb = display_get();
        rdpq_attach(fb, &zbuffer);
        gl_context_begin();
        if (!gl_setup) {
            glEnable(GL_DEPTH_TEST);
            glClearDepth(1.0);
            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();
            glFrustum(-1.0, 1.0, -0.75, 0.75, 1.5, 40.0);
            setup_lighting();
            gl_setup = true;
        }
        glViewport(0, 0, SCREEN_W, SCREEN_H);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glRotatef(14.0f, 1.0f, 0.0f, 0.0f);
        glTranslatef(0.0f, -0.12f, -7.2f);

        if (display_mode == 0) {
            draw_one(model1, model1_count, 0.0f);
        } else if (display_mode == 1) {
            draw_one(model2, model2_count, 0.0f);
        } else {
            draw_one(model1, model1_count, -1.35f);
            draw_one(model2, model2_count,  1.35f);
        }

        rotation_y += 0.65f;
        if (rotation_y >= 360.0f) rotation_y -= 360.0f;
        gl_context_end();

        fps_frames++;
        uint64_t now = get_ticks();
        uint64_t elapsed = now - fps_start;
        if (elapsed >= (uint64_t)TICKS_PER_SECOND) {
            app_fps = (float)fps_frames * (float)TICKS_PER_SECOND / (float)elapsed;
            fps_frames = 0;
            fps_start = now;
        }

        const char *mode_name = display_mode == 0 ? "MODEL 1" :
                                display_mode == 1 ? "MODEL 2" : "BOTH";
        rdpq_text_printf(NULL, 1, 8, 8, "FPS: %5.1f", app_fps);
        rdpq_text_printf(NULL, 1, 8, 20, "%s  (START/L: CHANGE)", mode_name);
        rdpq_detach_show();
    }
    return 0;
}
