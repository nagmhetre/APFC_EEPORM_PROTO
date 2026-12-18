#include "driverlib.h"
#include "device.h"
#include "i2c_drv.h"

#define EEPROM_I2C_BASE       I2CB_BASE
#define I2C_WAIT_LIMIT        200000UL

static I2C_DrvStatus waitStatus(uint16_t mask){
    uint32_t timeout = I2C_WAIT_LIMIT;

    while(timeout-- != 0UL){
        uint16_t status = I2C_getStatus(EEPROM_I2C_BASE);

        if((status & I2C_STS_NO_ACK) != 0U){
            I2C_clearStatus(EEPROM_I2C_BASE, I2C_STS_NO_ACK);
            return I2C_DRV_NACK;
        }
        if((status & I2C_STS_ARB_LOST) != 0U){
            I2C_clearStatus(EEPROM_I2C_BASE, I2C_STS_ARB_LOST);
            return I2C_DRV_BUS_BUSY;
        }
        if((status & mask) != 0U)
            return I2C_DRV_OK;
    }
    return I2C_DRV_TIMEOUT;
}

static I2C_DrvStatus waitStop(void){
    uint32_t timeout = I2C_WAIT_LIMIT;

    while(timeout-- != 0UL){
        if(!I2C_getStopConditionStatus(EEPROM_I2C_BASE) &&
           !I2C_isBusBusy(EEPROM_I2C_BASE))
            return I2C_DRV_OK;
    }
    return I2C_DRV_TIMEOUT;
}

void I2C_Drv_init(uint32_t sysclkHz, uint32_t bitRate){
    /* GPIO2/3 are the I2C-B SDA/SCL mux choices on F28P55x. */
    GPIO_setPinConfig(GPIO_2_I2CB_SDA);
    GPIO_setPinConfig(GPIO_3_I2CB_SCL);
    GPIO_setPadConfig(2U, GPIO_PIN_TYPE_PULLUP);
    GPIO_setPadConfig(3U, GPIO_PIN_TYPE_PULLUP);
    GPIO_setQualificationMode(2U, GPIO_QUAL_ASYNC);
    GPIO_setQualificationMode(3U, GPIO_QUAL_ASYNC);

    SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_I2CB);
    I2C_disableModule(EEPROM_I2C_BASE);
    I2C_initController(EEPROM_I2C_BASE, sysclkHz, bitRate, I2C_DUTYCYCLE_50);
    I2C_setBitCount(EEPROM_I2C_BASE, I2C_BITCOUNT_8);
    I2C_setAddressMode(EEPROM_I2C_BASE, I2C_ADDR_MODE_7BITS);
    I2C_disableFIFO(EEPROM_I2C_BASE);
    I2C_enableModule(EEPROM_I2C_BASE);
}

// void I2CB_init(){
// 	I2C_disableModule(I2CB_BASE);
// 	I2C_initController(I2CB_BASE, DEVICE_SYSCLK_FREQ, I2CB_BITRATE, I2C_DUTYCYCLE_33);
// 	I2C_setConfig(I2CB_BASE, I2C_CONTROLLER_SEND_MODE);
// 	I2C_disableLoopback(I2CB_BASE);
// 	I2C_setOwnAddress(I2CB_BASE, I2CB_OWN_ADDRESS);
// 	I2C_setTargetAddress(I2CB_BASE, I2CB_TARGET_ADDRESS);
// 	I2C_setBitCount(I2CB_BASE, I2C_BITCOUNT_1);
// 	I2C_setDataCount(I2CB_BASE, 1);
// 	I2C_setAddressMode(I2CB_BASE, I2C_ADDR_MODE_7BITS);
// 	I2C_disableExtendedAutomaticClkStretchingMode(I2CB_BASE);
// 	I2C_enableFIFO(I2CB_BASE);
// 	I2C_setFIFOInterruptLevel(I2CB_BASE, I2C_FIFO_TXEMPTY, I2C_FIFO_RXEMPTY);
// 	I2C_setEmulationMode(I2CB_BASE, I2C_EMULATION_STOP_SCL_LOW);
// 	I2C_enableModule(I2CB_BASE);
// }

I2C_DrvStatus I2C_Drv_write(uint16_t slave_ADD, const uint8_t *data, uint8_t length, bool sendStop){
    uint16_t i;
    I2C_DrvStatus result;

    if((data == 0) || (length == 0U) || (slave_ADD > 0x7FU))
        return I2C_DRV_BAD_ARG;

    if(I2C_isBusBusy(EEPROM_I2C_BASE))
        return I2C_DRV_BUS_BUSY;

    I2C_clearStatus(EEPROM_I2C_BASE, I2C_STS_NO_ACK | I2C_STS_ARB_LOST | I2C_STS_STOP_CONDITION);
    I2C_setTargetAddress(EEPROM_I2C_BASE, slave_ADD);
    I2C_setConfig(EEPROM_I2C_BASE, I2C_CONTROLLER_SEND_MODE);
    I2C_setDataCount(EEPROM_I2C_BASE, length);
    I2C_sendStartCondition(EEPROM_I2C_BASE);

    for(i = 0U; i < length; i++){
        result = waitStatus(I2C_STS_TX_DATA_RDY);
        if(result != I2C_DRV_OK){
            I2C_sendStopCondition(EEPROM_I2C_BASE);
            (void)waitStop();
            return result;
        }
        I2C_putData(EEPROM_I2C_BASE, data[i]);
    }

    result = waitStatus(I2C_STS_BYTE_SENT);
    if(result != I2C_DRV_OK){
        I2C_sendStopCondition(EEPROM_I2C_BASE);
        (void)waitStop();
        return result;
    }

    if(sendStop){
        I2C_sendStopCondition(EEPROM_I2C_BASE);
        result = waitStop();
        if(result != I2C_DRV_OK)
            return result;
    }
    return I2C_DRV_OK;
}  

I2C_DrvStatus I2C_Drv_read(uint16_t slave_ADD, uint8_t *data, uint8_t length){
    uint16_t i;
    I2C_DrvStatus result;

    if((data == 0) || (length == 0U) || (slave_ADD > 0x7FU))
        return I2C_DRV_BAD_ARG;\

    if(I2C_isBusBusy(EEPROM_I2C_BASE))
        return I2C_DRV_BUS_BUSY;

    I2C_clearStatus(EEPROM_I2C_BASE, I2C_STS_NO_ACK | I2C_STS_ARB_LOST | I2C_STS_STOP_CONDITION);
    I2C_setTargetAddress(EEPROM_I2C_BASE, slave_ADD);
    I2C_setConfig(EEPROM_I2C_BASE, I2C_CONTROLLER_RECEIVE_MODE);
    I2C_setDataCount(EEPROM_I2C_BASE, length);
    I2C_sendStartCondition(EEPROM_I2C_BASE);

    for(i = 0U; i < length; i++){
        result = waitStatus(I2C_STS_RX_DATA_RDY);
        if(result != I2C_DRV_OK){
            I2C_sendStopCondition(EEPROM_I2C_BASE);
            (void)waitStop();
            return result;
        }
        data[i] = (uint8_t)I2C_getData(EEPROM_I2C_BASE);
        I2C_clearStatus(EEPROM_I2C_BASE, I2C_STS_RX_DATA_RDY);
    }

    I2C_sendStopCondition(EEPROM_I2C_BASE);
    return waitStop();
}

I2C_DrvStatus I2C_Drv_writeRead(uint16_t slave_ADD, const uint8_t *txData, uint16_t txLength, uint8_t *rxData, uint16_t rxLength){
    uint16_t i;
    I2C_DrvStatus result;

    if((txData == 0) || (rxData == 0) || (txLength == 0U) || (rxLength == 0U) || (slave_ADD > 0x7FU))
        return I2C_DRV_BAD_ARG;

    if(I2C_isBusBusy(EEPROM_I2C_BASE))
        return I2C_DRV_BUS_BUSY;

    I2C_clearStatus(EEPROM_I2C_BASE, I2C_STS_NO_ACK | I2C_STS_ARB_LOST | I2C_STS_STOP_CONDITION);
    I2C_setTargetAddress(EEPROM_I2C_BASE, slave_ADD);
    I2C_setConfig(EEPROM_I2C_BASE, I2C_CONTROLLER_SEND_MODE);
    I2C_setDataCount(EEPROM_I2C_BASE, txLength);
    I2C_sendStartCondition(EEPROM_I2C_BASE);

    for(i = 0U; i < txLength; i++){
        result = waitStatus(I2C_STS_TX_DATA_RDY);
        if(result != I2C_DRV_OK){
            I2C_sendStopCondition(EEPROM_I2C_BASE);
            (void)waitStop();
            return result;
        }
        I2C_putData(EEPROM_I2C_BASE, txData[i]);
    }

    result = waitStatus(I2C_STS_BYTE_SENT);
    if(result != I2C_DRV_OK){
        I2C_sendStopCondition(EEPROM_I2C_BASE);
        (void)waitStop();
        return result;
    }

    /* Repeated START: EEPROM address pointer is retained. */
    I2C_setConfig(EEPROM_I2C_BASE, I2C_CONTROLLER_RECEIVE_MODE);
    I2C_setDataCount(EEPROM_I2C_BASE, rxLength);
    I2C_sendStartCondition(EEPROM_I2C_BASE);

    for(i = 0U; i < rxLength; i++){
        result = waitStatus(I2C_STS_RX_DATA_RDY);
        if(result != I2C_DRV_OK)
        {
            I2C_sendStopCondition(EEPROM_I2C_BASE);
            (void)waitStop();
            return result;
        }
        rxData[i] = (uint8_t)I2C_getData(EEPROM_I2C_BASE);
        I2C_clearStatus(EEPROM_I2C_BASE, I2C_STS_RX_DATA_RDY);
    }

    I2C_sendStopCondition(EEPROM_I2C_BASE);
    return waitStop();
}

void I2C_Drv_recover(void){
    I2C_disableModule(EEPROM_I2C_BASE);
    I2C_enableModule(EEPROM_I2C_BASE);
    I2C_clearStatus(EEPROM_I2C_BASE, I2C_STS_NO_ACK | I2C_STS_ARB_LOST | I2C_STS_STOP_CONDITION | I2C_STS_RX_DATA_RDY);
}

I2C_DrvStatus I2C_Drv_probe(uint16_t slave_ADD){
    /* A single word-address byte is a safe ACK-poll probe: it does not
       supply the complete 16-bit word address plus data required to start
       an EEPROM array write. Any changed address pointer is overwritten
       by the next random-read/write transaction. */
    const uint8_t dummyAddressHigh = 0x00U;
    return I2C_Drv_write(slave_ADD, &dummyAddressHigh, 1U, true);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------------------
/*[-] END OF FILE [-]*/


