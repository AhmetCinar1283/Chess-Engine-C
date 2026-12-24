#include <stdio.h>
#include <stdbool.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define ONE_SECOND_TICKS (pdMS_TO_TICKS(1000))

void app_main(void)
{
    printf("Hello from ESP32-S3\n");
    unsigned int i = 1;
    while(true)
    {
        printf("%u\n", i++);
        vTaskDelay(ONE_SECOND_TICKS);
    }
}
