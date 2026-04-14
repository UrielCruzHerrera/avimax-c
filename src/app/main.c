#include <gtk/gtk.h>
#include "../shared/app_state.h"
#include "../infrastructure/sensors/sensor_service.h"
#include "../presentation/main_window.h"

static void load_css(void) {
    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_path(provider, "assets/style.css", NULL);

    gtk_style_context_add_provider_for_screen(
        gdk_screen_get_default(),
        GTK_STYLE_PROVIDER(provider),
        GTK_STYLE_PROVIDER_PRIORITY_USER
    );

    g_object_unref(provider);
}

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);

    AppState state;
    app_state_init(&state);

    SensorService sensor_service;
    sensor_service_start(&sensor_service, &state);

    load_css();

    GtkWidget *window = main_window_create(&state);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    gtk_widget_show_all(window);
    gtk_main();

    app_state_stop(&state);
    sensor_service_stop(&sensor_service);
    app_state_destroy(&state);

    return 0;
}