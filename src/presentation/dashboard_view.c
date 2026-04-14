#include "dashboard_view.h"
#include <stdio.h>

static GtkWidget *create_card(const char *title, GtkWidget **value_label) {
    GtkWidget *frame = gtk_frame_new(NULL);
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    GtkWidget *lbl_title = gtk_label_new(title);
    GtkWidget *lbl_value = gtk_label_new("--");

    GtkStyleContext *frame_ctx = gtk_widget_get_style_context(frame);
    gtk_style_context_add_class(frame_ctx, "metric-card");

    GtkStyleContext *title_ctx = gtk_widget_get_style_context(lbl_title);
    gtk_style_context_add_class(title_ctx, "metric-title");

    GtkStyleContext *value_ctx = gtk_widget_get_style_context(lbl_value);
    gtk_style_context_add_class(value_ctx, "metric-value");

    gtk_widget_set_margin_top(box, 12);
    gtk_widget_set_margin_bottom(box, 12);
    gtk_widget_set_margin_start(box, 18);
    gtk_widget_set_margin_end(box, 18);

    gtk_box_pack_start(GTK_BOX(box), lbl_title, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), lbl_value, FALSE, FALSE, 0);
    gtk_container_add(GTK_CONTAINER(frame), box);

    *value_label = lbl_value;
    return frame;
}

static gboolean refresh_dashboard(gpointer user_data) {
    DashboardView *view = (DashboardView *)user_data;
    SensorData data = app_state_get_current(view->state);

    char buffer[128];
    char markup[256];

    snprintf(buffer, sizeof(buffer), "Día %d  |  Zona %d", data.dia_lote, data.zona);
    gtk_label_set_text(GTK_LABEL(view->lbl_dia), buffer);

    if (data.alerta_temp) {
        snprintf(markup, sizeof(markup),
                 "<span foreground='#c62828'><b>%.1f °C</b></span>",
                 data.temperatura);
    } else {
        snprintf(markup, sizeof(markup),
                 "<span foreground='#1b5e20'><b>%.1f °C</b></span>",
                 data.temperatura);
    }
    gtk_label_set_markup(GTK_LABEL(view->lbl_temp), markup);

    snprintf(markup, sizeof(markup),
             "<span foreground='#1565c0'><b>%.1f %%HR</b></span>",
             data.humedad);
    gtk_label_set_markup(GTK_LABEL(view->lbl_hum), markup);

    if (data.alerta_nh3) {
        snprintf(markup, sizeof(markup),
                 "<span foreground='#c62828'><b>%.1f ppm</b></span>",
                 data.amoniaco);
    } else {
        snprintf(markup, sizeof(markup),
                 "<span foreground='#6a1b9a'><b>%.1f ppm</b></span>",
                 data.amoniaco);
    }
    gtk_label_set_markup(GTK_LABEL(view->lbl_nh3), markup);

    snprintf(markup, sizeof(markup),
             "<span foreground='#455a64'><b>%.0f ppm</b></span>",
             data.co2);
    gtk_label_set_markup(GTK_LABEL(view->lbl_co2), markup);

    if (data.ventilacion_activa) {
        gtk_label_set_markup(GTK_LABEL(view->lbl_estado),
            "<span foreground='#c62828'><b>Estado: ALERTA / Ventilación activa</b></span>");
    } else {
        gtk_label_set_markup(GTK_LABEL(view->lbl_estado),
            "<span foreground='#1b5e20'><b>Estado: Normal</b></span>");
    }

    return G_SOURCE_CONTINUE;
}

DashboardView *dashboard_view_new(AppState *state) {
    DashboardView *view = g_malloc(sizeof(DashboardView));
    view->state = state;

    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    GtkWidget *header = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 20);
    GtkWidget *grid = gtk_grid_new();

    GtkWidget *title = gtk_label_new("AviMax");
    view->lbl_dia = gtk_label_new("Día --");
    view->lbl_estado = gtk_label_new("Estado: --");

    GtkStyleContext *title_ctx = gtk_widget_get_style_context(title);
    gtk_style_context_add_class(title_ctx, "app-title");

    GtkStyleContext *day_ctx = gtk_widget_get_style_context(view->lbl_dia);
    gtk_style_context_add_class(day_ctx, "top-info");

    GtkStyleContext *status_ctx = gtk_widget_get_style_context(view->lbl_estado);
    gtk_style_context_add_class(status_ctx, "status-label");

    gtk_box_pack_start(GTK_BOX(header), title, FALSE, FALSE, 0);
    gtk_box_pack_end(GTK_BOX(header), view->lbl_dia, FALSE, FALSE, 0);

    gtk_grid_set_row_spacing(GTK_GRID(grid), 18);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 18);

    GtkWidget *card_temp = create_card("Temperatura", &view->lbl_temp);
    GtkWidget *card_hum  = create_card("Humedad", &view->lbl_hum);
    GtkWidget *card_nh3  = create_card("Amoniaco", &view->lbl_nh3);
    GtkWidget *card_co2  = create_card("CO₂", &view->lbl_co2);

    gtk_grid_attach(GTK_GRID(grid), card_temp, 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), card_nh3,  1, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), card_hum,  2, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), card_co2,  3, 0, 1, 1);

    gtk_box_pack_start(GTK_BOX(root), header, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), grid, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), view->lbl_estado, FALSE, FALSE, 0);

    view->root = root;

    g_timeout_add(500, refresh_dashboard, view);
    return view;
}

GtkWidget *dashboard_view_get_widget(DashboardView *view) {
    return view->root;
}