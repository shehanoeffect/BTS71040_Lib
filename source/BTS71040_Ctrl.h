/******************************************************************************
 * @file        BTS71040_Ctrl.h
 * @brief       BTS71040 Application Level Code.
 *
 * @author      Shehan Sooriyaarachchi
 * @date        07-Nov-2024
 * @version     V1.0
 *
 * @details     Basic IO functions over SPI with hard fault detection

 ******************************************************************************/

#ifndef _BTS71040_CTRL_H
#define _BTS71040_CTRL_H

#include "BTS71040.h"
#include "BTS71040_registers.h"

/*====================================================================================================
                        HELPER FUNCTIONS
======================================================================================================*/
uint8_t bitops(uint8_t *variable, uint8_t bitpos, bool setval);
float adc_to_volts(uint32_t adc);
float current_translate(float is_voltage);
/*====================================================================================================
                        GENERAL REGISTER OPERATIONS
======================================================================================================*/
void write_allbits_BTS71040(BTS71040_DaisyChain *self, uint8_t device, registerType *reg, uint8_t data);
void writeBit_BTS71040(BTS71040_DaisyChain *self, uint8_t device, registerType *reg, uint8_t bit, bool val);
void write_SWR(BTS71040_DaisyChain *self, uint8_t device, bool val);
uint8_t readreg_BTS71040(BTS71040_DaisyChain *self, uint8_t device, registerType *reg);
uint8_t readBit_BTS71040(BTS71040_DaisyChain *self, uint8_t device, registerType *reg, uint8_t bit);
void writebit_BTS71040_swr(BTS71040_DaisyChain *self, uint8_t device, registerType *reg, uint8_t bit, bool val);

/*====================================================================================================
                        CONTROL FUNCTIONS FOR SPECIFIC REGISTERS
======================================================================================================*/

// -- Validated functions
void force_writepin_BTS71040(BTS71040_DaisyChain *self, uint8_t device, uint8_t pin, bool val);
uint8_t readpin_BTS71040(BTS71040_DaisyChain *self, uint8_t device, uint8_t pin);
void diagnose_all(BTS71040_DaisyChain *self, uint8_t device);
void mux_currentsense(BTS71040_DaisyChain *self, uint8_t device, uint8_t mux_channel);
void readDCR_BTS71040(BTS71040_DaisyChain *self, uint8_t device);
void BTS71040_sleep(BTS71040_DaisyChain *self, uint8_t device);
void BTS71040_wakeup(BTS71040_DaisyChain *self, uint8_t device);
/*====================================================================================================
                        DERIVED FUNCTIONS FROM BASIC CONTROL FUNCTIONS
======================================================================================================*/
void writepin_BTS71040(BTS71040_DaisyChain *self, uint8_t device, uint8_t pin, bool val);
float BTS71040_get_channel_current(BTS71040_DaisyChain *self, uint8_t device, uint8_t channel);
void BTS71040_protection_service(BTS71040_DaisyChain *self);
void BTS71040_update_device_status(BTS71040_DaisyChain *self);
void hard_reset_BTS71040_channel(BTS71040_DaisyChain *self, uint8_t device, uint8_t channel);
#endif
