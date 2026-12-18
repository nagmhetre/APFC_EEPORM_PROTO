#ifndef I2C_DRV_H
#define I2C_DRV_H

typedef enum{
    I2C_DRV_OK = 0,
    I2C_DRV_TIMEOUT,
    I2C_DRV_NACK,
    I2C_DRV_BUS_BUSY,
    I2C_DRV_BAD_ARG
} I2C_DrvStatus;

/* Default target is I2C-B, GPIO2=SDA and GPIO3=SCL, 100 kHz. */
void I2C_Drv_init(uint32_t sysclkHz, uint32_t bitRate);
I2C_DrvStatus I2C_Drv_write(uint16_t slave_ADD, const uint8_t *data, uint8_t length, bool sendStop);
I2C_DrvStatus I2C_Drv_read(uint16_t slave_ADD, uint8_t *data, uint8_t length);
I2C_DrvStatus I2C_Drv_writeRead(uint16_t slave_ADD, const uint8_t *txData, uint16_t txLength, uint8_t *rxData, uint16_t rxLength);
I2C_DrvStatus I2C_Drv_probe(uint16_t slave_ADD);
void I2C_Drv_recover(void);

#endif

//--------------------------------------------------------------------------------------------------------------------------------------------------------------
/*[-] END OF FILE [-]*/

