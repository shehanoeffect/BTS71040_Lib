/****************************************************************************
 *
 * Copyright © 2018-2019 STMicroelectronics - All Rights Reserved
 *
 * This software is licensed under SLA0098 terms that can be found in the
 * DM00779817_1_0.pdf file in the licenses directory of this software product.
 *
 * THIS SOFTWARE IS DISTRIBUTED "AS IS," AND ALL WARRANTIES ARE DISCLAIMED,
 * INCLUDING MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
 *
 *****************************************************************************/

/* Inclusion of the main header files of all the imported components in the
   order specified in the application wizard. The file is generated
   automatically.*/
#include "components.h"

#include "BTS71040_Device.h"
#include "BTS71040_Ctrl.h"
#include "BTS71040.h"

// temporary stuff
#include "adc_driver.h"
//

bool sendonce;
bool diagnose = 0;
bool read_OUT;
bool write_OUT;
bool reset;
bool readpin = 0;
bool readall = 0;
bool mux = 0;
bool clear_errors = 0;
bool sleep = 0;
bool wakeup = 0;
//================================== temporary variables========================================

float channel_current ;

//===========================================================================================

uint8_t device;
uint8_t pin;
/*
 * Application entry point.
 */
int main(void)
{

  /* Initialization of all the imported components in the order specified in
     the applicatsion wizard. The function is generated automatically.*/
  componentsInit();

  /* Enable Interrupts */
  irqIsrEnable();
  //   init_BTS71040_device(&BTS71040_D1,&SPID2,&spi_config_BTS71040);
  ADC_init();
  init_BTS71040_chain(&BTS71040_chain2,2, &SPICHANNEL_1);
  BTS71040_register_adc_channel(&BTS71040_chain2,0,&(adc_channels[0]));
  BTS71040_set_channel_configs(&BTS71040_chain2,0,2,0.3);  // Optional : This is used to set custom current limits
  BTS71040_update_device_status(&BTS71040_chain2);
  /* Application main loop, two SPI configuration are used alternating them.*/
  for (;;)
  {
    pal_lld_togglepad(PORT_E, PE_LED13); /* LED ON.                  */

    if(write_OUT){
     // force_writepin_BTS71040(&BTS71040_chain2, 0, 0 , 1);
       //force_writepin_BTS71040(&BTS71040_chain2, 0, 1 , 1);
        writepin_BTS71040(&BTS71040_chain2, 0, 2 , 1);
       //force_writepin_BTS71040(&BTS71040_chain2, 0, 3 , 1);
      write_OUT = 0;
    }
    if(reset){
      writepin_BTS71040(&BTS71040_chain2, 0, 3 , 0);
      writepin_BTS71040(&BTS71040_chain2, 0, 2 , 0);
      writepin_BTS71040(&BTS71040_chain2, 0, 1 , 0);
      writepin_BTS71040(&BTS71040_chain2, 0, 0 , 0);
      reset = 0;
    }
    if(clear_errors){
      hard_reset_BTS71040_channel(&BTS71040_chain2,0,2);
      clear_errors = 0;
    }
    if(readall){
        diagnose_all(&BTS71040_chain2, 0);
        readall = 0;
    }
    if(mux){
    mux_currentsense(&BTS71040_chain2, 0, 2);
    readDCR_BTS71040(&BTS71040_chain2, 0);
    mux = 0;
    }
    if(sleep){
      BTS71040_sleep(&BTS71040_chain2,0);
      BTS71040_sleep(&BTS71040_chain2,1);
      sleep = 0;
    }
     if(wakeup){
      BTS71040_wakeup(&BTS71040_chain2,0);
      BTS71040_wakeup(&BTS71040_chain2,1);
      wakeup = 0;
    }
    

//=============================== TEMPORARY DEBUGGING =======================
channel_current = BTS71040_get_channel_current(&BTS71040_chain2,0,2);
BTS71040_protection_service(&BTS71040_chain2);

//===========================================================================
  osalThreadDelayMilliseconds(100);
  }
}
