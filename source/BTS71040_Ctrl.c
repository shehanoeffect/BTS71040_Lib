/******************************************************************************
 * @file        BTS71040_Ctrl.c
 * @brief       BTS71040 Application Level Code.
 *
 * @author      Shehan Sooriyaarachchi
 * @date        07-Oct-2024
 * @version     V1.0
 *
 * @details     Basic IO functions over SPI with hard fault detection

 ******************************************************************************/

#include "BTS71040_Ctrl.h"
#include "user.h"

/*====================================================================================================
                        HELPER FUNCTIONS
======================================================================================================*/

// function to set_reset bits in a variable
uint8_t bitops(uint8_t *variable, uint8_t bitpos, bool setval)
{
    if (setval == true)
    {
        *variable = *variable | (1 << bitpos); // set a desired bit
    }
    else
    {
        *variable = *variable & ~(1 << bitpos); // reset a desired bit
    }
    return *variable;
}

float adc_to_volts(uint32_t adc)
{
    float volts;
    volts = ((float)adc * 5) / 4096; // 12 bit adc -> 10^12 = 4096
    return volts;
}

float current_translate(float is_voltage)
{
    float current;
    /*Low voltage range: y = 1.6575x + 0
    High voltage range: y = 1.8442x + -0.0766*/
    if (is_voltage <= 0.5)
    {
        current = 1.8417 * is_voltage + 0;
    }
    else
    {
        current = 1.8795 * is_voltage - 0.0104;
    }
    return current;
}

/*====================================================================================================
                        GENERAL REGISTER OPERATIONS
======================================================================================================*/

// Function to set a specific bit of any register to a desired value

void write_allbits_BTS71040(BTS71040_DaisyChain *self, uint8_t device, registerType *reg, uint8_t data)
{
    uint8_t newdata = (reg->write_cmd & 0xF0) | (data & 0x0F);
    self->BTS71040[device].configuration[reg->reg_index] = newdata;
    self->BTS71040[device].txdata = newdata;
    readwrite_BTS71040_chain(self);
}
// Function to set a specific bit of any register to a desired value
void writeBit_BTS71040(BTS71040_DaisyChain *self, uint8_t device, registerType *reg, uint8_t bit, bool val)
{
    uint8_t newData = 0;
    newData = bitops(&(self->BTS71040[device].configuration[reg->reg_index]), bit, val);
    // write_allbits_BTS71040(self,device,reg,newData);
    self->BTS71040[device].txdata = (reg->write_cmd & 0xF0) | (newData & 0x0F);
    readwrite_BTS71040_chain(self);
}

void write_SWR(BTS71040_DaisyChain *self, uint8_t device, bool val)
{
    writeBit_BTS71040(self, device, &_DCR, 3, val);
}

// Function to write to a specific bit of a specific register with SWR configuration
void writebit_BTS71040_swr(BTS71040_DaisyChain *self, uint8_t device, registerType *reg, uint8_t bit, bool val)
{
    if (reg->regType == configure)
    {
        write_SWR(self, device, reg->SWR_bit);
    }
    delay(DUMMY_DELAY);
    writeBit_BTS71040(self, device, reg, bit, val);
}

// Function to read from a specific register
uint8_t readreg_BTS71040(BTS71040_DaisyChain *self, uint8_t device, registerType *reg)
{
    self->BTS71040[device].txdata = reg->read_cmd;
    readwrite_BTS71040_chain(self);
    self->BTS71040[device].diagnose.diagnose_data[reg->reg_index] = (self->BTS71040[device].rxdata) & 0x0F;
    return self->BTS71040[device].diagnose.diagnose_data[reg->reg_index];
}

uint8_t readBit_BTS71040(BTS71040_DaisyChain *self, uint8_t device, registerType *reg, uint8_t bit)
{
    uint8_t bitstatus = (readreg_BTS71040(self, device, reg) >> bit) & 1;
    return bitstatus;
}

/*====================================================================================================
                        CONTROL FUNCTIONS FOR SPECIFIC REGISTERS
======================================================================================================*/

void force_writepin_BTS71040(BTS71040_DaisyChain *self, uint8_t device, uint8_t pin, bool val)
{
    writebit_BTS71040_swr(self, device, &_OUT, pin, val);
}

uint8_t readpin_BTS71040(BTS71040_DaisyChain *self, uint8_t device, uint8_t pin)
{
    self->BTS71040[device].channels[pin].state = readBit_BTS71040(self, device, &_OUT, pin);
}

void diagnose_all(BTS71040_DaisyChain *self, uint8_t device)
{
    readreg_BTS71040(self, device, &_OUT);
    readreg_BTS71040(self, device, &_RCS);
    readreg_BTS71040(self, device, &_SRC);
    readreg_BTS71040(self, device, &_OCR);
    readreg_BTS71040(self, device, &_RCD);
    readreg_BTS71040(self, device, &_KRC);
    readreg_BTS71040(self, device, &_PCS);
    readreg_BTS71040(self, device, &_HWCR);
    readreg_BTS71040(self, device, &_ICS);
    readreg_BTS71040(self, device, &_DCR);
    readreg_BTS71040(self, device, &_WRNDIAG);
    readreg_BTS71040(self, device, &_STDDIAG);
    readreg_BTS71040(self, device, &_ERRDIAG);
}

void mux_currentsense(BTS71040_DaisyChain *self, uint8_t device, uint8_t mux_channel)
{
    uint8_t data = 0;

    if (mux_channel == 0)
    {
        data = (data >> 3) | 0b000; // is is routed ch 1
    }
    if (mux_channel == 1)
    {
        data = (data >> 3) | 0b001; // is is routed ch 2
    }
    if (mux_channel == 2)
    {
        data = (data >> 3) | 0b010; // is is routed ch 3
    }
    if (mux_channel == 3)
    {
        data = (data >> 3) | 0b011; // is is routed ch 4
    }
    else
    {
        // undefined
    }

    write_allbits_BTS71040(self, device, &_DCR, data);
}

void BTS71040_sleep(BTS71040_DaisyChain *self, uint8_t device)
{
    uint8_t data = 0b111;
    write_allbits_BTS71040(self, device, &_DCR, data);
}
void BTS71040_wakeup(BTS71040_DaisyChain *self, uint8_t device)
{
    uint8_t data = 0b000;
    write_allbits_BTS71040(self, device, &_DCR, data);
}

/*====================================================================================================
                        TEMPORARY TEST FUNCTIONS
======================================================================================================*/
void readDCR_BTS71040(BTS71040_DaisyChain *self, uint8_t device)
{
    readreg_BTS71040(self, device, &_DCR);
}

/*====================================================================================================
                        DERIVED FUNCTIONS FROM BASIC CONTROL FUNCTIONS
======================================================================================================*/

void writepin_BTS71040(BTS71040_DaisyChain *self, uint8_t device, uint8_t pin, bool val)
{
    if (self->BTS71040[device].channels[pin].hardfault_counter < FAULTCOUNTER_LIMIT)
    {
        if (self->BTS71040[device].channels[pin].state != val)
        {
            force_writepin_BTS71040(self, device, pin, val);
            self->BTS71040[device].channels[pin].state = val;
        }
    }
}

void hard_reset_BTS71040_channel(BTS71040_DaisyChain *self, uint8_t device, uint8_t channel)
{
    force_writepin_BTS71040(self, device, channel, 0);
    self->BTS71040[device].channels[channel].state = 0;
    self->BTS71040[device].channels[channel].recorded_max_current = 0;
    self->BTS71040[device].channels[channel].hardfault_counter = 0;
}

float BTS71040_get_channel_current(BTS71040_DaisyChain *self, uint8_t device, uint8_t channel)
{
    mux_currentsense(self, device, channel);
    // write the code to read adc channel registered to the device
    uint8_t sample_count = 1;
    uint32_t adc_value = 0;
    // adc_value = read_adc_channel(self->BTS71040[device].adc_channel->channel_i);
    for (int i = 0; i < sample_count; i++)
    {
        adc_value += read_adc_channel(self->BTS71040[device].adc_channel->channel_i); // getting 5 adc values
    }
    adc_value /= sample_count; // averaging the adc values
    float is_volage = adc_to_volts(adc_value);
    // voltage_debug = is_volage;
    float channel_current = current_translate(is_volage);
    return channel_current;
}
//

void BTS71040_protection_service(BTS71040_DaisyChain *self)
{
    for (int device = 0; device < self->daisy_count; device++)
    {
        for (int ch = 0; ch < 4; ch++)
        {
            if (self->BTS71040[device].channels[ch].state == 1)
            {
                float channel_current = BTS71040_get_channel_current(self, device, ch);
                if (channel_current > self->BTS71040[device].channels[ch].recorded_max_current)
                {
                    self->BTS71040[device].channels[ch].recorded_max_current = channel_current;
                }
                if (channel_current > (self->BTS71040[device].channels[ch].channel_current))
                {
                    self->BTS71040[device].channels[ch].hardfault_counter++;
                    if (self->BTS71040[device].channels[ch].hardfault_counter >= FAULTCOUNTER_LIMIT)
                    {
                        force_writepin_BTS71040(self, device, ch, 0);  // immediately turn off the channel in case of hard fault
                        self->BTS71040[device].channels[ch].state = 0; // update channel state
                    }
                }
            }
            else
            {
                // skip the turned off channels
            }
            // osalThreadDelayMicroseconds(1000);
        }
    }
}

void BTS71040_update_device_status(BTS71040_DaisyChain *self)
{
    for (int device = 0; device < self->daisy_count; device++)
    {
        for (int ch = 0; ch < 4; ch++)
        {
            readpin_BTS71040(self, device, ch);
        }
    }
}