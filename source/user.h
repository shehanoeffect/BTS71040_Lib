#ifndef _USER_H
#define _USER_H

#include "spi_lld.h"
#include "spi_lld_cfg.h"
#include <stdlib.h>
#include "adc_driver.h"

/*====================================================================================================
                        SPI RELATED USER PARAMETERS
======================================================================================================*/

// Forward declaration of SPI_CH type
typedef struct SPI_CH SPI_CH;

// ----Function prototypes ---
// -- spi
void spi_init(SPI_CH* self);
void spi_send(SPI_CH* self);
void spi_exchange(SPI_CH* self);
void bts71040_cb(SPIDriver *spip); // spi tx cplt callback
void wait_for_spi_completion(void);

typedef struct SPI_CH {
    SPIDriver* driver;
    SPIConfig* configuration;
    uint8_t** rxbuf_ptr;  // This holds the double pointer to the rx buffer of the device
    uint8_t** txbuf_ptr;
    uint8_t buf_len;      // Buffer length
    void (*spi_init)(struct SPI_CH* self);
    void (*spi_send)(struct SPI_CH* self);
    void (*spi_exchange)(struct SPI_CH* self);
} SPI_CH;

// Define SPI channel instance
extern SPI_CH SPICHANNEL_1;

/*====================================================================================================
                        TIMING RELATED USER PARAMETERS
======================================================================================================*/
// -- timer
bool pseudo_delay(unsigned long interval) ;
void delay(uint8_t delay);


/*====================================================================================================
                        ADC RELATED USER PARAMETERS
======================================================================================================*/



#endif // _USER_H
