#include "stm32f401.h"
#include "gpio.h"



static void delay(volatile uint32_t count){
    while(count--){
        __asm("nop");
    }
}

int main(void){

    //Configurare LED Onboard (PA5)- output
    GPIO_Handle_t led;
    led.pGPIOx = GPIOA;
    led.GPIO_PinConfig.PinNumber = GPIO_PIN_NO_5;
    led.GPIO_PinConfig.PinMode = GPIO_MODE_OUT;
    led.GPIO_PinConfig.PinSpeed = GPIO_SPEED_LOW;
    led.GPIO_PinConfig.PinOpType = GPIO_OTYPE_PP;
    led.GPIO_PinConfig.PinPuPd = GPIO_NO_PUPD;

    //Configurare Pin PA1 - output
    GPIO_Handle_t pin_out;
    pin_out.pGPIOx= GPIOA;
    pin_out.GPIO_PinConfig.PinNumber = GPIO_PIN_NO_1;
    pin_out.GPIO_PinConfig.PinMode = GPIO_MODE_OUT;
    pin_out.GPIO_PinConfig.PinSpeed = GPIO_SPEED_LOW;
    pin_out.GPIO_PinConfig.PinOpType = GPIO_OTYPE_PP;
    pin_out.GPIO_PinConfig.PinPuPd = GPIO_NO_PUPD;

    //Config PA4 - input
    GPIO_Handle_t pin_in;
    pin_in.pGPIOx = GPIOA;
    pin_in.GPIO_PinConfig.PinNumber = GPIO_PIN_NO_4;
    pin_in.GPIO_PinConfig.PinMode   = GPIO_MODE_IN;
    pin_in.GPIO_PinConfig.PinSpeed  = GPIO_SPEED_LOW;
    pin_in.GPIO_PinConfig.PinPuPd   = GPIO_NO_PUPD;

    //Pornire ceas GPIOA
    GPIO_PeriClockControl(GPIOA, ENABLE);

    //Initializare pini
    GPIO_Init(&led);
    GPIO_Init(&pin_out);
    GPIO_Init(&pin_in);

    //Blink LED PA5 (6 toggle-uri)
    for(int i=0; i<10; i++){
        GPIO_ToggleOutputPin(GPIOA, GPIO_PIN_NO_5);
        delay(300000); // Delay mare, vizibil cu ochiul liber
    }

    //Stinge LED
    GPIO_WriteToOutputPin(GPIOA, GPIO_PIN_NO_5, GPIO_PIN_RESET);

    //Loopback PA1->PA5

    //Trimitere HIGH pe PA1
    GPIO_WriteToOutputPin(GPIOA,GPIO_PIN_NO_1,GPIO_PIN_SET);
    delay(10000);
    uint32_t val_high = GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_NO_4);
    
    //Trimitere LOW pe PA1
    GPIO_WriteToOutputPin(GPIOA,GPIO_PIN_NO_1,GPIO_PIN_RESET);
    delay(10000);
    uint32_t val_low = GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_NO_4);

    if(val_high && !val_low ){
        GPIO_WriteToOutputPin(GPIOA,GPIO_PIN_NO_5,GPIO_PIN_SET);
    }else{
        while(1){
            GPIO_WriteToOutputPin(GPIOA,GPIO_PIN_NO_5,GPIO_PIN_RESET);
            delay(80000);
        }
    }

    while(1);
    
    return 0;
}



