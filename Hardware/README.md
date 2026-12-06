# Hardware — esquemático original

![Figura 1 — Diagrama esquemático do sistema](Esquematico_Original.png)

**Origem:** imagem original extraída da Figura 1, página 4 do relatório acadêmico *Medição de tensão, corrente e potência via INA219*, Lucas de O. Fagundes, Telmo Antoni e Vitor Lucca (Unisinos, Sistemas Embarcados, 2026/02). A imagem foi preservada sem redesenho.

## Pinagem identificada no arquivo GPIO_FSM.ioc e na figura

| Função | STM32F334R8 |
|---|---|
| I²C1 SCL | PB8 (D15) |
| I²C1 SDA | PB9 (D14) |
| ADC1_IN1 | PA0 (A0) |
| LED externo, resistor 330 Ω | PA8 (D7) |
| USART2 TX | PA2 |
| USART2 RX | PA3 |
| Alimentação lógica da figura | 3,3 V / GND comum |

A figura mostra ainda uma carga de 1 kΩ e um potenciômetro de 1 kΩ. O relatório descreve um shunt de 0,1 Ω e endereço I²C 0x40. Os nomes de terminais e as ligações da carga na figura devem ser conferidos com o módulo INA219 físico e o circuito original antes de energizar. Confira os pull-ups I²C para 3,3 V e não ultrapasse os limites do sensor, shunt ou ADC. A imagem é documentação histórica, não uma liberação de fabricação.
