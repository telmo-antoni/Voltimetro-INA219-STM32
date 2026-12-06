#include "main.h"
#include "adc.h"
#include "dma.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include <stdio.h>


typedef struct
{
    GPIO_PinState estado_led;

} Contexto;


typedef enum
{
    ESTADO_SETUP,
    ESTADO_APAGADO,
    ESTADO_ACESO

} EstadoID;


typedef EstadoID EstadoFunc(Contexto *ctx);


volatile uint8_t tempo_atingido = 0;

uint16_t analogico[16];

uint16_t media;


void SystemClock_Config(void);


/* printf pela USART2 */
int _write(int file, char *ptr, int len)
{
    (void)file;

    if (HAL_UART_Transmit(&huart2,
                          (uint8_t *)ptr,
                          len,
                          HAL_MAX_DELAY) == HAL_OK)
    {
        return len;
    }

    return -1;
}


/* scanf pela USART2 */
int _read(int file, char *ptr, int len)
{
    (void)file;

    int bytes_read = 0;

    uint8_t ch;


    while (bytes_read < len)
    {
        if (HAL_UART_Receive(&huart2,
                             &ch,
                             1,
                             HAL_MAX_DELAY) == HAL_OK)
        {
            ptr[bytes_read] = ch;

            bytes_read++;


            if (ch == '\n' || ch == '\r')
            {
                break;
            }
        }
        else
        {
            break;
        }
    }


    return bytes_read;
}


/* Interrupção do TIM1 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM1)
    {
        tempo_atingido = 1;
    }
}


/* Média das 16 amostras do ADC */
uint16_t obtem_media(uint16_t *vetor)
{
    uint16_t soma = 0;


    for (uint16_t i = 0; i < 16; i++)
    {
        soma += vetor[i] >> 4;
    }


    return soma;
}


/* Mostra o valor lido pelo ADC */
void mostrar_tensao_adc(void)
{
    media = obtem_media(analogico);


    printf("Sinal recebido - ADC: %u\r\n", media);
}


/* Verifica se A foi recebido pela USART */
void verificar_comando_uart(void)
{
    uint8_t caractere;


    if (HAL_UART_Receive(&huart2,
                         &caractere,
                         1,
                         0) == HAL_OK)
    {
        if (caractere == 'a' || caractere == 'A')
        {
            printf("\r\nSinal transmitido\r\n\r\n");
        }
    }
}


/* Estado inicial */
EstadoID estado_setup(Contexto *ctx)
{
    ctx->estado_led = GPIO_PIN_RESET;


    HAL_GPIO_WritePin(LED_EXTERNO_GPIO_Port,
                      LED_EXTERNO_Pin,
                      ctx->estado_led);


    tempo_atingido = 0;


    __HAL_TIM_CLEAR_FLAG(&htim1,
                         TIM_FLAG_UPDATE);


    if (HAL_TIM_Base_Start_IT(&htim1) != HAL_OK)
    {
        Error_Handler();
    }


    printf("Sinal recebido - Estado: APAGADO\r\n\r\n");


    return ESTADO_APAGADO;
}


/* Estado APAGADO */
EstadoID estado_apagado(Contexto *ctx)
{
    verificar_comando_uart();


    if (tempo_atingido == 1)
    {
        tempo_atingido = 0;


        mostrar_tensao_adc();


        if (media < 2048)
        {
            ctx->estado_led = GPIO_PIN_RESET;


            HAL_GPIO_WritePin(LED_EXTERNO_GPIO_Port,
                              LED_EXTERNO_Pin,
                              ctx->estado_led);


            printf("Sinal recebido - Estado: APAGADO\r\n\r\n");


            return ESTADO_APAGADO;
        }


        else
        {
            ctx->estado_led = GPIO_PIN_SET;


            HAL_GPIO_WritePin(LED_EXTERNO_GPIO_Port,
                              LED_EXTERNO_Pin,
                              ctx->estado_led);


            printf("Sinal recebido - Estado: ACESO\r\n\r\n");


            return ESTADO_ACESO;
        }
    }


    return ESTADO_APAGADO;
}


/* Estado ACESO */
EstadoID estado_aceso(Contexto *ctx)
{
    verificar_comando_uart();


    if (tempo_atingido == 1)
    {
        tempo_atingido = 0;


        mostrar_tensao_adc();


        if (media < 2048)
        {
            ctx->estado_led = GPIO_PIN_RESET;


            HAL_GPIO_WritePin(LED_EXTERNO_GPIO_Port,
                              LED_EXTERNO_Pin,
                              ctx->estado_led);


            printf("Sinal recebido - Estado: APAGADO\r\n\r\n");


            return ESTADO_APAGADO;
        }


        else
        {
            ctx->estado_led = GPIO_PIN_SET;


            HAL_GPIO_WritePin(LED_EXTERNO_GPIO_Port,
                              LED_EXTERNO_Pin,
                              ctx->estado_led);


            printf("Sinal recebido - Estado: ACESO\r\n\r\n");


            return ESTADO_ACESO;
        }
    }


    return ESTADO_ACESO;
}


int main(void)
{
    HAL_Init();


    SystemClock_Config();


    MX_GPIO_Init();

    MX_DMA_Init();

    MX_USART2_UART_Init();

    MX_TIM1_Init();

    MX_ADC1_Init();


    HAL_ADCEx_Calibration_Start(&hadc1,
                                ADC_SINGLE_ENDED);


    HAL_ADC_Start_DMA(&hadc1,
                      (uint32_t *)analogico,
                      16);


    Contexto meuContexto;


    EstadoID estadoAtual = ESTADO_SETUP;


    EstadoFunc *tabela_estados[] =
    {
        [ESTADO_SETUP] = estado_setup,

        [ESTADO_APAGADO] = estado_apagado,

        [ESTADO_ACESO] = estado_aceso
    };


    while (1)
    {
        estadoAtual =
            tabela_estados[estadoAtual](&meuContexto);
    }
}


void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};

    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};


    RCC_OscInitStruct.OscillatorType =
        RCC_OSCILLATORTYPE_HSI;

    RCC_OscInitStruct.HSIState =
        RCC_HSI_ON;

    RCC_OscInitStruct.HSICalibrationValue =
        RCC_HSICALIBRATION_DEFAULT;

    RCC_OscInitStruct.PLL.PLLState =
        RCC_PLL_ON;

    RCC_OscInitStruct.PLL.PLLSource =
        RCC_PLLSOURCE_HSI;

    RCC_OscInitStruct.PLL.PLLMUL =
        RCC_PLL_MUL16;


    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }


    RCC_ClkInitStruct.ClockType =
        RCC_CLOCKTYPE_HCLK |
        RCC_CLOCKTYPE_SYSCLK |
        RCC_CLOCKTYPE_PCLK1 |
        RCC_CLOCKTYPE_PCLK2;


    RCC_ClkInitStruct.SYSCLKSource =
        RCC_SYSCLKSOURCE_PLLCLK;

    RCC_ClkInitStruct.AHBCLKDivider =
        RCC_SYSCLK_DIV1;

    RCC_ClkInitStruct.APB1CLKDivider =
        RCC_HCLK_DIV2;

    RCC_ClkInitStruct.APB2CLKDivider =
        RCC_HCLK_DIV1;


    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct,
                            FLASH_LATENCY_2) != HAL_OK)
    {
        Error_Handler();
    }


    PeriphClkInit.PeriphClockSelection =
        RCC_PERIPHCLK_TIM1 |
        RCC_PERIPHCLK_ADC12;


    PeriphClkInit.Adc12ClockSelection =
        RCC_ADC12PLLCLK_DIV256;

    PeriphClkInit.Tim1ClockSelection =
        RCC_TIM1CLK_HCLK;


    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
    {
        Error_Handler();
    }
}


void Error_Handler(void)
{
    __disable_irq();


    while (1)
    {
    }
}


#ifdef USE_FULL_ASSERT

void assert_failed(uint8_t *file,
                   uint32_t line)
{
    (void)file;

    (void)line;
}

#endif
