/*
 * uart_processing.c
 *
 *  Created on: Aug 12, 2025
 *      Author: Ivan
 */



#include "./Project/shared.h"
#include "./Project/GNSS/uartProc_GNSS.h"
#include "./Project/GNSS/NMEA.h"
#include "./Project/uart_processing.h"
#include "main.h"
#include <stdlib.h>//abs
#include <string.h>//memset
#include <stdio.h>

typedef struct{
	uint8_t code_command;
	uint8_t type_dp;
	uint8_t gps_activity;
}UART_AB_Command9;//ответ на 9 команду
UART_AB_Command9 uart_comm9;
#define STRUCT_SIZE_COMMAND9 (sizeof(struct UART_AB_Command9))

#define SIZEBUF_uart_rx_buf_com9 9 //12
uint8_t uart_rx_buf_com9[SIZEBUF_uart_rx_buf_com9]={0,};
int size_uart_rx_buf_com9=0;

#define SIZEBUF_uart_rx_buf_com2 16 //12
uint8_t uart_rx_buf_com2[SIZEBUF_uart_rx_buf_com2]={0,};
int size_uart_rx_buf_com2=0;

//прерывания от GPS
volatile uint8_t uartRxFullIRDone = 0; //сработало прерывание по полному буферу
volatile uint8_t uartRxHalfIRDone = 0; //сработало прерывание по половине

volatile uint8_t uartRx_DPFullIRDone = 0; //сработало прерывание по полному буферу
volatile uint8_t uartRx_DPHalfIRDone = 0; //сработало прерывание по половине
uint16_t uartDpiRxSize_Done=0;
//отладка
//volatile uint8_t statusDP_debug =0;
uint8_t* tmpBuf_test =0;
//прерывания от АБ
volatile uint8_t uartRxABDone = 0;//сработало прерывание на прием от АБ
uint16_t uartRxSize_Done=0;
volatile uint8_t uartTxIRDone_AB = 0; //сработало прерывание на отправку в АБ
//прерывания от ДП
volatile uint8_t uartRxDPDone = 0;//сработало прерывание на прием от ДП
volatile uint8_t uartTxDPDone = 0;//сработало прерывание на отправку в ДП

//volatile uint8_t out_AB =0;//Отладка

char enResetUART=1;//разрешить переинициализацию UART

short status_UART=0;//1=startRecieving 2=RxHalf 3=RxCplt //отладка
short status_UART_AB=0;//1-send 2=startRecieving 3=finishRecieving 4=TxCplt

uint8_t* pData_GPS = 0;
uint16_t size_gps = 0;
uint8_t isRTK_GPS =0;
//буфер приема от АБ
#define SIZEBUF_uart_rx_buf_AB 20 // 20
uint8_t uart_rx_buf_AB[SIZEBUF_uart_rx_buf_AB]={0,};

void buffer_gps(uint8_t* buf_gps,uint16_t size);
void uart_transmitAB(const uint8_t *pData, uint16_t Size);
char tr_busy=0;

void fillBuff_com9(int8_t typeDP)//typeDPI 1=DPI 2=DP32 3=Encoder
{
	int8_t retDP=-1;
	isRTK_GPS = gParams.isRTK_GPS;//запрос параметра какой тип в GPS_FORA ONE включен

//-----Модифицированный вариант ответа на команду
	uart_rx_buf_com9[0]=0x5A;
	uart_rx_buf_com9[1]=0xA5;
	//uart_rx_buf_com9[2]=5;
	uart_rx_buf_com9[3]=0x9;
	uart_rx_buf_com9[4]=retDP;
	uart_rx_buf_com9[5]=gParams.isGPS?1:-1;
	uart_rx_buf_com9[6]=isRTK_GPS;
	uart_rx_buf_com9[7]='>';
	size_uart_rx_buf_com9=8;
	uart_rx_buf_com9[2]=size_uart_rx_buf_com9-3;//размер буфера начиная с 3 индекса включительно

	if(size_uart_rx_buf_com9>=53){
		uart_rx_buf_com9[0]=0x5A;
		uart_rx_buf_com9[1]=0xA5;
		//uart_rx_buf_com9[2]=5;
		uart_rx_buf_com9[3]=0x9;
		uart_rx_buf_com9[4]=retDP;
		uart_rx_buf_com9[5]=gParams.isGPS?1:-1;
		uart_rx_buf_com9[6]=isRTK_GPS;
		uart_rx_buf_com9[7]=0;
		uart_rx_buf_com9[8]='>';
		size_uart_rx_buf_com9=9;
		uart_rx_buf_com9[2]=size_uart_rx_buf_com9-4;//размер буфера начиная с 3 индекса включительно
	}
}

void uart_Handler(void){

	if(uartRxABDone){
		uartRxABDone = 0;
		char isTransmit=0;

		if(uart_rx_buf_AB[0] == 0xab && uart_rx_buf_AB[1] == 0xba){
		//	  info_gps_dp();
			if(uart_rx_buf_AB[2]+3<=uartRxSize_Done){
				if(uart_rx_buf_AB[3]=='G'){//ответ на GPS
					//f_debug(1);
					int tmpSize;
					uint8_t* tmpBuf=dpi_getGPS_buffer(&tmpSize);
					isTransmit=1;
					uart_transmitAB(tmpBuf, tmpSize);
					//uart_transmitAB(uart_rezult_buf_out_AB, SIZEBUF_result_out_ab);
			//      HAL_UART_Transmit_DMA(&huart3, uart_rx_buf_com9, SIZEBUF_uart_rx_buf_com9);
				}else if(uart_rx_buf_AB[3]==0x9){//ответ на 9 команду
					//f_debug(2);
//					if(uart_rx_buf_AB[4]==1){//отладка
//						statusDP_debug=gParams.type_DP;
//					}
					fillBuff_com9(uart_rx_buf_AB[4]);
					isTransmit=1;
					uart_transmitAB(uart_rx_buf_com9, size_uart_rx_buf_com9);
				}else if(uart_rx_buf_AB[3]==0x2){//версия
					int tmpSize;
					uart_rx_buf_com2[0]=0x5A;
					uart_rx_buf_com2[1]=0xA5;
					tmpSize=sprintf((char*)&uart_rx_buf_com2[3],"v%d.%d.%d>",VER_a,VER_b,VER_c);
					uart_rx_buf_com2[2]=tmpSize;
					tmpSize+=3;//размер преамбулы+поле размер
					isTransmit=1;
					uart_transmitAB(uart_rx_buf_com2, tmpSize);
				}

			}
		}

		if(isTransmit==0){
			uart_startRecieving_AB();
		}

	}

	if(uartTxIRDone_AB){
		uartTxIRDone_AB = 0;
//		dist = 0;
		uart_startRecieving_AB();
	}
}

void HAL_UART_RxHalfCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart == &huart1){
		status_UART=2;//1=startRecieving 2=RxHalf 3=RxCplt //отладка
		uartRxHalfIRDone = 1; //сработало прерывание по половине
	}
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) //Callback от UART RX
{
	if(huart == &huart1){//GPS
		//HAL_UART_DMAStop(huart);
		status_UART=3;//1=startRecieving 2=RxHalf 3=RxCplt //отладка
		uartRxFullIRDone = 1; //сработало прерывание по полному буферу
	}
}
// Обработчик ошибок UART
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1 && enResetUART) { //GPS
        /* Сброс ошибок и восстановление работы */
        HAL_UART_DeInit(huart);
        HAL_UART_Init(huart);
        uartRxFullIRDone = 0;
        uartRxHalfIRDone = 0;
        uart_startRecieving_GNSS();
    }
}
