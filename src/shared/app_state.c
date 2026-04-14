#include "app_state.h"

void app_state_init(AppState *state) {
    state->current.temperatura = 28.5f;
    state->current.humedad = 30.0f;
    state->current.amoniaco = 15.0f;
    state->current.co2 = 550.0f;
    state->current.dia_lote = 45;
    state->current.zona = 1;
    state->current.ventilacion_activa = 0;
    state->current.alerta_temp = 0;
    state->current.alerta_nh3 = 0;
    state->running = 1;
    g_mutex_init(&state->mutex);
}

void app_state_destroy(AppState *state) {
    g_mutex_clear(&state->mutex);
}

void app_state_set_current(AppState *state, const SensorData *data) {
    g_mutex_lock(&state->mutex);
    state->current = *data;
    g_mutex_unlock(&state->mutex);
}

SensorData app_state_get_current(AppState *state) {
    SensorData copy;
    g_mutex_lock(&state->mutex);
    copy = state->current;
    g_mutex_unlock(&state->mutex);
    return copy;
}

void app_state_stop(AppState *state) {
    g_mutex_lock(&state->mutex);
    state->running = 0;
    g_mutex_unlock(&state->mutex);
}

int app_state_is_running(AppState *state) {
    int running;
    g_mutex_lock(&state->mutex);
    running = state->running;
    g_mutex_unlock(&state->mutex);
    return running;
}