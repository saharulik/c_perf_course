#pragma once

#include <cstdint>
#include <string>

enum class OPCODE : uint8_t {
  RM_TO_FROM_R = 0b10001000,
  RR           = 0b11111111,
  MAX = RR
};

enum class MODE : int8_t {
    M   = 0b00,
    M8  = 0b01,
    M16 = 0b10,
    R   = 0b11,
};

enum class REG_FIELD : int8_t {
    AL = 0b000,
    CL = 0b001,
    DL = 0b010,
    BL = 0b011,
    AH = 0b100,
    CH = 0b101,
    DH = 0b110,
    BH = 0b111,
    AX = AL,
    CX = CL,
    DX = DL,
    BX = BL,
    SP = AH,
    BP = CH,
    SI = DH,
    DI = BH,
    BX_SI = AL,
    BX_DI = CL,
    BP_SI = DL,
    BP_DI = BL,
    _SI = AH,
    _DI = CH,
    DIRECT_ADDRESS = DH, // unique situation
    _BP = DIRECT_ADDRESS,
    _BX = BH,
    Max = _BX + 1
};

#define DEF_FUN_OPCODE(opcode_name) std::string get##opcode_name (int8_t*& buf)

DEF_FUN_OPCODE(RM_TO_FROM_R);