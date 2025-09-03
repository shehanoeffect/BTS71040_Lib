/******************************************************************************
 * @file        BTS71040_registers.c
 * @brief       Device Register Declaration file
 * @author      Shehan Sooriyaarachchi
 * @date        07-Oct-2024
 * @version     V1.0

 ******************************************************************************/

#ifndef _BTS71040_REG_
#define _BTS71040_REG_

#include <stdint.h>

#define DEBUG 1

// Enum for register types: Diagnosis or Configuration
enum register_type
{
    diagnos = 0,
    configure = 1
};

// Enum for register indices
enum register_index
{
    // 10 configuration registers
    OUT = 0,
    RCS,
    SRC,
    OCR,
    RCD,
    KRC,
    PCS,
    HWCR,
    ICS,
    DCR,
    // 3 diagnosis registers
    WRNDIAG,
    STDDIAG,
    ERRDIAG
};

// Structure to define register properties
typedef struct
{
#if DEBUG == 1
    char *regName; // Register name for debugging
#endif
    enum register_index reg_index; // Index of the register
    enum register_type regType;    // Type of the register (diagnos or configure)
    uint8_t write_cmd;             // Command to write to the register
    uint8_t read_cmd;              // Command to read from the register
    uint8_t read_response;         // Expected read response from the register
    uint8_t SWR_bit : 1;           // SWR bit, used only for write commands
} registerType;

// Declarations of registers
extern registerType _WRNDIAG; // diagnosis register
extern registerType _STDDIAG; // diagnosis register
extern registerType _ERRDIAG; // diagnosis register
extern registerType _OUT;
extern registerType _RCS;
extern registerType _SRC;
extern registerType _OCR;
extern registerType _RCD;
extern registerType _KRC;
extern registerType _PCS;
extern registerType _HWCR;
extern registerType _ICS;
extern registerType _DCR;

#endif // _BTS71040_REG_
