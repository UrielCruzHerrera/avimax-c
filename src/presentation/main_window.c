#include "main_window.h"
#include "dashboard_view.h"

static void on_nav_clicked(GtkButton *button, gpointer user_data) {
    GtkStack *stack = GTK_STACK(user_data);
    const char *page = (const char *)g_object_get_data(G_OBJECT(button), "page-name");
    gtk_stack_set_visible_child_name(stack, page);
}

static GtkWidget *create_center_label_page(const char *text) {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    GtkWidget *label = gtk_label_new(text);

    gtk_widget_set_hexpand(box, TRUE);
    gtk_widget_set_vexpand(box, TRUE);
    gtk_widget_set_halign(label, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(label, GTK_ALIGN_CENTER);

    gtk_box_pack_start(GTK_BOX(box), label, TRUE, TRUE, 0);
    return box;
}

static GtkWidget *create_menu_button(const char *text, const char *page_name, GtkWidget *stack) {
    GtkWidget *button = gtk_button_new_with_label(text);
    GtkStyleContext *ctx = gtk_widget_get_style_context(button);
    gtk_style_context_add_class(ctx, "menu-btn");

    g_object_set_data_full(G_OBJECT(button), "page-name", g_strdup(page_name), g_free);
    g_signal_connect(button, "clicked", G_CALLBACK(on_nav_clicked), stack);

    return button;
}

GtkWidget *main_window_create(AppState *state) {
    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "AviMax");
    gtk_window_set_default_size(GTK_WINDOW(window), 1200, 720);
    gtk_container_set_border_width(GTK_CONTAINER(window), 20);

    GtkStyleContext *win_ctx = gtk_widget_get_style_context(window);
    gtk_style_context_add_class(win_ctx, "app-window");

    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    GtkWidget *stack = gtk_stack_new();
    GtkWidget *menu = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);

    DashboardView *dashboard = dashboard_view_new(state);

    GtkWidget *page_dashboard = dashboard_view_get_widget(dashboard);
    GtkWidget *page_alerts = create_center_label_page("Pantalla de alertas");
    GtkWidget *page_config = create_center_label_page("Pantalla de configuración");

    gtk_stack_add_titled(GTK_STACK(stack), page_dashboard, "dashboard", "Dashboard");
    gtk_stack_add_titled(GTK_STACK(stack), page_alerts, "alerts", "Alertas");
    gtk_stack_add_titled(GTK_STACK(stack), page_config, "config", "Configuración");

    gtk_widget_set_hexpand(stack, TRUE);
    gtk_widget_set_vexpand(stack, TRUE);

    GtkWidget *btn_dashboard = create_menu_button("Dashboard", "dashboard", stack);
    GtkWidget *btn_alerts = create_menu_button("Alertas", "alerts", stack);
    GtkWidget *btn_config = create_menu_button("Configuración", "config", stack);

    gtk_box_pack_start(GTK_BOX(menu), btn_dashboard, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(menu), btn_alerts, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(menu), btn_config, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(root), stack, TRUE, TRUE, 0);
    gtk_box_pack_end(GTK_BOX(root), menu, FALSE, FALSE, 0);

    gtk_container_add(GTK_CONTAINER(window), root);

    return window;
}