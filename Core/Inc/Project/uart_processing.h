/*
 * uart_processing.h
 *
 *  Created on: Aug 12, 2025
 *      Author: Ivan
 */

#ifndef INC_UART_PROCESSING_H_
#define INC_UART_PROCESSING_H_

void uart_Handler(void);
void uart_startRecieving_AB(void);
void info_gps_dp(void);
void fillBuff_com9(int8_t typeDP);

#endif /* INC_UART_PROCESSING_H_ */
