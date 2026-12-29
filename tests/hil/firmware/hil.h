/*!
 * @file  hil.h
 * @brief Report which the host reads from RAM through the debugger.
 *
 * Keep in sync with tools/report.py.
 */
#ifndef HIL_H
#define HIL_H

#include <stdint.h>
#include "hil_profile.h"

#define HIL_MAGIC_0      (0x4F524B4DUL) /* MKRO */
#define HIL_MAGIC_1      (0x314C4948UL) /* HIL1 */
/* Results are a ring, which the host empties while tests are running. */
#ifndef HIL_MAX_RESULTS
#define HIL_MAX_RESULTS  (450)
#endif

/* Report states. */
#define HIL_STATE_WAIT   (1)
#define HIL_STATE_RUN    (2)
#define HIL_STATE_DONE   (3)

/* Result status. */
#define HIL_PASS         (1)
#define HIL_FAIL         (2)
#define HIL_SKIP         (3)
#define HIL_INFO         (4)

/* Why something was skipped, stored as the measured value. */
#define HIL_WHY_NO_STIMULUS   (1)  /* Needs a jumper wire or a port with controllable pulls. */
#define HIL_WHY_LINE_DRIVEN   (2)  /* Something on the board or on a click drives the line. */
#define HIL_WHY_TOO_FAST      (3)  /* Faster than the firmware can observe. */
#define HIL_WHY_NO_DEVICE     (4)  /* No device answered on the bus. */
#define HIL_WHY_NO_SPEED      (5)  /* The MCU can not reach a speed low enough to observe. */

#define HIL_WHY_NOT_SUPPORTED (6)  /* The driver returned an error, which is allowed for this value. */

#define HIL_WHY_NO_PULL_UP    (7)  /* Bus lines are low while idle: pull up resistors are missing or switched off. */

#define HIL_WHY_DEBUG_PIN     (8)  /* The pin belongs to the debug interface. */
#define HIL_WHY_SHARED_PIN    (9)  /* All sockets have the same pin, so two of them can not be used at once. */

/* Groups, bits of the command word. */
#define HIL_GROUP_GPIO   (0x01UL)
#define HIL_GROUP_ADC    (0x02UL)
#define HIL_GROUP_PWM    (0x04UL)
#define HIL_GROUP_UART   (0x08UL)
#define HIL_GROUP_SPI    (0x10UL)
#define HIL_GROUP_I2C    (0x20UL)
#define HIL_GROUP_OW     (0x40UL)
#define HIL_COMMAND_GO   (0x80000000UL)

/* Tests. Higher byte is the group number. */
enum
{
    HIL_T_DELAY = 0x0001,

    HIL_T_GPIO_OUT_HIGH = 0x0101, HIL_T_GPIO_OUT_LOW, HIL_T_GPIO_TOGGLE,
    HIL_T_GPIO_IN_HIGH, HIL_T_GPIO_IN_LOW, HIL_T_GPIO_SHORT,

    HIL_T_ADC_OPEN = 0x0201, HIL_T_ADC_HIGH, HIL_T_ADC_LOW, HIL_T_ADC_RESOLUTION,
    HIL_T_ADC_SWITCH, HIL_T_ADC_VOLTAGE,

    HIL_T_PWM_OPEN = 0x0301, HIL_T_PWM_FREQ, HIL_T_PWM_DUTY, HIL_T_PWM_STOP,
    HIL_T_PWM_RESTART, HIL_T_PWM_PAIR, HIL_T_PWM_TOGGLES,

    HIL_T_UART_OPEN = 0x0401, HIL_T_UART_TX_BAUD, HIL_T_UART_TX_FRAME, HIL_T_UART_TX_PARITY,
    HIL_T_UART_TX_STOP, HIL_T_UART_RX_PIN, HIL_T_UART_LOOP_INTERNAL, HIL_T_UART_LOOP_WIRE,
    HIL_T_UART_BLOCKING, HIL_T_UART_EMPTY, HIL_T_UART_POLLING,

    HIL_T_SPI_OPEN = 0x0501, HIL_T_SPI_IDLE, HIL_T_SPI_WAVE, HIL_T_SPI_MISO_PIN,
    HIL_T_SPI_RATE, HIL_T_SPI_LOOP_INTERNAL, HIL_T_SPI_LOOP_WIRE, HIL_T_SPI_CS,
    HIL_T_SPI_SWITCH, HIL_T_SPI_DUMMY, HIL_T_SPI_SWITCH_AUTO,

    HIL_T_I2C_OPEN = 0x0601, HIL_T_I2C_IDLE, HIL_T_I2C_NACK, HIL_T_I2C_RELEASE,
    HIL_T_I2C_WAVE, HIL_T_I2C_RATE, HIL_T_I2C_SCAN, HIL_T_I2C_DEVICE, HIL_T_I2C_READ,
    HIL_T_I2C_STUCK,

    HIL_T_OW_OPEN = 0x0701, HIL_T_OW_NO_DEVICE, HIL_T_OW_PRESENCE, HIL_T_OW_RESET_TIME, HIL_T_OW_WRITE
};

typedef struct
{
    uint16_t test;
    uint8_t socket;   /* mikroBUS number, 0 when not related. */
    uint8_t status;
    uint32_t param;
    int32_t expected;
    int32_t measured;
} hil_result_t;

typedef struct
{
    uint32_t magic_0;
    uint32_t magic_1;
    uint32_t state;
    uint32_t command;    /* Written by the host. */
    uint32_t heartbeat;  /* Incremented every 10 ms while waiting for the command. */
    uint32_t clock_khz;
    uint32_t capabilities;
    uint32_t sockets;
    uint32_t running;    /* Test which is running, for finding a hang: test, socket. */
    uint32_t running_param;
    uint32_t count;      /* All results so far. */
    uint32_t taken;      /* Written by the host: results which it has read. */
    uint32_t capacity;
    hil_result_t results[ HIL_MAX_RESULTS ];
} hil_report_t;

#define HIL_CAN_PULL      (0x01UL)
#define HIL_CAN_LOOPBACK  (0x02UL)

#endif
