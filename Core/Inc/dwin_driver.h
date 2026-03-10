#ifndef DWIN_DRIVER_H
#define DWIN_DRIVER_H

#include "main.h"

#define DWIN_HEADER1 0x5A
#define DWIN_HEADER2 0xA5

/* Frame structure for DGUS II */
typedef struct {
    uint8_t header1;
    uint8_t header2;
    uint8_t length;
    uint8_t command;
    uint8_t data[255];
} DWIN_Frame_t;

/* Initialize UART for DWIN communication */
void DWIN_Init(UART_HandleTypeDef *huart);

/* Send command to write data to VP address */
void DWIN_WriteVP(uint16_t vp_addr, uint8_t *data, uint8_t len);

/* Write text string to VP address */
void DWIN_WriteText(uint16_t vp_addr, const char *text);

/* Change page */
void DWIN_ChangePage(uint16_t page_id);

/* Process received characters (Call in UART interrupt) */
void DWIN_ProcessRxChar(uint8_t rxChar);

/* Task to handle received frames */
void DWIN_HandleRxTask(void);

#endif /* DWIN_DRIVER_H */
