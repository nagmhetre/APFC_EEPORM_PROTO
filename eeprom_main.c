#include "driverlib.h"
#include "device.h"
#include "eeprom_24lc64.h"

#define TEST_ADDRESS1  0x00A0U  //Page 5
#define TEST_ADDRESS2  0x0140U  //Page 10

volatile EEPROM_Status g_writeStatus;
volatile EEPROM_Status g_readStatus;
volatile uint16_t g_testPassed = 0U;
volatile uint16_t g_testFailed = 0U;

static const uint8_t txPage[EEPROM_24LC64_PAGE_SIZE] = {    //Dummy DATA
    0x10U, 0x21U, 0x32U, 0x43U, 0x54U, 0x65U, 0x76U, 0x87U,
    0x98U, 0xA9U, 0xBAU, 0xCBU, 0xDCU, 0xEDU, 0xFEU, 0x0FU,
    0x11U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U, 0x88U,
    0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xF0U, 0x0FU
};

static uint8_t rxPage[EEPROM_24LC64_PAGE_SIZE];
uint8_t rxByte;

//Replace GPIO8 with EEPROM_WP finalized GPIO in eeprom_24lc64.c file

int main(void){
    uint16_t i;
    bool match = true;

    //Device Specific Functions
    //Device_init();
    //Device_initGPIO();

    g_writeStatus = EEPROM24_Init(EEPROM_24LC64_DEFAULT_ADDR);
    if(g_writeStatus == EEPROM_OK){
        g_writeStatus = EEPROM24_WritePage(TEST_ADDRESS1, txPage, EEPROM_24LC64_PAGE_SIZE);
        // g_writeStatus = EEPROM24_WritePage(TEST_ADDRESS1, txPage, (EEPROM_24LC64_PAGE_SIZE + 2));
        // g_writeStatus = EEPROM24_WritePage(TEST_ADDRESS1, txPage, (EEPROM_24LC64_PAGE_SIZE - 2));
        // g_writeStatus = EEPROM24_Write(TEST_ADDRESS2, 0xAAU, 1U);
    }

    if(g_writeStatus == EEPROM_OK){
        g_readStatus = EEPROM24_Read(TEST_ADDRESS1, rxPage, EEPROM_24LC64_PAGE_SIZE);
        // g_readStatus = EEPROM24_Read(TEST_ADDRESS1, rxPage, (EEPROM_24LC64_PAGE_SIZE + 2));
        // g_readStatus = EEPROM24_Read(TEST_ADDRESS1, rxPage, (EEPROM_24LC64_PAGE_SIZE - 2));
        // g_readStatus = EEPROM24_Read(TEST_ADDRESS2, rxByte, 1U);
    }
    else{
        g_readStatus = g_writeStatus;
    }

    if(g_readStatus == EEPROM_OK){
        for(i = 0U; i < EEPROM_24LC64_PAGE_SIZE; i++){
            if(rxPage[i] != txPage[i]) match = false;
            else match = true;
        }
        // if(rxByte != 0xAAU) match = false;
        // else match = true;
    }
    else{
        match = false;
    }

    if(match) g_testPassed = 1U;
    else      g_testFailed = 1U;

    while(1){
        /* On CCS Expressions window monitor below: 
           g_writeStatus, g_readStatus, rxPage,
           g_testPassed and g_testFailed */
        // __asm(" NOP");
    }
}

//--------------------------------------------------------------------------------------------------------------------------------------------------------------
/*[-] END OF FILE [-]*/

