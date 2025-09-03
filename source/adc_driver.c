/*
 * adc_driver.c
 *
 *  Created on: Sep 3, 2024
 *      Author: shehans
 */

#include "adc_driver.h"

ADC_ChannelType adc_channels[NUMOFCHANNELS] = {
    {.channel_i = 0, .anp_i = 1, .adc_value = 0},
    {.channel_i = 1, .anp_i = 2, .adc_value = 0},
    {.channel_i = 2, .anp_i = 3, .adc_value = 0},
    {.channel_i = 3, .anp_i = 4, .adc_value = 0},
};

void ADC_init(void)
{
    SARADCDriver *driverUnderTest;
    driverUnderTest = &SARADC12D1;
    saradc_lld_start(driverUnderTest, &saradc_config_saradcconf);
    saradc_lld_start_conversion(driverUnderTest);
}

void saradcconf_conv_cb(SARADCDriver *saradcp)
{
    for (uint8_t i = 0; i < NUMOFCHANNELS; i++)
    {
        adc_channels[i].adc_value = saradc_lld_readchannel(saradcp, adc_channels[i].anp_i);
     
    }
}

uint32_t read_adc_channel(uint8_t channel_i)
{
    if (channel_i >= NUMOFCHANNELS)
    {
        // Error code for invalid channel
    }
    return adc_channels[channel_i].adc_value;
}
