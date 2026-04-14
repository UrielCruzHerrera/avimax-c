#ifndef APP_STATE_H
#define APP_STATE_H

#include <glib.h>
#include "../domain/models/sensor_data.h"

typedef struct {
    SensorData current;
    GMutex mutex;
    int running;
} AppState;

void app_state_init(AppState *state);
void app_state_destroy(AppState *state);
void app_state_set_current(AppState *state, const SensorData *data);
SensorData app_state_get_current(AppState *state);
void app_state_stop(AppState *state);
int app_state_is_running(AppState *state);

#endif