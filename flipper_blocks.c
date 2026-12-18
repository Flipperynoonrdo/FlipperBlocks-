#include <furi.h>
#include <gui/gui.h>
#include <gui/view.h>
#include <gui/view_dispatcher.h>
#include <input/input.h>

typedef struct {
    Gui* gui;
    ViewDispatcher* dispatcher;
    View* view;
    uint8_t selection;
} FlipperBlocksApp;

static const char* menu_items[] = {
    "New project",
    "Add command",
    "Preview script",
    "Export script",
};

static void flipper_blocks_draw(Canvas* canvas, void* context) {
    FlipperBlocksApp* app = context;

    canvas_clear(canvas);
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 4, 11, "FLIPPER BLOCKS");
    canvas_draw_line(canvas, 0, 15, 127, 15);

    canvas_set_font(canvas, FontSecondary);
    for(uint8_t i = 0; i < 4; i++) {
        uint8_t y = 28 + (i * 10);
        if(app->selection == i) {
            canvas_draw_box(canvas, 1, y - 8, 126, 10);
            canvas_set_color(canvas, ColorWhite);
        }
        canvas_draw_str(canvas, 6, y, menu_items[i]);
        canvas_set_color(canvas, ColorBlack);
    }

    canvas_draw_str(canvas, 3, 63, "UP/DOWN: select  OK: open");
}

static bool flipper_blocks_input(InputEvent* event, void* context) {
    FlipperBlocksApp* app = context;

    if(event->type != InputTypePress) return false;

    if(event->key == InputKeyBack) {
        view_dispatcher_stop(app->dispatcher);
        return true;
    } else if(event->key == InputKeyUp) {
        if(app->selection > 0) app->selection--;
        return true;
    } else if(event->key == InputKeyDown) {
        if(app->selection < 3) app->selection++;
        return true;
    } else if(event->key == InputKeyOk) {
        /* Menu actions are implemented in the next development milestone. */
        return true;
    }

    return false;
}

int32_t flipper_blocks_app(void* p) {
    UNUSED(p);

    FlipperBlocksApp* app = malloc(sizeof(FlipperBlocksApp));
    if(!app) return 0;

    app->selection = 0;
    app->gui = furi_record_open(RECORD_GUI);
    app->dispatcher = view_dispatcher_alloc();
    app->view = view_alloc();

    view_set_context(app->view, app);
    view_set_draw_callback(app->view, flipper_blocks_draw);
    view_set_input_callback(app->view, flipper_blocks_input);

    view_dispatcher_add_view(app->dispatcher, 0, app->view);
    view_dispatcher_attach_to_gui(
        app->dispatcher,
        app->gui,
        ViewDispatcherTypeFullscreen
    );
    view_dispatcher_switch_to_view(app->dispatcher, 0);
    view_dispatcher_run(app->dispatcher);

    view_dispatcher_remove_view(app->dispatcher, 0);
    view_free(app->view);
    view_dispatcher_free(app->dispatcher);
    furi_record_close(RECORD_GUI);
    free(app);

    return 0;
}
