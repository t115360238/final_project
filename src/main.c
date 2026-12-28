#include <gtk/gtk.h>

typedef struct {
    GtkLabel *status_label;
    GtkEntry *name_entry;
    int count;
} AppState;

static void on_increment_clicked(GtkButton *button, gpointer user_data) {
    (void)button;
    AppState *state = user_data;
    state->count++;

    const char *name = gtk_editable_get_text(GTK_EDITABLE(state->name_entry));
    char buf[256];

    if (name && *name != '\0') {
        g_snprintf(buf, sizeof(buf), "%s，目前已點擊 %d 次", name, state->count);
    } else {
        g_snprintf(buf, sizeof(buf), "目前已點擊 %d 次", state->count);
    }

    gtk_label_set_text(state->status_label, buf);
}

static void on_reset_clicked(GtkButton *button, gpointer user_data) {
    (void)button;
    AppState *state = user_data;
    state->count = 0;
    gtk_editable_set_text(GTK_EDITABLE(state->name_entry), "");
    gtk_label_set_text(state->status_label, "已重設，點擊次數：0");
}

static void on_activate(GtkApplication *app, gpointer user_data) {
    (void)user_data;

    AppState *state = g_new0(AppState, 1);

    // 1. 建立主視窗
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "GTK 4 基礎介面");
    gtk_window_set_default_size(GTK_WINDOW(window), 360, 200);

    // 2. 垂直容器（間距 12px）
    GtkWidget *root_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_set_margin_top(root_box, 20);
    gtk_widget_set_margin_bottom(root_box, 20);
    gtk_widget_set_margin_start(root_box, 20);
    gtk_widget_set_margin_end(root_box, 20);
    gtk_window_set_child(GTK_WINDOW(window), root_box);

    // 3. 輸入框
    GtkWidget *entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "輸入你的名字（選填）");
    gtk_box_append(GTK_BOX(root_box), entry);

    // 4. 狀態標籤
    GtkWidget *label = gtk_label_new("尚未點擊");
    gtk_box_append(GTK_BOX(root_box), label);

    // 5. 按鈕列（水平容器）
    GtkWidget *btn_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_widget_set_halign(btn_box, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(root_box), btn_box);

    GtkWidget *inc_btn = gtk_button_new_with_label("點我 +1");
    GtkWidget *reset_btn = gtk_button_new_with_label("重設");
    gtk_box_append(GTK_BOX(btn_box), inc_btn);
    gtk_box_append(GTK_BOX(btn_box), reset_btn);

    // 6. 綁定狀態與事件
    state->status_label = GTK_LABEL(label);
    state->name_entry = GTK_ENTRY(entry);
    state->count = 0;

    g_signal_connect(inc_btn, "clicked", G_CALLBACK(on_increment_clicked), state);
    g_signal_connect(reset_btn, "clicked", G_CALLBACK(on_reset_clicked), state);

    // 視窗關閉時釋放自訂狀態（示範用）
    g_object_set_data_full(G_OBJECT(window), "app_state", state, g_free);

    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char **argv) {
    GtkApplication *app = gtk_application_new("com.example.gtkdemo", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);

    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}