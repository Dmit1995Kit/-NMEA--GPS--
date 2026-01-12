/*
 * uartProc_GNSS.h
 *
 *  Created on: Aug 12, 2025
 *      Author: Ivan
 */

#ifndef INC_PROJECT_GNSS_UARTPROC_GNSS_H_
#define INC_PROJECT_GNSS_UARTPROC_GNSS_H_

void uart_GNSS_init(void);
void uart_Handler_GNSS(void);//эту функцию нужно вызывать постоянно
void uart_startRecieving_GNSS(void);
void uart_startRecieving_AB(void);
void uart_sendData(char* buf, int sizeBuf);
void uart_send_char(uint8_t data);
void uart_send_str(char* string, short size);
//int8_t gps_getGps_connect_status(void);
uint8_t* dpi_getGPS_buffer(int* ret_buff_size);

#endif /* INC_PROJECT_GNSS_UARTPROC_GNSS_H_ */
