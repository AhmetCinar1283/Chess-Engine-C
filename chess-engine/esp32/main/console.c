#include <stdbool.h>
#include <stdio.h>

#include "driver/uart.h"
#include "driver/uart_vfs.h"
#include "sdkconfig.h"

#include "console.h"

// Install the UART driver so that getchar() waits for a key.
void console_init(void)
{
    uart_driver_install(CONFIG_ESP_CONSOLE_UART_NUM, 256, 0, 0, NULL, 0);
    uart_vfs_dev_use_driver(CONFIG_ESP_CONSOLE_UART_NUM);
    setvbuf(stdin, NULL, _IONBF, 0);
}

void console_read_line(char *buf, size_t size)
{
    size_t len = 0;

    while (true)
    {
        int c = getchar();

        if (c == '\n') // Enter
            break;

        if (c == '\b' || c == 127) // Backspace
        {
            if (len > 0)
            {
                len--;
                printf("\b \b"); // step back, overwrite with a space, step back
            }
        }
        else if (c >= ' ' && c < 127 && len < size - 1) // printable and it fits
        {
            buf[len] = c;
            len++;
            putchar(c); // the board does not echo by itself
        }
        fflush(stdout); // show it now, do not wait for a newline
    }

    buf[len] = '\0';
    putchar('\n');
}
