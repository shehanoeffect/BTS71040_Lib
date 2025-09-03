/******************************************************************************
 * @file        BTS71040.h
 * @brief       BTS71040 base driver for SPI communication
 * @author      Shehan Sooriyaarachchi
 * @date        07-Nov-2024
 * @version     V1.0
 *
 * @details     Defines types and function prototypes for BTS71040 SPI communication
 *              control and data handling.
 ******************************************************************************/

#ifndef _BTS71040_H
#define _BTS71040_H

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "malloc.h"
#include "user.h"
#include "spi_lld_cfg.h"

#define DUMMY_DELAY 5
#define FAULTCOUNTER_LIMIT 2
#define DEFAULT_CURRENT_LIMIT 3

// ========================== DEVELOPER SETTINGS ======================================

//========================== TEMPORARY TEST VARIABLES : THESE VARIABLES NEED TO BE PARSED DURING INIT ================
// uint8_t dummyframe[2];

// ========================== BTS71040 DEVICES AND CHAIN TYPE DEFINITIONS =============================
typedef struct
{
    uint8_t diagnose_data[13]; // stores the diagnosis data related to all 13 varieties
    uint8_t set_pins;
    uint8_t pin_status;
    uint8_t faulty_pins;
    uint8_t hardfault_counter;
} BTS71040_DiagnoseType;

typedef struct
{
    float channel_current;
    bool state; // on or off
    float recorded_max_current;
    uint8_t hardfault_counter;
} BTS71040_ChannelType;

typedef struct
{
    BTS71040_ChannelType channels[4];
    BTS71040_DiagnoseType diagnose;
    uint8_t configuration[10]; // data for configuration registers
    uint8_t rxdata;
    uint8_t txdata;
    ADC_ChannelType *adc_channel;
} BTS71040_DeviceType;

typedef struct
{
    uint8_t daisy_count;
    BTS71040_DeviceType *BTS71040;
    uint8_t *dummyFrame;
    uint8_t *txBuffer;
    uint8_t *rxBuffer;
    uint8_t *prev_txBuffer;
    SPI_CH *spi_channel;
} BTS71040_DaisyChain;

void compile_device_data(BTS71040_DaisyChain *self);
void decompile_device_data(BTS71040_DaisyChain *self);
void BTS71040_register_spi_channel(BTS71040_DaisyChain *self, SPI_CH *channel);
void BTS71040_set_channel_configs(BTS71040_DaisyChain *self, uint8_t device, uint8_t channel, float current_limit);
void init_BTS71040_chain(BTS71040_DaisyChain *self, uint8_t daisy_count, SPI_CH *spi_channel);
void send_dummy_frame(BTS71040_DaisyChain *self);
void delay_ms(uint32_t ms);
void delay_micros(uint32_t micros);
void send_dummy_frame_with_delay(BTS71040_DaisyChain *self, uint8_t wait_time_ms);
void write_BTS71040_chain(BTS71040_DaisyChain *self);
void readwrite_BTS71040_chain(BTS71040_DaisyChain *self);
void bts71040_cb(SPIDriver *spip);
void wait_for_spi_completion();
void BTS71040_register_adc_channel(BTS71040_DaisyChain *self, uint8_t device, ADC_ChannelType *adc_channel);
#endif
