# Voltímetro com INA219 e STM32

Projeto acadêmico da disciplina de Sistemas Embarcados — Unisinos. Autores conforme relatório original: Lucas de O. Fagundes, Telmo Antoni e Vitor Lucca.

**[Baixar o projeto completo para STM32CubeIDE (ZIP)](https://github.com/telmo-antoni/Voltimetro-INA219-STM32/raw/main/Downloads/Voltimetro-INA219-STM32.zip)**

## Objetivo

Projeto de instrumentação para medição de tensão, corrente e potência em uma carga utilizando o sensor INA219 e o microcontrolador STM32F334R8Tx. Integra comunicação I²C, ADC com DMA, USART2, TIM1, GPIO e máquina de estados.

## Esquemático elétrico original

![Esquemático original — Figura 1 do relatório acadêmico](Hardware/Esquematico_Original.png)

[Ver notas de hardware e pinagem](Hardware/README.md).

## Firmware e reprodução

- `Core/`: arquivos de código-fonte e cabeçalhos do projeto.
- `GPIO_FSM.ioc`: configuração STM32CubeMX.
- `Downloads/Voltimetro-INA219-STM32.zip`: projeto completo com bibliotecas HAL/CMSIS originais, arquivos da IDE, código e esquemático.

Baixe o ZIP, extraia todo o conteúdo e importe o projeto existente no STM32CubeIDE. Compile novamente na IDE; resultados de compilação não estão incluídos.

## Estado da versão arquivada

O relatório acadêmico descreve a integração do INA219 e a comunicação serial. O código-fonte disponibilizado é a versão recebida: o driver `Core/Src/ina219.c` implementa inicialização e leitura de tensão de barramento, corrente e potência; `main.c` utiliza ADC com DMA, TIM1, USART2 e máquina de estados para LED, mas não inicializa nem chama o driver INA219. Esta divergência entre relatório e arquivos foi mantida explícita. A versão publicada não foi compilada ou validada nesta revisão. Não foram alterados os algoritmos originais.

As bibliotecas de terceiros preservam os respectivos avisos e licenças no ZIP.
