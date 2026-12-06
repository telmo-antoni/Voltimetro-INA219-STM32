#ifndef INC_INA219_H_
#define INC_INA219_H_

#include "main.h"

#define INA219_ENDERECO (0x40 << 1)

HAL_StatusTypeDef INA219_Init(I2C_HandleTypeDef *hi2c);

HAL_StatusTypeDef INA219_LerTensaoBus(I2C_HandleTypeDef *hi2c,
                                      uint32_t *tensao_mV);

HAL_StatusTypeDef INA219_LerCorrente(I2C_HandleTypeDef *hi2c,
                                     int32_t *corrente_mA);

HAL_StatusTypeDef INA219_LerPotencia(I2C_HandleTypeDef *hi2c,
                                     uint32_t *potencia_mW);

#endif
