#include "user.h"
#include <stdlib.h>

// Define SPI channel instance with specific configurations
SPI_CH SPICHANNEL_1 = {
    .driver = &SPID2,
    .configuration = &spi_config_bts71040,
    .spi_init = spi_init,
    .spi_send = spi_send,
    .spi_exchange = spi_exchange
};

//========== BELOW FUNCTIONS NEED TO BE DEFINED BY THE USER BASED ON THE WORKING PLATFORM =============

// Function definitions

/*====================================================================================================
                        TIMING RELATED USER PARAMETERS
======================================================================================================*/
bool pseudo_delay(unsigned long interval) {
    static unsigned long previousMillis = 0;
    unsigned long currentMillis = osalThreadGetMilliseconds();

    if (currentMillis - previousMillis >= interval) {
        previousMillis = currentMillis;
        return true;
    }
    return false;
}
void delay(uint8_t delay){
    osalThreadDelayMilliseconds(delay);
}


/*====================================================================================================
                        SPI RELATED USER PARAMETERS
======================================================================================================*/

void spi_init(SPI_CH* self) {
    spi_lld_start(self->driver, self->configuration);
}

void spi_send(SPI_CH* self) {
    spi_lld_send(self->driver, self->buf_len, *(self->txbuf_ptr));
}

void spi_exchange(SPI_CH* self) {
    spi_lld_exchange(self->driver, self->buf_len, *(self->txbuf_ptr), *(self->rxbuf_ptr));
}

// -- spi call back
bool spitxcplt = false;

void bts71040_cb(SPIDriver *spip)
{
    spitxcplt = true;
}

void wait_for_spi_completion()
{
    // Wait until SPI transaction is complete
    while (!spitxcplt);
    spitxcplt = false;
}

/*====================================================================================================
                        ADC RELATED USER PARAMETERS
======================================================================================================*/
