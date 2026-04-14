#ifndef SENSOR_SERVICE_H
#define SENSOR_SERVICE_H

#include <pthread.h>
#include "../../shared/app_state.h"

typedef struct {
    AppState *state;
    pthread_t thread;
    int started;
} SensorService;

void sensor_service_start(SensorService *service, AppState *state);
void sensor_service_stop(SensorService *service);

#endif