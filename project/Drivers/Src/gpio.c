#include <stdint.h>
#include "stm32f401.h"
#include "gpio.h"


void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint32_t ENorDI){
    if(ENorDI==ENABLE){
        if(pGPIOx==GPIOA){
            GPIOA_PCLK_EN();
        }else if(pGPIOx==GPIOB){
            GPIOB_PCLK_EN();
        }else if(pGPIOx==GPIOC){
            GPIOC_PCLK_EN();
        }else if(pGPIOx==GPIOD){
            GPIOD_PCLK_EN();
        }else if(pGPIOx==GPIOE){
            GPIOE_PCLK_EN();
        }else if(pGPIOx==GPIOH){
            GPIOH_PCLK_EN();
        }
    }else{
        if(pGPIOx==GPIOA){
            GPIOA_PCLK_DI();
        }else if(pGPIOx==GPIOB){
            GPIOB_PCLK_DI();
        }else if(pGPIOx==GPIOC){
            GPIOC_PCLK_DI();
        }else if(pGPIOx==GPIOD){
            GPIOD_PCLK_DI();
        }else if(pGPIOx==GPIOE){
            GPIOE_PCLK_DI();
        }else if(pGPIOx==GPIOH){
            GPIOH_PCLK_DI();
        }
    }
}

void GPIO_Init(GPIO_Handle_t *pGPIOHandle){
	uint32_t temp=0;
	if(pGPIOHandle->GPIO_PinConfig.PinMode<= GPIO_MODE_ANLG){
		temp=(pGPIOHandle->GPIO_PinConfig.PinMode<<(2*pGPIOHandle->GPIO_PinConfig.PinNumber));
		pGPIOHandle->pGPIOx->MODER &= ~(0x3<<(2*pGPIOHandle->GPIO_PinConfig.PinNumber));
		pGPIOHandle->pGPIOx->MODER |= temp;
	}else{
		if(pGPIOHandle->GPIO_PinConfig.PinMode==GPIO_MODE_IT_FT){
			EXTI->FTSR |= (1<<pGPIOHandle->GPIO_PinConfig.PinNumber);
			EXTI->RTSR &= ~(1<<pGPIOHandle->GPIO_PinConfig.PinNumber);

		}else if(pGPIOHandle->GPIO_PinConfig.PinMode==GPIO_MODE_IT_RT){
			EXTI->RTSR |= (1<<pGPIOHandle->GPIO_PinConfig.PinNumber);
			EXTI->FTSR &= ~(1<<pGPIOHandle->GPIO_PinConfig.PinNumber);

		}else if(pGPIOHandle->GPIO_PinConfig.PinMode==GPIO_MODE_IT_RFT){
			EXTI->RTSR |= (1<<pGPIOHandle->GPIO_PinConfig.PinNumber);
			EXTI->FTSR |= (1<<pGPIOHandle->GPIO_PinConfig.PinNumber);
		}

		uint8_t temp1 = pGPIOHandle->GPIO_PinConfig.PinNumber/4;
		uint8_t temp2 = pGPIOHandle->GPIO_PinConfig.PinNumber % 4;
		uint8_t portcode = GPIO_BASEADDR_TO_CODE(pGPIOHandle->pGPIOx);

		SYSCFG_PCLK_EN();
		SYSCFG->EXTICR[temp1] &= ~(0xF << (temp2 * 4));
		SYSCFG->EXTICR[temp1] |= (portcode << (temp2 * 4));

		EXTI->IMR |= (1<<pGPIOHandle->GPIO_PinConfig.PinNumber);
	}
	temp=0;
	temp=(pGPIOHandle->GPIO_PinConfig.PinSpeed<<(2*pGPIOHandle->GPIO_PinConfig.PinNumber));
	pGPIOHandle->pGPIOx->OSPEEDR &= ~(0x3<<(2*pGPIOHandle->GPIO_PinConfig.PinNumber));
	pGPIOHandle->pGPIOx->OSPEEDR |= temp;

	temp=0;
	temp=(pGPIOHandle->GPIO_PinConfig.PinPuPd<<(2*pGPIOHandle->GPIO_PinConfig.PinNumber));
	pGPIOHandle->pGPIOx->PUPDR &= ~(0x3<<(2*pGPIOHandle->GPIO_PinConfig.PinNumber));
	pGPIOHandle->pGPIOx->PUPDR|=temp;

	temp=0;
	temp=(pGPIOHandle->GPIO_PinConfig.PinOpType<<pGPIOHandle->GPIO_PinConfig.PinNumber);
	pGPIOHandle->pGPIOx->OTYPER &= ~(0x1<<pGPIOHandle->GPIO_PinConfig.PinNumber);
	pGPIOHandle->pGPIOx->OTYPER |=temp;

	temp=0;

	if(pGPIOHandle->GPIO_PinConfig.PinMode==GPIO_MODE_ALTFN){
		uint32_t temp1,temp2;

		temp1=pGPIOHandle->GPIO_PinConfig.PinNumber / 8;
		temp2=pGPIOHandle->GPIO_PinConfig.PinNumber % 8;

		if(temp1 == 0){
			pGPIOHandle->pGPIOx->AFR[0] &= ~(0xF <<(4*temp2));
			pGPIOHandle->pGPIOx->AFR[0] |= pGPIOHandle->GPIO_PinConfig.PinAltFun<<(4*temp2);
		}else{
			pGPIOHandle->pGPIOx->AFR[1] &= ~(0xF <<(4*temp2));
			pGPIOHandle->pGPIOx->AFR[1] |= pGPIOHandle->GPIO_PinConfig.PinAltFun<<(4*temp2);
		}
	}
}

void GPIO_DeInit(GPIO_RegDef_t *pGPIOx){
    if(pGPIOx==GPIOA){
        GPIOA_REG_RESET();
    }else if(pGPIOx==GPIOB){
        GPIOB_REG_RESET();
    }else if(pGPIOx==GPIOC){
        GPIOC_REG_RESET();
    }else if(pGPIOx==GPIOD){
        GPIOD_REG_RESET();
    }else if(pGPIOx==GPIOE){
        GPIOE_REG_RESET();
    }else if(pGPIOx==GPIOH){
        GPIOH_REG_RESET();
    }
}

uint32_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint32_t PinNo){
    return (uint32_t) (pGPIOx->IDR >> PinNo) & 0x00000001;
}

uint32_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx){
    return (uint32_t) (pGPIOx->IDR);
}

void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint32_t PinNo, uint32_t value){
    if(value==SET){
        pGPIOx->ODR |= (1 << PinNo);
    }else{
        pGPIOx->ODR &= ~(1 << PinNo);
    }
}

void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint32_t value){
    pGPIOx->ODR=value;
}

void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint32_t PinNo){
    pGPIOx->ODR ^= (1 << PinNo);
}

void GPIO_IRQITConfig(uint8_t IRQNumber,uint8_t ENorDI){
	if(ENorDI==ENABLE){
		if(IRQNumber <= 31){
			*NVIC_ISER0 |= (1 << IRQNumber);
		}else if(IRQNumber > 31 && IRQNumber < 64){
			*NVIC_ISER1 |= (1 << (IRQNumber % 32));
		}else if(IRQNumber >= 64 && IRQNumber < 96){
			*NVIC_ISER2 |= (1 << (IRQNumber % 32));
		}
	}else{
		if(IRQNumber <= 31){
			*NVIC_ICER0 |= (1 << IRQNumber);
		}else if(IRQNumber > 31 && IRQNumber < 64){
			*NVIC_ICER1 |= (1 << (IRQNumber % 32));
		}else if(IRQNumber >= 64 && IRQNumber < 96){
			*NVIC_ICER2 |= (1 << (IRQNumber % 32));
		}
	}
}

void GPIO_IRQPriorityConfig(uint8_t IRQNumber,uint8_t IRQPriority){
	uint8_t iprx = IRQNumber / 4;
	uint8_t iprx_section = IRQNumber % 4;
	uint8_t shift_ammount = (8 * iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED);
	*(NVIC_PR_BASEADDR + iprx) |= (IRQPriority << shift_ammount);
}

void GPIO_IRQHandling (uint8_t PinNumber){
    if(EXTI->PR & (1<<PinNumber)){
		EXTI->PR |= (1<<PinNumber);
	}
}