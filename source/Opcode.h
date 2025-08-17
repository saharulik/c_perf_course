#pragma once

#include <cstdint>
#include <string>

enum class OPCODE : uint8_t {
  MOV_R_RM     = 0b10001000,
  MOV_IMM_RM   = 0b11000110,
  MOV_IMM_R    = 0b10110000,

  ADD_R_RM     = 0b00000000,
  ADD_IMM_RM   = 0b10000000,
  ADD_IMM_ACML = 0b00000100,

  SUB_R_RM     = 0b00101000,
  SUB_IMM_RM   = ADD_IMM_RM,
  SUB_IMM_ACML = 0b00101100,

  CMP_R_RM     = 0b00111000,
  CMP_IMM_RM   = ADD_IMM_RM,
  CMP_IMM_ACML = 0b00111100,

  MAX = 8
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
DEF_FUN_OPCODE(IMM_TO_REG);

std::string opcode_pattern_mode_1(int8_t*& buf, const char& inst_str);
std::string opcode_pattern_mode_2(int8_t*& buf, const char& inst_str);
std::string opcode_pattern_mode_3(int8_t*& buf, const char& inst_str);
std::string opcode_pattern_mode_4(int8_t*& buf, const char& inst_str);