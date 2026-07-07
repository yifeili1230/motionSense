/* Starts the include guard for MPU6050_H. */
#ifndef MPU6050_H
/* Defines the MPU6050_H include-guard symbol. */
#define MPU6050_H

/* Imports the declarations provided by "stm32f4xx_hal.h". */
#include "stm32f4xx_hal.h"
/* Imports the declarations provided by <stdint.h>. */
#include <stdint.h>

/* Defines MPU6050_ADDR as (0x68U << 1) for consistent use throughout the module. */
#define MPU6050_ADDR             (0x68U << 1)

/* Defines MPU6050_REG_PWR_MGMT_1 as 0x6BU for consistent use throughout the module. */
#define MPU6050_REG_PWR_MGMT_1   0x6BU
/* Defines MPU6050_REG_WHO_AM_I as 0x75U for consistent use throughout the module. */
#define MPU6050_REG_WHO_AM_I     0x75U
/* Defines MPU6050_REG_ACCEL_XOUT_H as 0x3BU for consistent use throughout the module. */
#define MPU6050_REG_ACCEL_XOUT_H 0x3BU

/* Defines MPU6050_WHO_AM_I_VALUE as 0x68U for consistent use throughout the module. */
#define MPU6050_WHO_AM_I_VALUE   0x68U

/* Begins a structure that groups related data into one strongly typed object. */
typedef struct
{
    int16_t ax_raw;  /* Declares ax_raw to store data required by the surrounding operation. */
    int16_t ay_raw;  /* Declares ay_raw to store data required by the surrounding operation. */
    int16_t az_raw;  /* Declares az_raw to store data required by the surrounding operation. */

    int16_t gx_raw;  /* Declares gx_raw to store data required by the surrounding operation. */
    int16_t gy_raw;  /* Declares gy_raw to store data required by the surrounding operation. */
    int16_t gz_raw;  /* Declares gz_raw to store data required by the surrounding operation. */

    float ax_g;  /* Declares ax_g to store data required by the surrounding operation. */
    float ay_g;  /* Declares ay_g to store data required by the surrounding operation. */
    float az_g;  /* Declares az_g to store data required by the surrounding operation. */

    float gx_dps;  /* Declares gx_dps to store data required by the surrounding operation. */
    float gy_dps;  /* Declares gy_dps to store data required by the surrounding operation. */
    float gz_dps;  /* Declares gz_dps to store data required by the surrounding operation. */
} MPU6050_Data_t;  /* Closes the declaration and exposes it through the MPU6050_Data_t type name. */

/* Declares the MPU6050_Init interface for callers of this module. */
HAL_StatusTypeDef MPU6050_Init(I2C_HandleTypeDef *hi2c);
/* Declares the MPU6050_ReadAll interface for callers of this module. */
HAL_StatusTypeDef MPU6050_ReadAll(I2C_HandleTypeDef *hi2c, MPU6050_Data_t *data);
/* Declares the MPU6050_ReadWhoAmI interface for callers of this module. */
HAL_StatusTypeDef MPU6050_ReadWhoAmI(I2C_HandleTypeDef *hi2c, uint8_t *who);

/* Ends the current conditional-compilation or include-guard section. */
#endif
