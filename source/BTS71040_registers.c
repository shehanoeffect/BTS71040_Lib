/******************************************************************************
 * @file        BTS71040_registers.c
 * @brief       Device Register Definitions file
 * @author      Shehan Sooriyaarachchi
 * @date        07-Oct-2024
 * @version     V1.0

 ******************************************************************************/

#include "BTS71040_registers.h"

// ********************************** Diagnosis Registers *****************************************
registerType _WRNDIAG = {
#if DEBUG == 1
    .regName = "_WARNING DIAGNOSIS_(read only)",
#endif
    .reg_index = WRNDIAG,
    .regType = diagnos,
    .read_cmd = 0b00000001,
    .read_response = 0b01000000,
    .SWR_bit = 0 // N/A
};

registerType _STDDIAG = {
#if DEBUG == 1
    .regName = "_STANDARD DIAGNOSIS_(read only)",
#endif
    .reg_index = STDDIAG,
    .regType = diagnos,
    .read_cmd = 0b00000010,
    .read_response = 0b00000000,
    .SWR_bit = 0 // N/A
};

registerType _ERRDIAG = {
#if DEBUG == 1
    .regName = "_ERROR DIAGNOSIS_(read only)",
#endif
    .reg_index = ERRDIAG,
    .regType = diagnos,
    .read_cmd = 0b00000011,
    .read_response = 0b01000000,
    .SWR_bit = 0 // N/A
};

// ********************************** Configuration Registers *********************************
registerType _OUT = {
#if DEBUG == 1
    .regName = "_OUTPUT CONFIGURATION_",
#endif
    .reg_index = OUT,
    .regType = configure,
    .write_cmd = 0b10000000, // last 4 bits = OUT.OUTn
    .read_cmd = 0b00000000,
    .read_response = 0b10000000,
    .SWR_bit = 0};

registerType _RCS = {
#if DEBUG == 1
    .regName = "_RESTART COUNTER STATUS (read only)_",
#endif
    .reg_index = RCS,
    .regType = configure,
    .read_cmd = 0b00001000,
    .read_response = 0b10000000 // last 3 bits = RCS.RCSn
};

registerType _SRC = {
#if DEBUG == 1
    .regName = "_SLEW RATE CONTROL REGISTER (read only)_",
#endif
    .reg_index = SRC,
    .regType = configure,
    .read_cmd = 0b00001001,
    .read_response = 0b10010000 // last 4 bits = SRC.SRCn
};

registerType _OCR = {
#if DEBUG == 1
    .regName = "_OVER CURRENT THRESHOLD CONFIGURATION_",
#endif
    .reg_index = OCR,
    .regType = configure,
    .write_cmd = 0b11000000, // last 4 bits = OCR.OCTn
    .read_cmd = 0b00000100,
    .read_response = 0b11000000, // last 4 bits = OCR.OCTn
    .SWR_bit = 0};

registerType _RCD = {
#if DEBUG == 1
    .regName = "_RESTART COUNTER DISABLE_",
#endif
    .reg_index = RCD,
    .regType = configure,
    .write_cmd = 0b11000000, // last 4 bits = OCR.OCTn
    .read_cmd = 0b00000100,
    .read_response = 0b11000000, // last 4 bits = OCR.OCTn
    .SWR_bit = 1};

registerType _KRC = {
#if DEBUG == 1
    .regName = "_KILIS RANGE CONTROL_",
#endif
    .reg_index = KRC,
    .regType = configure,
    .write_cmd = 0b11010000, // last 4 bits = KRC.KRCn
    .read_cmd = 0b00000101,
    .read_response = 0b11010000, // last 4 bits = KRC.KRCn
    .SWR_bit = 0};

registerType _PCS = {
#if DEBUG == 1
    .regName = "_PARALLEL CHANNEL AND SLEW CONTROL_",
#endif
    .reg_index = PCS,
    .regType = configure,
    .write_cmd = 0b11010000, // last 4 bits = PCS.PCSn
    .read_cmd = 0b00001101,
    .read_response = 0b11010000, // last 4 bits = PCS.PCSn
    .SWR_bit = 1};

registerType _HWCR = {
#if DEBUG == 1
    .regName = "_HARDWARE CONFIGURATION REGISTER_",
#endif
    .reg_index = HWCR,
    .regType = configure,
    .write_cmd = 0b11100000, // last 3 bits = HWCR.COL , HWCR.RST, HWCR.CLC
    .read_cmd = 0b00000110,
    .read_response = 0b11100000, // last 3 bits = HWCR.COL, HWCR.SLP, 0
    .SWR_bit = 0};

registerType _ICS = {
#if DEBUG == 1
    .regName = "_INPUT STATUS AND CHECKSUM INPUT_",
#endif
    .reg_index = ICS,
    .regType = configure,
    .write_cmd = 0b11100000, // last 4 bits = ICS.ICSn
    .read_cmd = 0b00001110,
    .read_response = 0b11100000, // last 4 bits = KRC.KRCn
    .SWR_bit = 1};

registerType _DCR = {
#if DEBUG == 1
    .regName = "_DIAGNOSTIC CONFIGURATION AND SWAP BIT_",
#endif
    .reg_index = DCR,
    .regType = configure,
    .write_cmd = 0b11110000, // last 4th bit = DCR.SWR , last 3 bits = DCR.MUX // Now the swr bit is set
    .read_cmd = 0b00000111,
    .read_response = 0b11110000, // last 4th bit = DCR.SWR , last 3 bits = DCR.MUX
    .SWR_bit = 0};
