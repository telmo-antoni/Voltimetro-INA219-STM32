#include "ina219.h"

#define INA219_REG_CONFIG        0x00
#define INA219_REG_BUS_VOLTAGE   0x02
#define INA219_REG_POWER         0x03
#define INA219_REG_CURRENT       0x04
#define INA219_REG_CALIBRATION   0x05

static HAL_StatusTypeDef INA219_EscreverRegistro(I2C_HandleTypeDef *hi2c,
                                                  uint8_t registro,
                                                  uint16_t valor)
{
    uint8_t dados[2];

    dados[0] = valor >> 8;
    dados[1] = valor & 0xFF;

    return HAL_I2C_Mem_Write(hi2c,
                             INA219_ENDERECO,
                             registro,
                             I2C_MEMADD_SIZE_8BIT,
                             dados,
                             2,
                             100);
}

static HAL_StatusTypeDef INA219_LerRegistro(I2C_HandleTypeDef *hi2c,
                                             uint8_t registro,
                                             uint16_t *valor)
{
    uint8_t dados[2];
    HAL_StatusTypeDef status;

    status = HAL_I2C_Mem_Read(hi2c,
                              INA219_ENDERECO,
                              registro,
                              I2C_MEMADD_SIZE_8BIT,
                              dados,
                              2,
                              100);

    if (status == HAL_OK)
    {
        *valor = ((uint16_t)dados[0] << 8) | dados[1];
    }

    return status;
}

HAL_StatusTypeDef INA219_Init(I2C_HandleTypeDef *hi2c)
{
    HAL_StatusTypeDef status;

    status = HAL_I2C_IsDeviceReady(hi2c,
                                   INA219_ENDERECO,
                                   3,
                                   100);

    if (status != HAL_OK)
    {
        return status;
    }

    status = INA219_EscreverRegistro(hi2c,
                                     INA219_REG_CALIBRATION,
                                     4096);

    if (status != HAL_OK)
    {
        return status;
    }

    return INA219_EscreverRegistro(hi2c,
                                   INA219_REG_CONFIG,
                                   0x399F);
}

HAL_StatusTypeDef INA219_LerTensaoBus(I2C_HandleTypeDef *hi2c,
                                      uint32_t *tensao_mV)
{
    uint16_t valor;
    HAL_StatusTypeDef status;

    status = INA219_LerRegistro(hi2c,
                                INA219_REG_BUS_VOLTAGE,
                                &valor);

    if (status == HAL_OK)
    {
        *tensao_mV = (valor >> 3) * 4;
    }

    return status;
}

HAL_StatusTypeDef INA219_LerCorrente(I2C_HandleTypeDef *hi2c,
                                     int32_t *corrente_mA)
{
    uint16_t valor;
    int16_t corrente_bruta;
    HAL_StatusTypeDef status;

    status = INA219_LerRegistro(hi2c,
                                INA219_REG_CURRENT,
                                &valor);

    if (status == HAL_OK)
    {
        corrente_bruta = (int16_t)valor;

        *corrente_mA = corrente_bruta / 10;
    }

    return status;
}

HAL_StatusTypeDef INA219_LerPotencia(I2C_HandleTypeDef *hi2c,
                                     uint32_t *potencia_mW)
{
    uint16_t valor;
    HAL_StatusTypeDef status;

    status = INA219_LerRegistro(hi2c,
                                INA219_REG_POWER,
                                &valor);

    if (status == HAL_OK)
    {
        *potencia_mW = valor * 2;
    }

    return status;
}
