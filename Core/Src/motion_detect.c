/* Imports the declarations provided by "motion_detect.h". */
#include "motion_detect.h"
/* Imports the declarations provided by <math.h>. */
#include <math.h>

/* Defines FILTER_ALPHA as the new-sample weight used by the first-order acceleration low-pass filter. */
#define FILTER_ALPHA       0.10f
/* Defines IDLE_ENTER_HIGH_G as the lower acceleration threshold for returning from moving to idle. */
#define IDLE_ENTER_HIGH_G  1.10f
/* Defines IDLE_EXIT_HIGH_G as the upper acceleration threshold for leaving idle. */
#define IDLE_EXIT_HIGH_G   1.25f
/* Defines HIGH_ENTER_G as the acceleration threshold for entering high-activity state. */
#define HIGH_ENTER_G       2.00f
/* Defines HIGH_EXIT_G as the lower acceleration threshold for leaving high-activity state. */
#define HIGH_EXIT_G        1.70f
/* Defines IMPACT_G_THRESHOLD as the unfiltered acceleration threshold used to detect an impact. */
#define IMPACT_G_THRESHOLD 2.80f
/* Defines GYRO_MOVING_DPS as the angular-speed threshold used to distinguish rotation from idle. */
#define GYRO_MOVING_DPS    80.0f

/* Declares current_state to store the persistent state of the motion-detection state machine. */
static MotionState_t current_state = MOTION_IDLE;
/* Declares filtered_accel_mag to store the previous low-pass-filter output used by the next sample. */
static float filtered_accel_mag = 1.0f;

/* Begins the MotionDetect_Init function, whose parameters and return type are shown in its signature. */
void MotionDetect_Init(void)
{
    current_state = MOTION_IDLE;  /* Updates current_state with MOTION_IDLE so later code observes the new value. */
    filtered_accel_mag = 1.0f;  /* Updates filtered_accel_mag with 1.0f so later code observes the new value. */
}

/* Begins the MotionDetect_Update function, whose parameters and return type are shown in its signature. */
MotionResult_t MotionDetect_Update(const MPU6050_Data_t *imu)
{
    MotionResult_t result = {0};  /* Declares result to store the motion analysis result produced for the current sample. */

    if (imu == NULL)  /* Checks imu == NULL before executing the guarded operation. */
    {
        result.state = current_state;  /* Updates result.state with current_state so later code observes the new value. */
        result.filtered_accel_mag_g = filtered_accel_mag;  /* Updates result.filtered_accel_mag_g with filtered_accel_mag so later code observes the new value. */
        return result;  /* Returns result to the caller. */
    }

    float ax = imu->ax_g;  /* Declares ax to store data required by the surrounding operation. */
    float ay = imu->ay_g;  /* Declares ay to store data required by the surrounding operation. */
    float az = imu->az_g;  /* Declares az to store data required by the surrounding operation. */
    float gx = imu->gx_dps;  /* Declares gx to store data required by the surrounding operation. */
    float gy = imu->gy_dps;  /* Declares gy to store data required by the surrounding operation. */
    float gz = imu->gz_dps;  /* Declares gz to store data required by the surrounding operation. */

    float accel_mag = sqrtf((ax * ax) + (ay * ay) + (az * az));  /* Declares accel_mag to store data required by the surrounding operation. */
    float gyro_mag = sqrtf((gx * gx) + (gy * gy) + (gz * gz));  /* Declares gyro_mag to store data required by the surrounding operation. */

    filtered_accel_mag = (FILTER_ALPHA * accel_mag) +
                         ((1.0f - FILTER_ALPHA) * filtered_accel_mag);  /* Passes the converted value ((1.0f - FILTER_ALPHA) * filtered_accel_mag); to the surrounding function call. */

    bool impact = (accel_mag >= IMPACT_G_THRESHOLD);  /* Declares impact to store data required by the surrounding operation. */

    switch (current_state)  /* Selects behavior according to current_state. */
    {
        case MOTION_IDLE:  /* Handles the MOTION_IDLE state or value. */
            if (impact)  /* Checks impact before executing the guarded operation. */
            {
                current_state = MOTION_IMPACT;  /* Updates current_state with MOTION_IMPACT so later code observes the new value. */
            }
            else if (filtered_accel_mag > HIGH_ENTER_G)  /* Checks the next condition, filtered_accel_mag > HIGH_ENTER_G, when earlier branches did not match. */
            {
                current_state = MOTION_HIGH_ACTIVITY;  /* Updates current_state with MOTION_HIGH_ACTIVITY so later code observes the new value. */
            }
            else if ((filtered_accel_mag > IDLE_EXIT_HIGH_G) ||
                     (gyro_mag > GYRO_MOVING_DPS))  /* Passes the converted value (gyro_mag > GYRO_MOVING_DPS)) to the surrounding function call. */
            {
                current_state = MOTION_MOVING;  /* Updates current_state with MOTION_MOVING so later code observes the new value. */
            }
            break;  /* Stops processing the current switch branch. */

        case MOTION_MOVING:  /* Handles the MOTION_MOVING state or value. */
            if (impact)  /* Checks impact before executing the guarded operation. */
            {
                current_state = MOTION_IMPACT;  /* Updates current_state with MOTION_IMPACT so later code observes the new value. */
            }
            else if (filtered_accel_mag > HIGH_ENTER_G)  /* Checks the next condition, filtered_accel_mag > HIGH_ENTER_G, when earlier branches did not match. */
            {
                current_state = MOTION_HIGH_ACTIVITY;  /* Updates current_state with MOTION_HIGH_ACTIVITY so later code observes the new value. */
            }
            else if ((filtered_accel_mag < IDLE_ENTER_HIGH_G) &&
                     (gyro_mag < GYRO_MOVING_DPS))  /* Passes the converted value (gyro_mag < GYRO_MOVING_DPS)) to the surrounding function call. */
            {
                current_state = MOTION_IDLE;  /* Updates current_state with MOTION_IDLE so later code observes the new value. */
            }
            break;  /* Stops processing the current switch branch. */

        case MOTION_HIGH_ACTIVITY:  /* Handles the MOTION_HIGH_ACTIVITY state or value. */
            if (impact)  /* Checks impact before executing the guarded operation. */
            {
                current_state = MOTION_IMPACT;  /* Updates current_state with MOTION_IMPACT so later code observes the new value. */
            }
            else if (filtered_accel_mag < HIGH_EXIT_G)  /* Checks the next condition, filtered_accel_mag < HIGH_EXIT_G, when earlier branches did not match. */
            {
                current_state = MOTION_MOVING;  /* Updates current_state with MOTION_MOVING so later code observes the new value. */
            }
            break;  /* Stops processing the current switch branch. */

        case MOTION_IMPACT:  /* Handles the MOTION_IMPACT state or value. */
            if ((filtered_accel_mag < IDLE_EXIT_HIGH_G) &&
                (gyro_mag < GYRO_MOVING_DPS))  /* Passes the converted value (gyro_mag < GYRO_MOVING_DPS)) to the surrounding function call. */
            {
                current_state = MOTION_IDLE;  /* Updates current_state with MOTION_IDLE so later code observes the new value. */
            }
            else
            {
                current_state = MOTION_MOVING;  /* Updates current_state with MOTION_MOVING so later code observes the new value. */
            }
            break;  /* Stops processing the current switch branch. */

        default:  /* Handles any value that does not match an explicitly supported case. */
            current_state = MOTION_IDLE;  /* Updates current_state with MOTION_IDLE so later code observes the new value. */
            break;  /* Stops processing the current switch branch. */
    }

    result.state = current_state;  /* Updates result.state with current_state so later code observes the new value. */
    result.accel_mag_g = accel_mag;  /* Updates result.accel_mag_g with accel_mag so later code observes the new value. */
    result.filtered_accel_mag_g = filtered_accel_mag;  /* Updates result.filtered_accel_mag_g with filtered_accel_mag so later code observes the new value. */
    result.gyro_mag_dps = gyro_mag;  /* Updates result.gyro_mag_dps with gyro_mag so later code observes the new value. */
    result.impact_detected = impact;  /* Updates result.impact_detected with impact so later code observes the new value. */

    return result;  /* Returns result to the caller. */
}

/* Converts a motion-state value into a static string suitable for console logs. */
const char *MotionDetect_StateToString(MotionState_t state)
{
    switch (state)  /* Selects behavior according to state. */
    {
        case MOTION_IDLE:  /* Handles the MOTION_IDLE state or value. */
            return "IDLE";  /* Returns "IDLE" to the caller. */
        case MOTION_MOVING:  /* Handles the MOTION_MOVING state or value. */
            return "MOVING";  /* Returns "MOVING" to the caller. */
        case MOTION_HIGH_ACTIVITY:  /* Handles the MOTION_HIGH_ACTIVITY state or value. */
            return "HIGH_ACTIVITY";  /* Returns "HIGH_ACTIVITY" to the caller. */
        case MOTION_IMPACT:  /* Handles the MOTION_IMPACT state or value. */
            return "IMPACT";  /* Returns "IMPACT" to the caller. */
        default:  /* Handles any value that does not match an explicitly supported case. */
            return "UNKNOWN";  /* Returns "UNKNOWN" to the caller. */
    }
}
