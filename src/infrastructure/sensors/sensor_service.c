#include "sensor_service.h"
#include "../../domain/services/alert_service.h"
#include <unistd.h>

static void *sensor_loop(void *arg) {
    SensorService *service = (SensorService *)arg;

    SensorData data = app_state_get_current(service->state);

    float delta_temp = 0.2f;
    float delta_hum = 0.5f;
    float delta_nh3 = 0.3f;
    float delta_co2 = 12.0f;

    while (app_state_is_running(service->state)) {
        data.temperatura += delta_temp;
        data.humedad += delta_hum;
        data.amoniaco += delta_nh3;
        data.co2 += delta_co2;

        if (data.temperatura > 32.0f || data.temperatura < 27.5f) delta_temp *= -1.0f;
        if (data.humedad > 42.0f || data.humedad < 28.0f) delta_hum *= -1.0f;
        if (data.amoniaco > 24.0f || data.amoniaco < 12.0f) delta_nh3 *= -1.0f;
        if (data.co2 > 900.0f || data.co2 < 500.0f) delta_co2 *= -1.0f;

        alert_service_eval(&data);
        app_state_set_current(service->state, &data);

        sleep(1);
    }

    return NULL;
}

void sensor_service_start(SensorService *service, AppState *state) {
    service->state = state;
    service->started = 1;
    pthread_create(&service->thread, NULL, sensor_loop, service);
}

void sensor_service_stop(SensorService *service) {
    if (service->started) {
        pthread_join(service->thread, NULL);
        service->started = 0;
    }
}