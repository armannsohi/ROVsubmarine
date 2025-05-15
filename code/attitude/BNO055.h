#ifndef BNO055_SENSOR_H
#define BNO055_SENSOR_H

#include <string>

// Device I2C address
#define BNO055_ADDRESS_A         0x28

// Chip ID and related
#define BNO055_CHIP_ID_ADDR      0x00
#define BNO055_ID                0xA0

// Operation and power modes
#define BNO055_OPR_MODE_ADDR     0x3D
#define BNO055_SYS_TRIGGER_ADDR  0x20
#define BNO055_PAGE_ID_ADDR      0x07
#define BNO055_PWR_MODE_ADDR     0x3E
#define BNO055_UNIT_SEL_ADDR     0x3B
#define POWER_MODE_NORMAL        0x00
#define OPERATION_MODE_NDOF      0x0C

// Euler angle registers
#define BNO055_EULER_H_LSB_ADDR  0x1A
#define BNO055_EULER_H_MSB_ADDR  0x1B
#define BNO055_EULER_R_LSB_ADDR  0x1C
#define BNO055_EULER_R_MSB_ADDR  0x1D
#define BNO055_EULER_P_LSB_ADDR  0x1E
#define BNO055_EULER_P_MSB_ADDR  0x1F

// Temperature register
#define BNO055_TEMP_ADDR         0x34

// Delay macro (milliseconds)
#define delay(A) (usleep(1000 * (A)))

// Use C++ string
using std::string;

// Externally declared file descriptor
extern int fd;

// Function declarations
void setup(void);
string sensor_query(void);

#endif // BNO055_SENSOR_H
