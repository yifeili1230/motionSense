# Motion Activity Monitor

STM32-based motion activity monitor for an MPU6050 IMU. The firmware reads acceleration and gyroscope data over I2C, classifies the current motion state, reports events over UART, and accepts simple UART console commands for runtime configuration.

## Target

- MCU: STM32F446RE
- Sensor: MPU6050
- IMU bus: I2C1
- Console: USART2, 115200 baud
- RTOS: CMSIS-RTOS2 / FreeRTOS
- IDE: STM32CubeIDE

## High-level architecture

```text
MPU6050
  |
  | I2C1
  v
SensorTask
  |
  | imuQueueHandle: MPU6050_Data_t samples
  v
ProcessingTask
  |
  | MotionDetect_Update()
  | latestMotionResult
  | motionEventFlags
  v
LoggingTask
  |
  | UART console output / command parsing
  v
USART2
```

The project is split into CubeMX-generated board-support code and user application modules under `Core/Inc` and `Core/Src`.

## Main runtime components

### `main.c`

`main.c` owns the application startup sequence and the RTOS object wiring.

It initializes HAL, the system clock, GPIO, DMA, USART2, I2C1, the console, the runtime configuration, the UART RX ring buffer, and the MPU6050. After that it creates the RTOS primitives and starts four tasks:

- `HeartbeatTask`
- `SensorTask`
- `ProcessingTask`
- `LoggingTask`

Important shared RTOS objects:

- `imuQueueHandle`: transfers raw MPU6050 samples from `SensorTask` to `ProcessingTask`.
- `resultQueueHandle`: stores processed `MotionResult_t` values. The current code writes to it, but the logging path mainly uses `latestMotionResult` plus event flags.
- `uartMutex`: serializes UART console transmissions.
- `uartTxDoneSemaphore`: tracks completion of UART DMA transmissions.
- `motionEventFlags`: notifies `LoggingTask` when a motion state changes or an impact is detected.

### `mpu6050.c` / `mpu6050.h`

This module is the hardware driver layer for the MPU6050.

Responsibilities:

- Wake the MPU6050 from sleep mode.
- Read accelerometer and gyroscope raw registers.
- Convert raw accelerometer values to `g`.
- Convert raw gyroscope values to degrees per second.
- Return one complete `MPU6050_Data_t` sample to the caller.

### `motion_detect.c` / `motion_detect.h`

This module contains the motion-classification state machine.

It computes:

- Acceleration magnitude:

  ```text
  sqrt(ax^2 + ay^2 + az^2)
  ```

- Gyroscope magnitude:

  ```text
  sqrt(gx^2 + gy^2 + gz^2)
  ```

- Low-pass filtered acceleration magnitude:

  ```text
  filtered = 0.10 * current + 0.90 * previous
  ```

Supported states:

- `MOTION_IDLE`
- `MOTION_MOVING`
- `MOTION_HIGH_ACTIVITY`
- `MOTION_IMPACT`

The main thresholds are:

- Leave idle and enter moving: filtered acceleration above `1.25 g`, or gyro magnitude above `80 dps`.
- Return from moving to idle: filtered acceleration below `1.10 g`, and gyro magnitude below `80 dps`.
- Enter high activity: filtered acceleration above `2.00 g`.
- Leave high activity: filtered acceleration below `1.70 g`.
- Detect impact: unfiltered acceleration at or above `2.80 g`.

The separate enter and exit thresholds implement hysteresis. This prevents the state from flickering when the signal hovers near one boundary.

### `uart_console.c` / `uart_console.h`

This module provides UART output helpers.

Responsibilities:

- Store the active UART handle.
- Send blocking UART messages.
- Send UART messages through DMA.
- Use a mutex so multiple tasks do not write to UART at the same time.
- Use a semaphore so DMA output does not start while the previous DMA transfer is still active.

### `ring_buffer.c` / `ring_buffer.h`

This module implements the byte FIFO used by interrupt-driven UART RX.

The UART interrupt callback pushes incoming bytes into the ring buffer. `LoggingTask` pops bytes from the ring buffer, assembles complete command lines, and passes them to the command parser.

### `command_parser.c` / `command_parser.h`

This module implements the UART command interface.

Supported commands:

- `help`: prints the command list.
- `status`: prints current runtime configuration.
- `rate <Hz>`: sets the sampling period through `g_system_config.sample_period_ms`.
- `threshold <g>`: updates `g_system_config.impact_threshold_g`.

Note: the current `threshold <g>` command updates the configuration value, but the motion detector still uses the compile-time `IMPACT_G_THRESHOLD` constant inside `motion_detect.c`. If runtime impact-threshold tuning is required, the detector should read from `g_system_config` or receive the threshold through a setter/API parameter.

### `system_config.c` / `system_config.h`

This module stores runtime configuration values.

Current fields:

- `sample_period_ms`
- `impact_threshold_g`
- `log_mode`

## RTOS task behavior

### `HeartbeatTask`

Toggles `LED2` every 1000 ms. This is a simple liveness indicator showing that the scheduler is running.

### `SensorTask`

Reads the MPU6050 at the configured sampling period and pushes each successful `MPU6050_Data_t` sample into `imuQueueHandle`.

### `ProcessingTask`

Waits for IMU samples from `imuQueueHandle`, calls `MotionDetect_Update()`, then updates:

- `latestMotionResult`
- `previousMotionState`
- `motionEventFlags`
- `resultQueueHandle`

`latestMotionResult` stores the most recent full motion result. Event flags only carry event bits, not the acceleration, gyro, or state values. `LoggingTask` reads `latestMotionResult` after being notified so it can print a complete log line.

### `LoggingTask`

Handles two jobs:

1. It reads UART RX bytes from the ring buffer, assembles command lines, and calls `CommandParser_ProcessLine()`.
2. It checks `motionEventFlags` and prints event messages for state changes or impacts.

## Event logic

The event flags do not decide whether the device is moving. Motion is decided by the state machine in `MotionDetect_Update()`.

`ProcessingTask` sets:

- `MOTION_STATE_CHANGED_FLAG` when `result.state != previousMotionState`.
- `MOTION_IMPACT_FLAG` when `result.impact_detected` is true.

Then `LoggingTask` consumes those flags and prints a human-readable UART message.

## Motion-state decision logic

The moving decision is mainly based on filtered acceleration and gyroscope magnitude:

- From `MOTION_IDLE`, the system enters `MOTION_MOVING` when:

  ```text
  filtered_accel_mag_g > 1.25
  OR
  gyro_mag_dps > 80
  ```

- From `MOTION_MOVING`, the system returns to `MOTION_IDLE` only when:

  ```text
  filtered_accel_mag_g < 1.10
  AND
  gyro_mag_dps < 80
  ```

Impact detection has higher priority than normal moving detection because it uses the raw acceleration magnitude and checks for a stronger, sudden acceleration spike.

## Suggested future improvements

- Connect the `threshold <g>` command to the actual impact-detection threshold.
- Replace the shared `latestMotionResult` event payload pattern with a result/event queue to avoid losing details when events happen quickly.
- Add queue-overflow and ring-buffer-overflow diagnostics.
- Use absolute-time periodic scheduling for more stable sample timing.
- Configure MPU6050 accel and gyro ranges explicitly during initialization.

## Build

Open the project in STM32CubeIDE and build the `Debug` configuration. The generated `Debug/` directory is ignored by Git because it contains rebuildable build artifacts.
