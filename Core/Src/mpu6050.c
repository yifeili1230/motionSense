/* Imports the declarations provided by "mpu6050.h". */
#include "mpu6050.h"

/* Begins the MPU6050_ReadWhoAmI function, whose parameters and return type are shown in its signature. */
HAL_StatusTypeDef MPU6050_ReadWhoAmI(I2C_HandleTypeDef *hi2c, uint8_t *who)
{
    if ((hi2c == NULL) || (who == NULL))  /* Checks (hi2c == NULL) || (who == NULL) before executing the guarded operation. */
    {
        return HAL_ERROR;  /* Returns HAL_ERROR to the caller. */
    }

    return HAL_I2C_Mem_Read(  /* Returns HAL_I2C_Mem_Read( to the caller. */
        hi2c,  /* Passes hi2c as the corresponding argument to the surrounding function call. */
        MPU6050_ADDR,  /* Passes MPU6050_ADDR as the corresponding argument to the surrounding function call. */
        MPU6050_REG_WHO_AM_I,  /* Passes MPU6050_REG_WHO_AM_I as the corresponding argument to the surrounding function call. */
        I2C_MEMADD_SIZE_8BIT,  /* Passes I2C_MEMADD_SIZE_8BIT as the corresponding argument to the surrounding function call. */
        who,  /* Passes who as the corresponding argument to the surrounding function call. */
        1U,  /* Passes 1U as the corresponding configuration or size argument. */
        HAL_MAX_DELAY  /* Passes HAL_MAX_DELAY as the corresponding argument to the surrounding function call. */
    );  /* Completes the multiline function call and applies its returned result as shown. */
}

/* Begins the MPU6050_Init function, whose parameters and return type are shown in its signature. */
HAL_StatusTypeDef MPU6050_Init(I2C_HandleTypeDef *hi2c)
{
    uint8_t wakeup = 0x00U;  /* Declares wakeup to store data required by the surrounding operation. */
    uint8_t who = 0U;  /* Declares who to store data required by the surrounding operation. */
    HAL_StatusTypeDef status;  /* Declares status to store data required by the surrounding operation. */

    if (hi2c == NULL)  /* Checks hi2c == NULL before executing the guarded operation. */
    {
        return HAL_ERROR;  /* Returns HAL_ERROR to the caller. */
    }

    status = HAL_I2C_Mem_Write(  /* Updates status with HAL_I2C_Mem_Write( so later code observes the new value. */
        hi2c,  /* Passes hi2c as the corresponding argument to the surrounding function call. */
        MPU6050_ADDR,  /* Passes MPU6050_ADDR as the corresponding argument to the surrounding function call. */
        MPU6050_REG_PWR_MGMT_1,  /* Passes MPU6050_REG_PWR_MGMT_1 as the corresponding argument to the surrounding function call. */
        I2C_MEMADD_SIZE_8BIT,  /* Passes I2C_MEMADD_SIZE_8BIT as the corresponding argument to the surrounding function call. */
        &wakeup,  /* Passes &wakeup as the corresponding argument to the surrounding function call. */
        1U,  /* Passes 1U as the corresponding configuration or size argument. */
        HAL_MAX_DELAY  /* Passes HAL_MAX_DELAY as the corresponding argument to the surrounding function call. */
    );  /* Completes the multiline function call and applies its returned result as shown. */

    if (status != HAL_OK)  /* Checks status != HAL_OK before executing the guarded operation. */
    {
        return status;  /* Returns status to the caller. */
    }

    HAL_Delay(100U);  /* Calls HAL_Delay to perform this step of the operation. */

    status = MPU6050_ReadWhoAmI(hi2c, &who);  /* Updates status with MPU6050_ReadWhoAmI(hi2c, &who) so later code observes the new value. */

    if (status != HAL_OK)  /* Checks status != HAL_OK before executing the guarded operation. */
    {
        return status;  /* Returns status to the caller. */
    }

    if (who != MPU6050_WHO_AM_I_VALUE)  /* Checks who != MPU6050_WHO_AM_I_VALUE before executing the guarded operation. */
    {
        return HAL_ERROR;  /* Returns HAL_ERROR to the caller. */
    }

    return HAL_OK;  /* Returns HAL_OK to the caller. */
}

/* Begins the MPU6050_ReadAll function, whose parameters and return type are shown in its signature. */
HAL_StatusTypeDef MPU6050_ReadAll(I2C_HandleTypeDef *hi2c, MPU6050_Data_t *data)
{
    uint8_t raw[14];  /* Declares raw to store data required by the surrounding operation. */

    if ((hi2c == NULL) || (data == NULL))  /* Checks (hi2c == NULL) || (data == NULL) before executing the guarded operation. */
    {
        return HAL_ERROR;  /* Returns HAL_ERROR to the caller. */
    }

    HAL_StatusTypeDef status = HAL_I2C_Mem_Read(  /* Declares status to store data required by the surrounding operation. */
        hi2c,  /* Passes hi2c as the corresponding argument to the surrounding function call. */
        MPU6050_ADDR,  /* Passes MPU6050_ADDR as the corresponding argument to the surrounding function call. */
        MPU6050_REG_ACCEL_XOUT_H,  /* Passes MPU6050_REG_ACCEL_XOUT_H as the corresponding argument to the surrounding function call. */
        I2C_MEMADD_SIZE_8BIT,  /* Passes I2C_MEMADD_SIZE_8BIT as the corresponding argument to the surrounding function call. */
        raw,  /* Passes raw as the corresponding argument to the surrounding function call. */
        (uint16_t)sizeof(raw),  /* Passes the converted value (uint16_t)sizeof(raw) to the surrounding function call. */
        HAL_MAX_DELAY  /* Passes HAL_MAX_DELAY as the corresponding argument to the surrounding function call. */
    );  /* Completes the multiline function call and applies its returned result as shown. */

    if (status != HAL_OK)  /* Checks status != HAL_OK before executing the guarded operation. */
    {
        return status;  /* Returns status to the caller. */
    }

    data->ax_raw = (int16_t)(((uint16_t)raw[0] << 8) | raw[1]);  /* Updates data->ax_raw with (int16_t)(((uint16_t)raw[0] << 8) | raw[1]) so later code observes the new value. */
    data->ay_raw = (int16_t)(((uint16_t)raw[2] << 8) | raw[3]);  /* Updates data->ay_raw with (int16_t)(((uint16_t)raw[2] << 8) | raw[3]) so later code observes the new value. */
    data->az_raw = (int16_t)(((uint16_t)raw[4] << 8) | raw[5]);  /* Updates data->az_raw with (int16_t)(((uint16_t)raw[4] << 8) | raw[5]) so later code observes the new value. */

    data->gx_raw = (int16_t)(((uint16_t)raw[8] << 8) | raw[9]);  /* Updates data->gx_raw with (int16_t)(((uint16_t)raw[8] << 8) | raw[9]) so later code observes the new value. */
    data->gy_raw = (int16_t)(((uint16_t)raw[10] << 8) | raw[11]);  /* Updates data->gy_raw with (int16_t)(((uint16_t)raw[10] << 8) | raw[11]) so later code observes the new value. */
    data->gz_raw = (int16_t)(((uint16_t)raw[12] << 8) | raw[13]);  /* Updates data->gz_raw with (int16_t)(((uint16_t)raw[12] << 8) | raw[13]) so later code observes the new value. */

    data->ax_g = (float)data->ax_raw / 16384.0f;  /* Updates data->ax_g with (float)data->ax_raw / 16384.0f so later code observes the new value. */
    data->ay_g = (float)data->ay_raw / 16384.0f;  /* Updates data->ay_g with (float)data->ay_raw / 16384.0f so later code observes the new value. */
    data->az_g = (float)data->az_raw / 16384.0f;  /* Updates data->az_g with (float)data->az_raw / 16384.0f so later code observes the new value. */

    data->gx_dps = (float)data->gx_raw / 131.0f;  /* Updates data->gx_dps with (float)data->gx_raw / 131.0f so later code observes the new value. */
    data->gy_dps = (float)data->gy_raw / 131.0f;  /* Updates data->gy_dps with (float)data->gy_raw / 131.0f so later code observes the new value. */
    data->gz_dps = (float)data->gz_raw / 131.0f;  /* Updates data->gz_dps with (float)data->gz_raw / 131.0f so later code observes the new value. */

    return HAL_OK;  /* Returns HAL_OK to the caller. */
}
