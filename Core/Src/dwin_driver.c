#include "dwin_driver.h"
#include "ui_app.h"
#include <string.h>

static UART_HandleTypeDef *dwin_uart;

#define RX_BUF_SIZE 256
static uint8_t rx_buffer[RX_BUF_SIZE];
static uint16_t rx_index = 0;
static uint8_t rx_char;

static uint8_t msg_ready = 0;
static DWIN_Frame_t rx_frame;

void DWIN_Init(UART_HandleTypeDef *huart) {
    dwin_uart = huart;
    HAL_UART_Receive_IT(dwin_uart, &rx_char, 1);
}

void DWIN_WriteVP(uint16_t vp_addr, uint8_t *data, uint8_t len) {
    uint8_t tx_buf[255];
    uint8_t idx = 0;
    
    tx_buf[idx++] = DWIN_HEADER1;
    tx_buf[idx++] = DWIN_HEADER2;
    tx_buf[idx++] = len + 3; /* length of data + command + vp_addr */
    tx_buf[idx++] = 0x82; /* Write variables command */
    tx_buf[idx++] = (vp_addr >> 8) & 0xFF;
    tx_buf[idx++] = vp_addr & 0xFF;
    
    for (uint8_t i = 0; i < len; i++) {
        tx_buf[idx++] = data[i];
    }
    
    HAL_UART_Transmit(dwin_uart, tx_buf, idx, HAL_MAX_DELAY);
}

void DWIN_WriteText(uint16_t vp_addr, const char *text) {
    uint8_t len = strlen(text);
    DWIN_WriteVP(vp_addr, (uint8_t*)text, len);
}

void DWIN_ChangePage(uint16_t page_id) {
    uint8_t tx_buf[10];
    tx_buf[0] = DWIN_HEADER1;
    tx_buf[1] = DWIN_HEADER2;
    tx_buf[2] = 0x04;
    tx_buf[3] = 0x80; /* System variable write */
    tx_buf[4] = 0x03; /* PIC_ID */
    tx_buf[5] = (page_id >> 8) & 0xFF;
    tx_buf[6] = page_id & 0xFF;
    
    HAL_UART_Transmit(dwin_uart, tx_buf, 7, HAL_MAX_DELAY);
}

void DWIN_ProcessRxChar(uint8_t rxChar) {
    if (rx_index == 0 && rxChar != DWIN_HEADER1) return;
    if (rx_index == 1 && rxChar != DWIN_HEADER2) { rx_index = 0; return; }
    
    rx_buffer[rx_index++] = rxChar;
    
    if (rx_index > 2) {
        uint8_t len = rx_buffer[2];
        if (rx_index >= (len + 3)) {
            /* Full frame received */
            rx_frame.header1 = rx_buffer[0];
            rx_frame.header2 = rx_buffer[1];
            rx_frame.length = rx_buffer[2];
            rx_frame.command = rx_buffer[3];
            memcpy(rx_frame.data, &rx_buffer[4], len - 1);
            
            msg_ready = 1;
            rx_index = 0;
        }
    }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == dwin_uart->Instance) {
        DWIN_ProcessRxChar(rx_char);
        HAL_UART_Receive_IT(dwin_uart, &rx_char, 1);
    }
}

void DWIN_HandleRxTask(void) {
    if (msg_ready) {
        msg_ready = 0;
        if (rx_frame.command == 0x83) { /* Read variables / feedback */
            uint16_t vp_addr = (rx_frame.data[0] << 8) | rx_frame.data[1];
            uint8_t data_len = rx_frame.data[2]; /* word length */
            uint16_t value = (rx_frame.data[3] << 8) | rx_frame.data[4]; /* Assume 1 word for simplify */
            
            UI_HandleEvent(vp_addr, value);
        }
    }
}
