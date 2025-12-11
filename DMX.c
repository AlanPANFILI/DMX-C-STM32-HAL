/*
 * DMX.c
 *
 *  Created on: 11 déc. 2025
 *      Author: alan
 */
#include "DMX.h"
#include "main.h"
uint8_t DMXTable[SizeDMX] = {0};
uint16_t ListeObjetDMX[SizeDMX] = {0};
UART_HandleTypeDef *UartDMX;


uint8_t InitDMX(UART_HandleTypeDef *huartDMX){
	UartDMX = huartDMX;
	return 1;
}

uint8_t SendDMX(void){

	uint8_t zero = 0x00;
	uint8_t startCode  = 0x00;
	uint32_t InitialBaud = UartDMX->Init.BaudRate;

	UartDMX->Init.BaudRate = 9600;
	HAL_UART_Init(UartDMX);
	HAL_UART_Transmit(UartDMX, &zero, 1, HAL_MAX_DELAY);
	UartDMX->Init.BaudRate = InitialBaud;
	HAL_UART_Init(UartDMX);


	if(HAL_UART_Transmit(UartDMX, &startCode, 1, HAL_MAX_DELAY) == HAL_ERROR ){
			return 0;
	}
	if(HAL_UART_Transmit(UartDMX, DMXTable, SizeDMX, HAL_MAX_DELAY) == HAL_ERROR ){
		return 0;
	}
	else{
		return 1;
	}

}

uint8_t InitObjetDMX(uint16_t NbObjet, uint16_t AdressObjet, uint16_t SizeObjet ){
	if (NbObjet == 0){
		return 0;
	}
    if (AdressObjet == 0) {
        return 0;
    }

    // (0–511)
    uint16_t AdressObjetAdapt = AdressObjet - 1;


	if(SizeObjet + AdressObjetAdapt > SizeDMX){
		return 0;
	}

	for(uint16_t VarListOjetDMX = AdressObjetAdapt ; VarListOjetDMX < AdressObjetAdapt + SizeObjet; VarListOjetDMX++){
		if(ListeObjetDMX[VarListOjetDMX] != 0){
			return 0;
		}
	}

	for(uint16_t VarListOjetDMX = AdressObjetAdapt ; VarListOjetDMX < AdressObjetAdapt + SizeObjet; VarListOjetDMX++){
		ListeObjetDMX[VarListOjetDMX] = NbObjet;
	}

	return 1;
}



uint8_t SetObjetValueDMX(uint16_t NbObjet,uint8_t *TableauValeurObjet){
	uint8_t CheckError = 0;
	uint16_t indexInObject = 0;
	for(uint16_t VarListOjetDMX = 0; VarListOjetDMX < SizeDMX; VarListOjetDMX++){
		if(ListeObjetDMX[VarListOjetDMX] == NbObjet){
			DMXTable[VarListOjetDMX] = TableauValeurObjet[indexInObject];
			indexInObject++;
			CheckError = 1;
		}
	}
	if(CheckError == 0){
		return 0;
	}
	return 1;
}


