/*
 * analod_driver.h
 *
 *  Created on: Jun 10, 2026
 *      Author: ivanov.y
 */

#ifndef ANALOD_DRIVER_H_
#define ANALOD_DRIVER_H_

typedef struct
{
  uint32_t TimeSeconds;
  uint32_t TimeMicroseconds;
  uint32_t TimeCalcSeconds;
  uint32_t TimeCalcMicroseconds;

  uint16_t Led740_1;
  uint16_t Led740_2;
  uint16_t Led740_3;
  uint16_t Led740_4;

  uint16_t Led740_Bgd_1;
  uint16_t Led740_Bgd_2;
  uint16_t Led740_Bgd_3;
  uint16_t Led740_Bgd_4;

  uint16_t Led850_1;
  uint16_t Led850_2;
  uint16_t Led850_3;
  uint16_t Led850_4;

  uint16_t Led850_Bgd_1;
  uint16_t Led850_Bgd_2;
  uint16_t Led850_Bgd_3;
  uint16_t Led850_Bgd_4;


}MesurementData_t;

#endif /* ANALOD_DRIVER_H_ */
