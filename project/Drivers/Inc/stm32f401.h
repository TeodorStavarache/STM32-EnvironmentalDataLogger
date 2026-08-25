#ifndef    STM32F401_H
#define    STM32F401_H


#include "stdint.h"

#define _vo volatile

#define ENABLE      1
#define DISABLE     0
#define SET         1
#define RESET       0


#define FLASH_BASEADDR      0x08000000U
#define ROM_BASEADDR        0x1FFF0000U
#define SRAM1_BASEADDR      0x20000000U

#define SRAM_BASEADDR       SRAM1_BASEADDR

#define PERIPH_BASEADDR     0x40000000U
#define APB1_BASEADDR       PERIPH_BASEADDR
#define APB2_BASEADDR       0x40010000U
#define AHB1_BASEADDR       0x40020000U
#define AHB2_BASEADDR       0x50000000U

//Adrese periferice magistrala AHB1/AHB2
#define GPIOA_BASEADDR      (AHB1_BASEADDR + 0x0000U)     
#define GPIOB_BASEADDR      (AHB1_BASEADDR + 0x0400U)     
#define GPIOC_BASEADDR      (AHB1_BASEADDR + 0x0800U)     
#define GPIOD_BASEADDR      (AHB1_BASEADDR + 0x0C00U)     
#define GPIOE_BASEADDR      (AHB1_BASEADDR + 0x1000U)     
#define GPIOH_BASEADDR      (AHB1_BASEADDR + 0x1C00U)

#define CRC_BASEADDR        (AHB1_BASEADDR + 0x3000U)
#define RCC_BASEADDR        (AHB1_BASEADDR + 0x3800U)
#define FLASH_REG_BASEADDR  (AHB1_BASEADDR + 0x3C00U)
#define DMA1_BASEADDR       (AHB1_BASEADDR + 0X6000U)
#define DMA2_BASEADDR       (AHB1_BASEADDR + 0X6400U)

#define USB_OTG_FS_BASEADDR (AHB2_BASEADDR + 0x0000U) 

//Adrese periferice magistrala APB1/APB2
#define TIM2_BASEADDR       (APB1_BASEADDR + 0x0000U)
#define TIM3_BASEADDR       (APB1_BASEADDR + 0x0400U)
#define TIM4_BASEADDR       (APB1_BASEADDR + 0x0800U)
#define TIM5_BASEADDR       (APB1_BASEADDR + 0x0C00U)
#define RTC_BKP_BASEADDR    (APB1_BASEADDR + 0x2800U)
#define WWDG_BASEADDR       (APB1_BASEADDR + 0x2C00U)
#define IWDG_BASEADDR       (APB1_BASEADDR + 0x3000U)
#define I2S2_EXT_BASEADDR   (APB1_BASEADDR + 0x3400U)
#define SPI2_I2S2_BASEADDR  (APB1_BASEADDR + 0x3800U)
#define SPI3_I2S3_BASEADDR  (APB1_BASEADDR + 0x3C00U)
#define I2S3_EXT_BASEADDR   (APB1_BASEADDR + 0x4000U)
#define USART2_BASEADDR     (APB1_BASEADDR + 0x4400U)
#define I2C1_BASEADDR       (APB1_BASEADDR + 0x5400U)
#define I2C2_BASEADDR       (APB1_BASEADDR + 0x5800U)
#define I2C3_BASEADDR       (APB1_BASEADDR + 0x5C00U)
#define PWR_BASEADDR        (APB1_BASEADDR + 0x7000U)

#define TIM1_BASEADDR       (APB2_BASEADDR + 0x0000U)
#define USART1_BASEADDR     (APB2_BASEADDR + 0x1000U)
#define USART6_BASEADDR     (APB2_BASEADDR + 0x1400U)
#define ADC1_BASEADDR       (APB2_BASEADDR + 0x2000U)
#define SDIO_BASEADDR       (APB2_BASEADDR + 0x2C00U)
#define SPI1_BASEADDR       (APB2_BASEADDR + 0x3000U)
#define SPI4_BASEADDR       (APB2_BASEADDR + 0x3400U)
#define SYSCFG_BASEADDR     (APB2_BASEADDR + 0x3800U)
#define EXTI_BASEADDR       (APB2_BASEADDR + 0x3C00U)
#define TIM9_BASEADDR       (APB2_BASEADDR + 0x4000U)
#define TIM10_BASEADDR      (APB2_BASEADDR + 0x4400U)
#define TIM11_BASEADDR      (APB2_BASEADDR + 0x4800U)


//Registre NVIC

#define NVIC_ISER0 ((_vo uint32_t*)0xE000E100)
#define NVIC_ISER1 ((_vo uint32_t*)0xE000E104)
#define NVIC_ISER2 ((_vo uint32_t*)0xE000E108)

#define NVIC_ICER0 ((_vo uint32_t*)0xE000E180)
#define NVIC_ICER1 ((_vo uint32_t*)0xE000E184)
#define NVIC_ICER2 ((_vo uint32_t*)0xE000E188)

#define NVIC_PR_BASEADDR ((_vo uint32_t*)0xE000E400)


#define GPIOA       ((GPIO_RegDef_t*)GPIOA_BASEADDR)
#define GPIOB       ((GPIO_RegDef_t*)GPIOB_BASEADDR)
#define GPIOC       ((GPIO_RegDef_t*)GPIOC_BASEADDR)
#define GPIOD       ((GPIO_RegDef_t*)GPIOD_BASEADDR)
#define GPIOE       ((GPIO_RegDef_t*)GPIOE_BASEADDR)
#define GPIOH       ((GPIO_RegDef_t*)GPIOH_BASEADDR)

#define GPIO_BASEADDR_TO_CODE(x) \
    ((x == GPIOA)?0:\
    (x == GPIOB)?1:\
    (x == GPIOC)?2:\
    (x == GPIOD)?3:\
    (x == GPIOE)?4:\
    (x == GPIOH)?7:0)

#define GPIOA_REG_RESET()   do{RCC->AHB1RSTR |= (1<<0); RCC->AHB1RSTR &= ~(1<<0);}while(0)
#define GPIOB_REG_RESET()   do{RCC->AHB1RSTR |= (1<<1); RCC->AHB1RSTR &= ~(1<<1);}while(0)
#define GPIOC_REG_RESET()   do{RCC->AHB1RSTR |= (1<<2); RCC->AHB1RSTR &= ~(1<<2);}while(0)
#define GPIOD_REG_RESET()   do{RCC->AHB1RSTR |= (1<<3); RCC->AHB1RSTR &= ~(1<<3);}while(0)
#define GPIOE_REG_RESET()   do{RCC->AHB1RSTR |= (1<<4); RCC->AHB1RSTR &= ~(1<<4);}while(0)
#define GPIOH_REG_RESET()   do{RCC->AHB1RSTR |= (1<<7); RCC->AHB1RSTR &= ~(1<<7);}while(0)





typedef struct{
    _vo uint32_t    MEMRMP;
    _vo uint32_t    PMC;
    _vo uint32_t    EXTICR[4];
    uint32_t        RESERVED1[2];
    _vo uint32_t    CMPCR;
    uint32_t        RESERVED2[2];
    _vo uint32_t    CFGR;


}SYSCFG_RegDef_t;

#define SYSCFG      ((SYSCFG_RegDef_t*)SYSCFG_BASEADDR)


typedef struct{
    _vo uint32_t    CR;
    _vo uint32_t    PLLCFGR;
    _vo uint32_t    CFGR;
    _vo uint32_t    CIR;
    _vo uint32_t    AHB1RSTR;
    _vo uint32_t    AHB2RSTR;
    uint32_t    RESERVED1[2];
    _vo uint32_t    APB1RSTR;
    _vo uint32_t    APB2RSTR;
    uint32_t    RESERVED2[2];
    _vo uint32_t    AHB1ENR;
    _vo uint32_t    AHB2ENR;
    uint32_t    RESERVED3[2];
    _vo uint32_t    APB1ENR;
    _vo uint32_t    APB2ENR;
    uint32_t    RESERVED4[2];
    _vo uint32_t    AHB1LPENR;
    _vo uint32_t    AHB2LPENR;
    uint32_t    RESERVED5[2];
    _vo uint32_t    APB1LPENR;
    _vo uint32_t    APB2LPENR;
    uint32_t    RESERVED6[2];
    _vo uint32_t    BDCR;
    _vo uint32_t    CSR;
    uint32_t    RESERVED7[2];
    _vo uint32_t    SSCGR;
    _vo uint32_t    PLLI2SCFGR;
    _vo uint32_t    RESERVED8;
    _vo uint32_t    DCKCFGR;    

}RCC_RegDef_t;

#define RCC         ((RCC_RegDef_t*)RCC_BASEADDR) 

typedef struct{
    _vo uint32_t    IMR;
    _vo uint32_t    EMR;
    _vo uint32_t    RTSR;
    _vo uint32_t    FTSR;
    _vo uint32_t    SWIER;
    _vo uint32_t    PR;
}EXTI_RegDef_t;

#define EXTI        ((EXTI_RegDef_t*)EXTI_BASEADDR)

#define IRQ_NO_EXTI0       6
#define IRQ_NO_EXTI1       7
#define IRQ_NO_EXTI2       8
#define IRQ_NO_EXTI3       9
#define IRQ_NO_EXTI4       10
#define IRQ_NO_EXTI9_5     23
#define IRQ_NO_EXTI15_10   40
#define IRQ_NO_SPI1        35
#define IR1_NO_SPI2        36 
#define IR1_NO_SPI3        51
#define IR1_NO_SPI4        
#define IR1_NO_I2C1_EV     31
#define IR1_NO_I2C1_ER     32 

#define IRQ_NO_USART1      37  // USART1 global interrupt
#define IRQ_NO_USART2      38  // USART2 global interrupt
#define IRQ_NO_USART6      71  // USART6 global interrupt






#define GPIOA_PCLK_EN()      (RCC->AHB1ENR |= (1 << 0))
#define GPIOB_PCLK_EN()      (RCC->AHB1ENR |= (1 << 1))
#define GPIOC_PCLK_EN()      (RCC->AHB1ENR |= (1 << 2))
#define GPIOD_PCLK_EN()      (RCC->AHB1ENR |= (1 << 3))
#define GPIOE_PCLK_EN()      (RCC->AHB1ENR |= (1 << 4))
#define GPIOH_PCLK_EN()      (RCC->AHB1ENR |= (1 << 7))

#define GPIOA_PCLK_DI()      (RCC->AHB1ENR &= ~(1 << 0))
#define GPIOB_PCLK_DI()      (RCC->AHB1ENR &= ~(1 << 1))
#define GPIOC_PCLK_DI()      (RCC->AHB1ENR &= ~(1 << 2))
#define GPIOD_PCLK_DI()      (RCC->AHB1ENR &= ~(1 << 3))
#define GPIOE_PCLK_DI()      (RCC->AHB1ENR &= ~(1 << 4))
#define GPIOH_PCLK_DI()      (RCC->AHB1ENR &= ~(1 << 7))

#define I2C1_PCLK_EN()      (RCC->APB1ENR |= (1 << 21))
#define I2C2_PCLK_EN()      (RCC->APB1ENR |= (1 << 22))
#define I2C3_PCLK_EN()      (RCC->APB1ENR |= (1 << 23))

#define I2C1_PCLK_DI()      (RCC->APB1ENR &= ~(1 << 21))
#define I2C2_PCLK_DI()      (RCC->APB1ENR &= ~(1 << 22))
#define I2C3_PCLK_DI()      (RCC->APB1ENR &= ~(1 << 23))


#define SPI1_PCLK_EN()      (RCC->APB2ENR |= (1 << 12))
#define SPI4_PCLK_EN()      (RCC->APB2ENR |= (1 << 13))

#define SPI1_PCLK_DI()      (RCC->APB2ENR &= ~(1 << 12))
#define SPI4_PCLK_DI()      (RCC->APB2ENR &= ~(1 << 13))

#define SYSCFG_PCLK_EN()    (RCC->APB2ENR |= (1 << 14))
#define SYSCFG_PCLK_DI()    (RCC->APB2ENR &= ~(1 << 14))



#define USART1_PCLK_EN()    (RCC->APB2ENR |= (1 << 4))
#define USART2_PCLK_EN()    (RCC->APB1ENR |= (1 << 17))
#define USART6_PCLK_EN()    (RCC->APB2ENR |= (1 << 5))

#define USART1_PCLK_DI()    (RCC->APB2ENR &= ~(1 << 4))
#define USART2_PCLK_DI()    (RCC->APB1ENR &= ~(1 << 17))
#define USART6_PCLK_DI()    (RCC->APB2ENR &= ~(1 << 5))





#define SPI1    ((SPI_RegDef_t*)SPI1_BASEADDR)
#define SPI4    ((SPI_RegDef_t*)SPI4_BASEADDR)

//gotta find its place
#define SPI2    ((SPI_RegDef_t*)SPI2_I2S2_BASEADDR)
#define SPI3    ((SPI_RegDef_t*)SPI3_I2S3_BASEADDR)

#define SPI2_PCLK_EN()      (RCC->APB1ENR |= (1 << 14))
#define SPI3_PCLK_EN()      (RCC->APB1ENR |= (1 << 15))
#define SPI2_PCLK_DI()      (RCC->APB1ENR &= ~(1 << 14))
#define SPI3_PCLK_DI()      (RCC->APB1ENR &= ~(1 << 15))

#define SPI1_REG_RESET()    do{RCC->APB2RSTR |= (1<<12); RCC->APB2RSTR &= ~(1<<12);}while(0)
#define SPI2_REG_RESET()    do{RCC->APB1RSTR |= (1<<14); RCC->APB1RSTR &= ~(1<<14);}while(0)
#define SPI3_REG_RESET()    do{RCC->APB1RSTR |= (1<<15); RCC->APB1RSTR &= ~(1<<15);}while(0)
#define SPI4_REG_RESET()    do{RCC->APB2RSTR |= (1<<13); RCC->APB2RSTR &= ~(1<<13);}while(0)


#define I2C1    ((I2C_RegDef_t*)I2C1_BASEADDR)
#define I2C2    ((I2C_RegDef_t*)I2C2_BASEADDR)
#define I2C3    ((I2C_RegDef_t*)I2C3_BASEADDR)

#define USART1  ((USART_RegDef_t*)USART1_BASEADDR)
#define USART2  ((USART_RegDef_t*)USART2_BASEADDR)
#define USART6  ((USART_RegDef_t*)USART6_BASEADDR)



















#endif