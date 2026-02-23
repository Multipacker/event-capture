#include "src/base/base_include.h"
#include "src/graphics/graphics_include.h"
#include "src/render/render_include.h"
#include "src/draw/draw_include.h"

#include "src/base/base_include.c"
#include "src/graphics/graphics_include.c"
#include "src/render/render_include.c"
#include "src/draw/draw_include.c"

global Gfx_Window graphics_window;
global Render_Window render_window;
global B32 locked;
global B32 running;

internal Void update(Void) {
    Arena_Temporary scratch = arena_get_scratch(0, 0);
    Gfx_EventList events = gfx_get_events(scratch.arena, true);

    for (Gfx_Event *event = events.first; event; event = event->next ) {
        if (event->kind == Gfx_EventKind_KeyPress && event->key == Gfx_Key_Alt && event->key_modifiers == (Gfx_KeyModifier_Control | Gfx_KeyModifier_Shift)) {
            locked = !locked;

            if (locked) {
                gfx_lock_mouse(graphics_window);
                gfx_inhibit_shortcuts(graphics_window);
            } else {
                gfx_unlock_mouse();
                gfx_uninhibit_shortcuts();
            }
        } else if (event->kind == Gfx_EventKind_KeyPress && event->key == Gfx_Key_MouseRight) {
            Str8 clipboard = gfx_get_clipboard_text(scratch.arena);
            // TODO(simon): This needs to be escaped properly
            printf("ydotool type --key-delay=2 --key-hold=1 '%.*s'\n", str8_expand(clipboard));
        } else if (event->kind == Gfx_EventKind_Quit) {
            running = false;
        }
    }

    render_window_begin(graphics_window, render_window);
    render_window_end(graphics_window, render_window);

    arena_end_temporary(scratch);
}

internal S32 os_run(Str8List arguments) {
    Log *log = log_create();
    log_select(log);

    gfx_init();
    render_init();

    graphics_window = gfx_window_create(str8_literal("Pipewire-test"), 1280, 720);
    render_window = render_create(graphics_window);

    gfx_set_cursor(Gfx_Cursor_Pointer);

    running = true;
    while (running) {
        update();
    }

    render_deinit();

    return 0;
}
