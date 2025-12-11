/*
 * DMX.h
 *
 *  Created on: 11 déc. 2025
 *      Author: alan
 */

#ifndef SRC_DMX_H_
#define SRC_DMX_H_
#include "main.h"

#define SizeDMX 512

extern uint8_t DMXTable[SizeDMX];
extern UART_HandleTypeDef *UartDMX;
extern uint16_t ListeObjetDMX[SizeDMX];

uint8_t InitDMX(UART_HandleTypeDef *huartDMX);
uint8_t SendDMX(void);
uint8_t InitObjetDMX(uint16_t NbObjet, uint16_t AdressObjet, uint16_t SizeObjet);
uint8_t SetObjetValueDMX(uint16_t NbObjet, uint8_t *TableauValeurObjet);
void ClearValueDMX(void);



#endif /* SRC_DMX_H_ */
