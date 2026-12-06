#include "app_display.h"
#include "uart_utils.h"
#include <stdio.h>

static const char *Device_Get_State_Name(DeviceState_t state)
{
    switch (state)
    {
        case DEVICE_STATE_INIT:
            return "INIT";

        case DEVICE_STATE_IDLE:
            return "IDLE";

        case DEVICE_STATE_MEASURING:
            return "MEASURING";

        case DEVICE_STATE_TRANSMIT:
            return "TRANSMIT";

        case DEVICE_STATE_ERROR:
            return "ERROR";

        default:
            return "UNKNOWN";
    }
}

void Device_Print(const DeviceInfo_t *device)
{
    char buffer[256];

    snprintf(buffer, sizeof(buffer),
             "=== DEVICE INFO ===\r\n"
             "Device ID: %lu\r\n"
             "Name: %s\r\n"
             "Firmware: %.2f\r\n"
             "Active: %s\r\n"
             "Uptime: %lu seconds\r\n"
    		 "State: %s\r\n",
             (unsigned long)device->device_id,
             device->name,
             (double)device->firmware_version,
             device->is_active ? "TRUE" : "FALSE",
             (unsigned long)device->uptime_seconds,
             Device_Get_State_Name(device->state));

    UART2_SendString(buffer);
}


void Sensor_Print(const SensorData_t *sensors)
{
    char buffer[256];

    snprintf(buffer, sizeof(buffer),
             "=== SENSOR DATA ===\r\n"
             "Temperature: %.2f C\r\n"
             "Humidity: %.2f %%\r\n"
             "Pressure: %.2f hPa\r\n"
             "ADC Raw: %u\r\n"
             "Error Code: %d\r\n"
             "Sensor Available: %s\r\n",
             (double)sensors->temperature,
             (double)sensors->humidity,
             (double)sensors->pressure,
             (unsigned int)sensors->adc_raw,
             (int)sensors->error_code,
             sensors->sensor_available ? "TRUE" : "FALSE");

    UART2_SendString(buffer);
}
