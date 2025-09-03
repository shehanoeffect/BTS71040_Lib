/*
 * adc_driver.h
 *
 *  Created on: Sep 3, 2024
 *      Author: shehans
 */

#include "saradc_lld_cfg.h"

#ifndef ADC_DRIVER_H_
#define ADC_DRIVER_H_

#ifdef __cplusplus
extern "C"
{
#endif

#define NUMOFCHANNELS 4

typedef struct
{
    uint8_t channel_i;
    uint8_t anp_i;
    uint32_t adc_value;
} ADC_ChannelType;

extern ADC_ChannelType adc_channels[NUMOFCHANNELS];

void ADC_init(void);
void saradcconf_conv_cb(SARADCDriver *saradcp);
uint32_t read_adc_channel(uint8_t channel_i);

#ifdef __cplusplus
}
#endif

#endif /* ADC_DRIVER_H_ */
