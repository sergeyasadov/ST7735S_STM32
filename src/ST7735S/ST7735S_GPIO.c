#include <ST7735S/ST7735S_Config.h>
#include <ST7735S/ST7735S_GPIO.h>

#include <SPI1.h>

#include <stm32f0xx.h>


#define CONTROL_PINS ((1UL << ST7735S_CS_PIN) | (1UL << ST7735S_DC_PIN) \
                    | (1UL << ST7735S_RESET_PIN))
#define CONTROL_MODES ((1UL << (2U * ST7735S_CS_PIN)) \
                     | (1UL << (2U * ST7735S_DC_PIN)) \
                     | (1UL << (2U * ST7735S_RESET_PIN)))

void ST7735S_GPIO_Init(void)
{
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    (void)RCC->AHBENR;

    GPIOA->BSRR = CONTROL_PINS;
    GPIOA->OTYPER &= ~CONTROL_PINS;
    GPIOA->OSPEEDR &= ~(CONTROL_MODES * 3U);
    GPIOA->PUPDR &= ~(CONTROL_MODES * 3U);
    GPIOA->MODER = (GPIOA->MODER & ~(CONTROL_MODES * 3U)) | CONTROL_MODES;

    SystemCoreClockUpdate();
    SPI1_Init(ST7735S_SPI_DIVIDER);
}

void ST7735S_GPIO_Select(bool selected)
{
    GPIOA->BSRR = 1UL << (ST7735S_CS_PIN + (selected ? 16U : 0U));
}

void ST7735S_GPIO_DataMode(bool data)
{
    GPIOA->BSRR = 1UL << (ST7735S_DC_PIN + (data ? 0U : 16U));
}

void ST7735S_GPIO_Reset(bool asserted)
{
    GPIOA->BSRR = 1UL << (ST7735S_RESET_PIN + (asserted ? 16U : 0U));
}

void ST7735S_GPIO_Write(const uint8_t *data, size_t size)
{
    SPI1_Write(data, size);
}

void ST7735S_GPIO_DelayMs(uint32_t milliseconds)
{
    if (milliseconds == 0U) {
        return;
    }

    SysTick->CTRL = 0U;
    SysTick->LOAD = (SystemCoreClock / 1000U) - 1U;
    SysTick->VAL = 0U;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;

    do {
        while ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) == 0U) {
        }
    } while (--milliseconds != 0U);

    SysTick->CTRL = 0U;
    SysTick->VAL = 0U;
}
