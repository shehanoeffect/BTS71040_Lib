/******************************************************************************
 * @file        BTS71040.c
 * @brief       BTS71040 base driver for SPI communication
 *
 * @date        07-Oct-2024
 * @version     V1.0
 *
 * @details     Implements functions defined in BTS71040.h
 ******************************************************************************/

#include "BTS71040.h"
#include <string.h>
#include "user.h"

void compile_device_data(BTS71040_DaisyChain *self)
{
    // Clear txBuffer and copy the previous txBuffer contents
    for (int i = 0; i < self->daisy_count; i++)
    {
        self->prev_txBuffer[i] = self->txBuffer[i];
        self->txBuffer[i] = 0;
    }
    for (int i = 0; i < self->daisy_count; i++)
    {
        self->txBuffer[i] = self->BTS71040[i].txdata;
    }
}

void decompile_device_data(BTS71040_DaisyChain *self)
{
    // Populate the rxdata of each device with data from rxBuffer
    for (int i = 0; i < self->daisy_count; i++)
    {
        self->BTS71040[i].rxdata = self->rxBuffer[i];
    }
}

void BTS71040_register_adc_channel(BTS71040_DaisyChain* self,uint8_t device, ADC_ChannelType* adc_channel ){
    self->BTS71040[device].adc_channel = adc_channel;
}

void BTS71040_register_spi_channel(BTS71040_DaisyChain* self, SPI_CH* channel)
{
    self->spi_channel = channel;
    channel->txbuf_ptr = &(self->txBuffer); // pointer to txbuffer
    channel->rxbuf_ptr = &(self->rxBuffer);
    channel->buf_len = self->daisy_count;
}

void init_BTS71040_chain(BTS71040_DaisyChain *self, uint8_t daisy_count, SPI_CH* spi_channel)
{
    self->daisy_count = daisy_count;

    // Dynamically allocate arrays based on daisy_count
    self->BTS71040 = (BTS71040_DeviceType *)malloc(daisy_count * sizeof(BTS71040_DeviceType));
    self->txBuffer = (uint8_t *)malloc(daisy_count * sizeof(uint8_t));
    self->rxBuffer = (uint8_t *)malloc(daisy_count * sizeof(uint8_t));
    self->prev_txBuffer = (uint8_t *)malloc(daisy_count * sizeof(uint8_t));
    self->dummyFrame = (uint8_t*)malloc(daisy_count * sizeof(uint8_t));

    // Handle allocation failures
    if (!self->BTS71040 || !self->txBuffer || !self->rxBuffer || !self->prev_txBuffer)
    {
        free(self->BTS71040);
        free(self->txBuffer);
        free(self->rxBuffer);
        free(self->prev_txBuffer);
        self->BTS71040 = NULL;
        self->txBuffer = NULL;
        self->rxBuffer = NULL;
        self->prev_txBuffer = NULL;
        return;
    }

    memset(self->BTS71040, 0, daisy_count * sizeof(BTS71040_DeviceType));
    memset(self->txBuffer, 0, daisy_count * sizeof(uint8_t));
    memset(self->rxBuffer, 0, daisy_count * sizeof(uint8_t));
    memset(self->prev_txBuffer, 0, daisy_count * sizeof(uint8_t));
    memset(self->dummyFrame, 0, daisy_count * sizeof(uint8_t));
    
    // Register SPI channel
    BTS71040_register_spi_channel(self, spi_channel);
    self->spi_channel->spi_init(self->spi_channel);
    
    for(int device=0;device<daisy_count;device++){
        for(int ch = 0; ch<4; ch++){
            BTS71040_set_channel_configs(self,device,ch,DEFAULT_CURRENT_LIMIT);
        }
    }
}



void BTS71040_set_channel_configs(BTS71040_DaisyChain *self, uint8_t device, uint8_t channel, float current_limit){
    if(current_limit == 0){
        self->BTS71040[device].channels[channel].channel_current = DEFAULT_CURRENT_LIMIT;
    }
    else{
        self->BTS71040[device].channels[channel].channel_current = current_limit;
    }
}


void send_dummy_frame(BTS71040_DaisyChain *self)
{
    // Send dummy frame
    self->txBuffer = self->dummyFrame;
    self->spi_channel->spi_exchange(self->spi_channel);
    wait_for_spi_completion(); // NEED TO BE TAKEN OUT
}

void send_dummy_frame_with_delay(BTS71040_DaisyChain *self, uint8_t wait_time_ms)
{
    // Wait for the specified time
    delay(wait_time_ms);
    send_dummy_frame(self);
}

void write_BTS71040_chain(BTS71040_DaisyChain *self)
{
    // Transmit the data frame
    compile_device_data(self);
    self->spi_channel->spi_send(self->spi_channel);
    wait_for_spi_completion();
}

void readwrite_BTS71040_chain(BTS71040_DaisyChain *self)
{
    // Transmit and receive data frame
    compile_device_data(self);
    self->spi_channel->spi_exchange(self->spi_channel);
    wait_for_spi_completion();
    send_dummy_frame_with_delay(self, DUMMY_DELAY);
    decompile_device_data(self);
}

