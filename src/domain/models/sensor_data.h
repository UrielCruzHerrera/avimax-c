#ifndef SENSOR_DATA_H
#define SENSOR_DATA_H

typedef struct {
    float temperatura;
    float humedad;
    float amoniaco;
    float co2;
    int dia_lote;
    int zona;

    int ventilacion_activa;
    int alerta_temp;
    int alerta_nh3;
} SensorData;

#endif