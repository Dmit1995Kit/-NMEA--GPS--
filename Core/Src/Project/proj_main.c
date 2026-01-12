
#include "./Project/shared.h"
#include "./Project/proj_main.h"
#include "./Project/GNSS/uartProc_GNSS.h"
#include "./Project/uart_processing.h"

void proj_main()
{
	//volatile const char *ch = ";V-F-BIN;ver: "VER_PROG(VER_a,VER_b,VER_c)";CHIP_ID="STM_CHAR_ID(S_H_I_P_ID)";MODULE_ID="STM_CHAR_ID(M_O_D_U_L_E_ID)";";(void)ch;//0x8008b00
	//volatile const char *ch = ";V-F-BIN;ver: "VER_PROG(VER_a,VER_b,VER_c);(void)ch;//0x8008b00

		uart_GNSS_init();

		uart_startRecieving_GNSS();//Здесь я начинаю принимать данные от gps


		//fillBuff_com9(DP_DP32);//отладка
		while (1){
			//хэндлеры
			uart_Handler_GNSS();

		}//while (1)
}
