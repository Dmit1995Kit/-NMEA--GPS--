/*
 * NMEA.h
 *
 *  Created on: Aug 12, 2025
 *      Author: Ivan
 */

#ifndef INC_PROJECT_GNSS_NMEA_H_
#define INC_PROJECT_GNSS_NMEA_H_

// Время в часах, минутах, секундах
typedef struct {
	int hour;
	int min;
	int sec;
	int msec;
}TIME;

typedef struct{
	int calculation;
}COORDINATE_CALC;

// Координаты + направление (NS/EW)
typedef struct {
	float latitude;
	char NS;
	float longitude;
	char EW;
	float altitude;
	char unit;
}LOCATION;

//Высота и единицы измерения
typedef struct {
	float altitude;
	char unit;
}ALTITUDE;

//Дата
typedef struct {
	int Day;
	int Mon;
	int Yr;
}DATE;

//Набор данных из GGA
typedef struct {
	LOCATION lcation;
	TIME tim;
	int isfixValid;
	ALTITUDE alt;
	int numofsat;
	COORDINATE_CALC calc;
}GGASTRUCT;

//Набор данных из RMC
typedef struct {
	DATE date;
	float speed;
	float course;
	int isValid;
}RMCSTRUCT;

//Объединение наборов GGA и RMC
typedef struct {
	GGASTRUCT ggastruct;
	RMCSTRUCT rmcstruct;
}GPSSTRUCT;

int decodeGGA (char *GGAbuffer, GGASTRUCT *gga);

int decodeRMC (char *RMCbuffer, RMCSTRUCT *rmc);

#endif /* INC_PROJECT_GNSS_NMEA_H_ */
