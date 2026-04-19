#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "esp_log.h"

// Pins to connect to STM32 (Connect wires accordingly!)
#define RXD_PIN 16 // ESP32 Receive Pin (Connect to STM32 TX)
#define TXD_PIN 17 // ESP32 Transmit Pin (Connect to STM32 RX)
#define RX_BUF_SIZE 1024 // Size of the receive buffer

static const char *TAG = "STM_LISTENER";

void app_main(void)
{
    // 1. UART Hardware Configuration (Must match STM32 speed and format exactly)
    const uart_config_t uart_config = {
        .baud_rate = 9600,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_APB,
    };

    // Configuring UART2 (UART0 is for console, UART1 can conflict, UART2 is the safest)
    uart_param_config(UART_NUM_2, &uart_config);
    uart_set_pin(UART_NUM_2, TXD_PIN, RXD_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    
    // Install UART Driver
    uart_driver_install(UART_NUM_2, RX_BUF_SIZE * 2, 0, 0, NULL, 0);

    ESP_LOGI(TAG, "ESP32 is ready to listen! Waiting for data...");

    // 2. Temporary memory (Buffer) to hold incoming data
    uint8_t* data = (uint8_t*) malloc(RX_BUF_SIZE + 1);

    // 3. Infinite Listening Loop
    while (1) {
        // Listen to the cable to see if anything is coming over UART
        const int rxBytes = uart_read_bytes(UART_NUM_2, data, RX_BUF_SIZE, 1000 / portTICK_PERIOD_MS);
        
        // If a packet larger than 0 bytes arrives:
        if (rxBytes > 0) {
            data[rxBytes] = '\0'; // Null-terminate the string to avoid printing garbage characters
            ESP_LOGI(TAG, "RECEIVED PACKET: %s", (char*)data); // Print the data to the terminal
        }
    }
    
    free(data);
}