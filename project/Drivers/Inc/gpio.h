#ifndef GPIO_H 
#define GPIO_H

#include <stdint.h>
#include "stm32f401.h"
#define _vo volatile


typedef struct{
    _vo uint32_t    MODER;
    _vo uint32_t    OTYPER;
    _vo uint32_t    OSPEEDR;
    _vo uint32_t    PUPDR;
    _vo uint32_t    IDR;
    _vo uint32_t    ODR;
    _vo uint32_t    BSRR;
    _vo uint32_t    LCKR;
    _vo uint32_t    AFR[2];

}GPIO_RegDef_t;

typedef struct{
    uint8_t     PinNumber;
    uint8_t     PinMode;
    uint8_t     PinSpeed;
    uint8_t     PinPuPd;
    uint8_t     PinOpType;
    uint8_t     PinAltFun;
}GPIO_PinConfig_t;

typedef struct{
    GPIO_RegDef_t *pGPIOx;
    GPIO_PinConfig_t GPIO_PinConfig;
}GPIO_Handle_t;

#define GPIO_PIN_NO_0       0
#define GPIO_PIN_NO_1       1
#define GPIO_PIN_NO_2       2
#define GPIO_PIN_NO_3       3
#define GPIO_PIN_NO_4       4
#define GPIO_PIN_NO_5       5
#define GPIO_PIN_NO_6       6
#define GPIO_PIN_NO_7       7
#define GPIO_PIN_NO_8       8
#define GPIO_PIN_NO_9       9
#define GPIO_PIN_NO_10      10
#define GPIO_PIN_NO_11      11
#define GPIO_PIN_NO_12      12
#define GPIO_PIN_NO_13      13
#define GPIO_PIN_NO_14      14
#define GPIO_PIN_NO_15      15

//moduri non-intrerupere
#define GPIO_MODE_IN        0
#define GPIO_MODE_OUT       1
#define GPIO_MODE_ALTFN     2
#define GPIO_MODE_ANLG      3

//moduri intrerupere
#define GPIO_MODE_IT_FT     4 
#define GPIO_MODE_IT_RT     5 
#define GPIO_MODE_IT_RFT    6


#define GPIO_SPEED_LOW      0
#define GPIO_SPEED_MEDIUM   1
#define GPIO_SPEED_HIGH     2
#define GPIO_SPEED_VHIGH    3           

#define GPIO_NO_PUPD        0
#define GPIO_PU_PIN         1
#define GPIO_PD_PIN         2

#define GPIO_OTYPE_PP       0
#define GPIO_OTYPE_OD       1

#define NO_PR_BITS_IMPLEMENTED 4

void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint32_t EN_DI);
void GPIO_Init(GPIO_Handle_t *pHandle);
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);
uint32_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint32_t PinNo);
uint32_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx,uint32_t PinNo, uint32_t value);
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint32_t value);
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint32_t PinNo);

void GPIO_IRQITConfig(uint8_t IRQNumber,uint8_t ENorDI);
void GPIO_IRQPriorityConfig(uint8_t IRQNumber,uint8_t IRQPriority);
void GPIO_IRQHandling (uint8_t PinNumber);
#endif