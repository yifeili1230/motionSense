/* Starts the include guard for MOTION_DETECT_H. */
#ifndef MOTION_DETECT_H
/* Defines the MOTION_DETECT_H include-guard symbol. */
#define MOTION_DETECT_H

/* Imports the declarations provided by "mpu6050.h". */
#include "mpu6050.h"
/* Imports the declarations provided by <stdint.h>. */
#include <stdint.h>
/* Imports the declarations provided by <stdbool.h>. */
#include <stdbool.h>

/* Begins an enumeration that gives readable names to the supported states. */
typedef enum
{
    MOTION_IDLE = 0,  /* Updates MOTION_IDLE with 0, so later code observes the new value. */
    MOTION_MOVING,  /* Passes MOTION_MOVING as the corresponding argument to the surrounding function call. */
    MOTION_HIGH_ACTIVITY,  /* Passes MOTION_HIGH_ACTIVITY as the corresponding argument to the surrounding function call. */
    MOTION_IMPACT  /* Passes MOTION_IMPACT as the corresponding argument to the surrounding function call. */
} MotionState_t;  /* Closes the declaration and exposes it through the MotionState_t type name. */

/* Begins a structure that groups related data into one strongly typed object. */
typedef struct
{
    MotionState_t state;  /* Declares state to store data required by the surrounding operation. */
    float accel_mag_g;  /* Declares accel_mag_g to store data required by the surrounding operation. */
    float gyro_mag_dps;  /* Declares gyro_mag_dps to store data required by the surrounding operation. */
    float filtered_accel_mag_g;  /* Declares filtered_accel_mag_g to store data required by the surrounding operation. */
    bool impact_detected;  /* Declares impact_detected to store data required by the surrounding operation. */
} MotionResult_t;  /* Closes the declaration and exposes it through the MotionResult_t type name. */

/* Declares the MotionDetect_Init interface for callers of this module. */
void MotionDetect_Init(void);
/* Declares the MotionDetect_Update interface for callers of this module. */
MotionResult_t MotionDetect_Update(const MPU6050_Data_t *imu);
/* Converts a motion-state value into a stable, human-readable logging string. */
const char *MotionDetect_StateToString(MotionState_t state);

/* Ends the current conditional-compilation or include-guard section. */
#endif
