#include <zephyr.h>
#include <stdint.h>

/*==========================
  Registradores do SIM
===========================*/
#define SIM_SCGC5   (*((volatile uint32_t *)0x40048038))
#define SIM_SCGC6   (*((volatile uint32_t *)0x4004803C))

/*==========================
  Registradores das PORTAS
===========================*/
#define PORTB_PCR19 (*((volatile uint32_t *)0x4004A04C)) // LED Verde
#define PORTD_PCR1  (*((volatile uint32_t *)0x4004C004)) // LED Azul
#define PORTE_PCR20 (*((volatile uint32_t *)0x4004D050)) // Entrada Analógica

/*==========================
  GPIOB (LED Verde)
===========================*/
#define GPIOB_PDDR  (*((volatile uint32_t *)0x400FF054))
#define GPIOB_PSOR  (*((volatile uint32_t *)0x400FF044))
#define GPIOB_PCOR  (*((volatile uint32_t *)0x400FF048))

/*==========================
  GPIOD (LED Azul)
===========================*/
#define GPIOD_PDDR  (*((volatile uint32_t *)0x400FF0D4))
#define GPIOD_PSOR  (*((volatile uint32_t *)0x400FF0C4))
#define GPIOD_PCOR  (*((volatile uint32_t *)0x400FF0C8))

/*==========================
  ADC0
===========================*/
#define ADC0_SC1A   (*((volatile uint32_t *)0x4003B000))
#define ADC0_CFG1   (*((volatile uint32_t *)0x4003B008))
#define ADC0_SC2    (*((volatile uint32_t *)0x4003B020))
#define ADC0_RA     (*((volatile uint32_t *)0x4003B010))

#define LED_GREEN 19
#define LED_BLUE   1

#define ADC_MAX 4095

void main(void)
{
    uint32_t adc_value;

    /* Habilita clock das portas B, D e E */
    SIM_SCGC5 |= (1 << 10);   // PORTB
    SIM_SCGC5 |= (1 << 12);   // PORTD
    SIM_SCGC5 |= (1 << 13);   // PORTE

    /* Habilita clock do ADC0 */
    SIM_SCGC6 |= (1 << 27);

    /* Configura PTB19 como GPIO */
    PORTB_PCR19 &= ~(0x7 << 8);
    PORTB_PCR19 |=  (0x1 << 8);

    /* Configura PTD1 como GPIO */
    PORTD_PCR1 &= ~(0x7 << 8);
    PORTD_PCR1 |=  (0x1 << 8);

    /* Configura PTE20 como entrada analógica */
    PORTE_PCR20 &= ~(0x7 << 8);

    /* Configura LEDs como saída */
    GPIOB_PDDR |= (1 << LED_GREEN);
    GPIOD_PDDR |= (1 << LED_BLUE);

    /* Apaga os LEDs inicialmente (active low) */
    GPIOB_PSOR = (1 << LED_GREEN);
    GPIOD_PSOR = (1 << LED_BLUE);

    /* Configuração do ADC
       MODE = 10 -> 12 bits
       ADICLK = 00 -> Bus Clock
       ADIV = 00 -> Divide por 1
    */
    ADC0_CFG1 = 0x0C;

    /* Software Trigger */
    ADC0_SC2 = 0x00;

    while (1)
    {
        /* Inicia conversão no canal ADC0_SE0 */
        ADC0_SC1A = 0;

        /* Espera a conversão terminar (COCO = bit 7) */
        while ((ADC0_SC1A & (1 << 7)) == 0);

        /* Lê o resultado */
        adc_value = ADC0_RA;

        if (adc_value > 3700)
        {
            /* Próximo de 3,3 V */
            GPIOD_PCOR = (1 << LED_BLUE);   // Acende azul
            GPIOB_PSOR = (1 << LED_GREEN);  // Apaga verde
        }
        else if (adc_value < 400)
        {
            /* Próximo de 0 V */
            GPIOB_PCOR = (1 << LED_GREEN);  // Acende verde
            GPIOD_PSOR = (1 << LED_BLUE);   // Apaga azul
        }
        else
        {
            /* Faixa intermediária */
            GPIOB_PSOR = (1 << LED_GREEN);
            GPIOD_PSOR = (1 << LED_BLUE);
        }
    }
}