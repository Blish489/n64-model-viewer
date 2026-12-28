#include <libdragon.h>

int main(void) {
    display_init(RESOLUTION_320x240, DEPTH_16_BPP, 3, GAMMA_NONE, FILTERS_DISABLED);
    rdpq_init();
    rdpq_text_register_font(1, rdpq_font_load_builtin(FONT_BUILTIN_DEBUG_MONO));

    while (1) {
        surface_t *fb = display_get();
        rdpq_attach_clear(fb, NULL);
        rdpq_text_print(NULL, 1, 8, 8, "BOOT TEST OK");
        rdpq_detach_show();
    }
    return 0;
}
