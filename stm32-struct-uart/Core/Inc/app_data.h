#ifndef APP_DATA_H
#define APP_DATA_H

#include <stdint.h>
#include <stdbool.h>

typedef enum
{
    DEVICE_STATE_INIT = 0,
    DEVICE_STATE_IDLE,
    DEVICE_STATE_MEASURING,
    DEVICE_STATE_TRANSMIT,
    DEVICE_STATE_ERROR

} DeviceState_t;

typedef struct
{
    uint32_t device_id;
    char name[32];
    float firmware_version;
    bool is_active;
    uint32_t uptime_seconds;

    DeviceState_t state;

} DeviceInfo_t;


typedef struct
{
    float temperature;
    float humidity;
    float pressure;

    uint16_t adc_raw;
    int16_t error_code;

    bool sensor_available;

} SensorData_t;


void Device_Init(DeviceInfo_t *device);

void Sensor_Init(SensorData_t *sensors);

uint32_t Device_Get_Call_Count(void);

#endif
