#include "app_data.h"
#include <stdio.h>

static uint32_t Get_Default_Device_ID(void)
{
    return 1001;
}

void Device_Init(DeviceInfo_t *device)
{
	device->device_id = Get_Default_Device_ID();

    snprintf(device->name, sizeof(device->name),
             "STM32-SENSOR-01");

    device->firmware_version = 1.2f;
    device->is_active = true;
    device->uptime_seconds = 3600;
    device->state = DEVICE_STATE_IDLE;
}


void Sensor_Init(SensorData_t *sensors)
{
    sensors->temperature = 24.65f;
    sensors->humidity = 58.3f;
    sensors->pressure = 1013.25f;

    sensors->adc_raw = 2048;
    sensors->error_code = 0;

    sensors->sensor_available = true;
}

uint32_t Device_Get_Call_Count(void)
{
    static uint32_t call_count = 0;

    call_count++;

    return call_count;
}
