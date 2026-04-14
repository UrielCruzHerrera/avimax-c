#include "alert_service.h"

void alert_service_eval(SensorData *data) {
    data->alerta_temp = (data->temperatura >= 30.0f) ? 1 : 0;
    data->alerta_nh3  = (data->amoniaco >= 20.0f) ? 1 : 0;

    if (data->alerta_temp || data->alerta_nh3) {
        data->ventilacion_activa = 1;
    } else {
        data->ventilacion_activa = 0;
    }
}