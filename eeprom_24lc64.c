#include "driverlib.h"
#include "eeprom_24lc64.h"
#include "i2c_drv.h"

#define EEPROM_WRITE_CYCLE_TIMEOUT_MS  10U

static uint16_t g_slaveAddress = EEPROM_24LC64_DEFAULT_ADDR;
static bool g_initialized = false;

void EEPROM_Port_init(void){
    /* GPIO4 and GPIO8 are deliberately muxed as GPIO outputs. */
    GPIO_setPinConfig(GPIO_4_GPIO4);    
    GPIO_setPinConfig(GPIO_8_GPIO8); //Replace after EEPROM_WP is finalized
    GPIO_setDirectionMode(EEPROM_POWER_GPIO, GPIO_DIR_MODE_OUT);
    GPIO_setDirectionMode(EEPROM_WP_GPIO, GPIO_DIR_MODE_OUT);
    GPIO_setPadConfig(EEPROM_POWER_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setPadConfig(EEPROM_WP_GPIO, GPIO_PIN_TYPE_STD);

    GPIO_writePin(EEPROM_POWER_GPIO, 0U);
    GPIO_writePin(EEPROM_WP_GPIO, EEPROM_WP_PROTECT_LEVEL);
}

void EEPROM_Port_powerOn(void){
    GPIO_writePin(EEPROM_POWER_GPIO, EEPROM_POWER_ON_LEVEL);
    //Allow VCC to stabilize atleast for 2ms; verify board requirement.
    //EEPROM_Port_delayMs(2U);
}

void EEPROM_Port_powerOff(void){
    GPIO_writePin(EEPROM_POWER_GPIO, 0U);
}

void EEPROM_Port_setWriteProtect(bool protect){
    GPIO_writePin(EEPROM_WP_GPIO, protect ? EEPROM_WP_PROTECT_LEVEL : (1U - EEPROM_WP_PROTECT_LEVEL));
}

// void EEPROM_Port_delayMs(uint16_t ms){
//     while(ms-- != 0U){
//         /* Assumes SYSCLK = 160 MHz. Adjust if system clock differs. */
//         SysCtl_delay(160000UL / 5UL);
//     }
// }

static EEPROM_Status mapI2C(I2C_DrvStatus s){
    if(s == I2C_DRV_OK) return EEPROM_OK;
    if(s == I2C_DRV_TIMEOUT) return EEPROM_ERROR_TIMEOUT;
    return EEPROM_ERROR_I2C;
}

static bool validRange(uint16_t address, uint8_t length){
    return (length > 0U) && ((uint32_t)address + (uint32_t)length <= EEPROM_24LC64_SIZE_BYTES);
}

//    A zero-data address probe: the START+STOP with address is generated
//    using a one-byte harmless control transfer is not safe for EEPROM data.
//    Instead, use a one-byte pointer write only after a valid pointer has
//    already been selected. The implementation below uses DriverLib directly
//    through the driver-level probe helper.

static EEPROM_Status probeAddress(void){
    return mapI2C(I2C_Drv_probe(g_slaveAddress));
}

EEPROM_Status EEPROM24_Init(uint16_t slaveAddress){
    if((slaveAddress < 0x50U) || (slaveAddress > 0x57U))
        return EEPROM_ERROR_ARGUMENT;

    g_slaveAddress = slaveAddress;
    EEPROM_Port_init();
    EEPROM_Port_powerOn();
    I2C_Drv_init(160000000UL, 100000UL);
    EEPROM_Port_setWriteProtect(true);
    g_initialized = true;
    return EEPROM24_Probe();
}

EEPROM_Status EEPROM24_Probe(void){
    if(!g_initialized) return EEPROM_ERROR_ARGUMENT;
    return probeAddress();
}


EEPROM_Status EEPROM24_WritePage(uint16_t address, const uint8_t *data, uint8_t length){
    uint8_t tx[EEPROM_24LC64_PAGE_SIZE + 2U];
    uint16_t i;
    uint16_t pageRemaining;
    EEPROM_Status status;

    if(!g_initialized || (data == 0) || (length == 0U))
        return EEPROM_ERROR_ARGUMENT;

    if(!validRange(address, length))
        return EEPROM_ERROR_RANGE;

    pageRemaining = (uint16_t)(EEPROM_24LC64_PAGE_SIZE - (address % EEPROM_24LC64_PAGE_SIZE));

    if(length > pageRemaining)
        return EEPROM_ERROR_RANGE;

    tx[0] = (uint8_t)(address >> 8);
    tx[1] = (uint8_t)(address & 0xFFU);
    for(i = 0U; i < length; i++) tx[i + 2U] = data[i];

    EEPROM_Port_setWriteProtect(false);
    status = mapI2C(I2C_Drv_write(g_slaveAddress, tx, (uint8_t)(length + 2U), true));
    EEPROM_Port_setWriteProtect(true);
    if(status != EEPROM_OK) return status;

    /* ACK polling waits for the internal EEPROM write cycle to finish. */
    for(i = 0U; i < EEPROM_WRITE_CYCLE_TIMEOUT_MS; i++){
        if(probeAddress() == EEPROM_OK) return EEPROM_OK;
        //EEPROM_Port_delayMs(1U);
    }
    return EEPROM_ERROR_TIMEOUT;
}

EEPROM_Status EEPROM24_Write(uint16_t address, const uint8_t *data, uint8_t length){
    uint16_t chunk;
    uint16_t offset = 0U;
    uint16_t remaining = length;
    EEPROM_Status status;

    if((data == 0) || (length == 0U)) return EEPROM_ERROR_ARGUMENT;
    if(!validRange(address, length)) return EEPROM_ERROR_RANGE;

    while(remaining > 0U){
        chunk = (uint16_t)(EEPROM_24LC64_PAGE_SIZE - ((address + offset) % EEPROM_24LC64_PAGE_SIZE));
        if(chunk > remaining) chunk = remaining;

        status = EEPROM24_WritePage((uint16_t)(address + offset), &data[offset], chunk);

        if(status != EEPROM_OK) return status;
        offset = (uint16_t)(offset + chunk);
        remaining = (uint16_t)(remaining - chunk);
    }
    return EEPROM_OK;
}

EEPROM_Status EEPROM24_Read(uint16_t address, uint8_t *data, uint8_t length){
    uint8_t wordAddress[2];

    if(!g_initialized || (data == 0) || (length == 0U))
        return EEPROM_ERROR_ARGUMENT;
    if(!validRange(address, length)) return EEPROM_ERROR_RANGE;

    wordAddress[0] = (uint8_t)(address >> 8);
    wordAddress[1] = (uint8_t)(address & 0xFFU);
    return mapI2C(I2C_Drv_writeRead(g_slaveAddress, wordAddress, 2U, data, length));
}

EEPROM_Status EEPROM24_ReadPage(uint16_t pageNumber, uint8_t data[32]){
    if(pageNumber >= (EEPROM_24LC64_SIZE_BYTES / EEPROM_24LC64_PAGE_SIZE))
        return EEPROM_ERROR_RANGE;

    return EEPROM24_Read((uint16_t)(pageNumber * EEPROM_24LC64_PAGE_SIZE), data, EEPROM_24LC64_PAGE_SIZE);
}

EEPROM_Status EEPROM24_WritePageNumber(uint16_t pageNumber, const uint8_t data[32]){
    if(pageNumber >= (EEPROM_24LC64_SIZE_BYTES / EEPROM_24LC64_PAGE_SIZE))
        return EEPROM_ERROR_RANGE;
    
    return EEPROM24_WritePage((uint16_t)(pageNumber * EEPROM_24LC64_PAGE_SIZE), data, EEPROM_24LC64_PAGE_SIZE);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------------------
/*[-] END OF FILE [-]*/

