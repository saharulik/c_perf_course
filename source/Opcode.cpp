#include "Opcode.h"
#include <cstddef>
#include <unordered_map>
#include <array>
#include <functional>
#include "library/log.h"

int16_t advance_get_2_bytes(const int8_t*& buf) {
    buf += 2;
    return *((int16_t*)(buf - 2));
}

int8_t advance_get_byte(const int8_t*& buf) {
    buf += 1;
    return *((int8_t*)(buf - 1));
}

void get_mode_reg_rm(const char byte, MODE& mode, int8_t& reg, int8_t& rm) {
    mode = MODE(uint8_t(byte) >> 6);
    reg = (uint8_t(byte) & 0b111000) >> 3;
    rm = uint8_t(byte) & 0b111;
}

ptrdiff_t opcode_pattern_mode_1_asm(const int8_t* buf, AsmCommand& com);
ptrdiff_t opcode_pattern_mode_2_asm(const int8_t* buf, AsmCommand& com);
ptrdiff_t opcode_pattern_mode_3_asm(const int8_t* buf, AsmCommand& com);
ptrdiff_t opcode_pattern_mode_4_asm(const int8_t* buf, AsmCommand& com);
ptrdiff_t opcode_pattern_one_byte_asm(const int8_t* buf, AsmCommand& com);

using opcode_func = std::function<ptrdiff_t(const int8_t* buf, AsmCommand&)>; 

std::unordered_map<OPCODE, opcode_func> opcode_func_map{
    {OPCODE::MOV_R_RM, {opcode_pattern_mode_1_asm}},
    {OPCODE::MOV_IMM_RM, {opcode_pattern_mode_2_asm}},
    {OPCODE::MOV_IMM_R, {opcode_pattern_mode_3_asm}},

    {OPCODE::ADD_R_RM, {opcode_pattern_mode_1_asm}},
    {OPCODE::ADD_IMM_RM, {opcode_pattern_mode_2_asm}},
    {OPCODE::ADD_IMM_ACML, {opcode_pattern_mode_4_asm}},

    {OPCODE::SUB_R_RM, {opcode_pattern_mode_1_asm}},
    {OPCODE::SUB_IMM_RM, {opcode_pattern_mode_2_asm}},
    {OPCODE::SUB_IMM_ACML, {opcode_pattern_mode_4_asm}},

    {OPCODE::CMP_R_RM, {opcode_pattern_mode_1_asm}},
    {OPCODE::CMP_IMM_RM, {opcode_pattern_mode_2_asm}},
    {OPCODE::CMP_IMM_ACML, {opcode_pattern_mode_4_asm}},

    {OPCODE::RET_JNE_JNZ, {opcode_pattern_one_byte_asm}},
    {OPCODE::RET_JE_JZ, {opcode_pattern_one_byte_asm}},
    {OPCODE::RET_JL_JNGE, {opcode_pattern_one_byte_asm}},
    {OPCODE::RET_JLE_JNG, {opcode_pattern_one_byte_asm}},
    {OPCODE::RET_JB_JNAE, {opcode_pattern_one_byte_asm}},
    {OPCODE::RET_JBE_JNA, {opcode_pattern_one_byte_asm}},
    {OPCODE::RET_JP_JPE, {opcode_pattern_one_byte_asm}},
    {OPCODE::RET_JO, {opcode_pattern_one_byte_asm}},
    {OPCODE::RET_JS, {opcode_pattern_one_byte_asm}},
    {OPCODE::RET_JNL_JGE, {opcode_pattern_one_byte_asm}},
    {OPCODE::RET_JNLE_JG, {opcode_pattern_one_byte_asm}},
    {OPCODE::RET_JNB_JAE, {opcode_pattern_one_byte_asm}},
    {OPCODE::RET_JNBE_JA, {opcode_pattern_one_byte_asm}},
    {OPCODE::RET_JNP_JPO, {opcode_pattern_one_byte_asm}},
    {OPCODE::RET_JNO, {opcode_pattern_one_byte_asm}},
    {OPCODE::RET_JNS, {opcode_pattern_one_byte_asm}},
    {OPCODE::RET_LOOP, {opcode_pattern_one_byte_asm}},
    {OPCODE::RET_JCXZ, {opcode_pattern_one_byte_asm}},
    {OPCODE::RET_LOOPZ_LOOPE, {opcode_pattern_one_byte_asm}},
    {OPCODE::RET_LOOPNZ_LOOPNE, {opcode_pattern_one_byte_asm}},
};

const int8_t* disassem(const int8_t* first, AsmCommand& asmCom) {
  for (int i = 0; i < 8; i += 1) {
    const auto opcode = OPCODE(((uint8_t)0xFF << i) & *first);
    if (opcode_func_map.count(opcode)) {
      asmCom.opcode = opcode;
      asmCom.size = opcode_func_map[opcode](first, asmCom);
      return (first + asmCom.size);
    }
  }
  return nullptr;
}

void Mem::proc_memory_table(const AsmCommand& com, int16_t& dest, const int16_t src) {

    switch (com.opcode) {
        case OPCODE::MOV_R_RM:
        case OPCODE::MOV_IMM_R: {
            move(dest, src);
        }
        break;
        case OPCODE::CMP_R_RM: {
            compare(dest, src);
        }
        break;
        case OPCODE::SUB_R_RM: {
            sub(dest, src);
        }
        break;
        // case OPCODE::CMP_IMM_RM
        // case OPCODE::SUB_IMM_RM:
        case OPCODE::ADD_IMM_RM: {

            switch (com.reg) {
                case REG_COM::ADD: {
                    add(dest, src);
                }
                break;
                case REG_COM::SUB: {
                    sub(dest, src);
                }
                break;
                case REG_COM::CMP: {
                    compare(dest, src);
                }
                break;
                default: {
                    Iva::log_error("Intruction was not found");
                }
            };
        }
        break;
        default: {
        }
        break;
    };
    IP += com.size;
}

ptrdiff_t opcode_pattern_mode_1_asm(const int8_t* buf, AsmCommand& com) {
    const auto beg = buf;

    MODE mode;
    int8_t reg;
    int8_t rm;

    const int8_t opcode = advance_get_byte(buf);
    const bool isWide = opcode & 0b1; 
    const bool isRegDest = opcode & 0b10;

    get_mode_reg_rm(advance_get_byte(buf), mode, reg, rm);

    int16_t data = 0;
    switch (mode) {
        case MODE::M: {
            if ((REG_FIELD)rm == REG_FIELD::DIRECT_ADDRESS) {
                data = advance_get_2_bytes(buf);
            }
        }
        break;
        case MODE::M8: {
            data = advance_get_byte(buf);
        }
        break;
        case MODE::M16: {
            data = advance_get_2_bytes(buf);
        }
        break;
        case MODE::R: {
        }
        break;
        default:
            Iva::log_error("Not possible happen");
        break;
    }

    com.mode = mode;
    com.data = data;
    com.reg = reg;
    com.rm =  rm;
    com.isWide = isWide;
    com.spec = isRegDest;

    return buf - beg;
}

ptrdiff_t opcode_pattern_mode_2_asm(const int8_t* buf, AsmCommand& com) {
    const auto beg = buf;

    MODE mode;
    int8_t reg;
    int8_t rm;

    const int8_t opcode = advance_get_byte(buf);
    const bool isWide = opcode & 0b1; 
    const bool isSign = opcode & 0b10;

    get_mode_reg_rm(advance_get_byte(buf), mode, reg, rm);

    int16_t data = 0;
    switch (mode) {
        case MODE::M: {
            if ((REG_FIELD)rm == REG_FIELD::DIRECT_ADDRESS) {
                data = advance_get_2_bytes(buf);
            }
        }
        break;
        case MODE::M8: {
            data = advance_get_byte(buf);
        }
        break;
        case MODE::M16: {
            data = advance_get_2_bytes(buf);
        }
        break;
        case MODE::R: {
        }
        break;
        default:
            Iva::log_error("Not possible happen");
        break;
    }

    const int16_t immediate = (isWide && !isSign) ? advance_get_2_bytes(buf) : advance_get_byte(buf);

    com.mode = mode;
    com.data = data;
    com.reg = reg;
    com.rm =  rm;
    com.isWide = isWide;
    com.spec = immediate;

    return buf - beg;
}

ptrdiff_t opcode_pattern_mode_3_asm(const int8_t* buf, AsmCommand& com) {
    const auto begin = buf;

    const int8_t opcode = advance_get_byte(buf);
    const int8_t reg = opcode & 0b111;
    const bool isWide = opcode & 0b1000;

    const int16_t data = (isWide) ? advance_get_2_bytes(buf) : advance_get_byte(buf);

    com.data = data;
    com.reg = reg;
    com.isWide = isWide;

    return buf - begin;
}

ptrdiff_t opcode_pattern_mode_4_asm(const int8_t* buf, AsmCommand& com) {
    const auto begin = buf;

    const int8_t opcode = advance_get_byte(buf);
    const bool isWide = opcode & 0b1;

    const int16_t data = (isWide) ? advance_get_2_bytes(buf) : advance_get_byte(buf);

    com.data = data;
    com.reg = (decltype(com.reg))REG_FIELD::AL;
    com.isWide = isWide;

    return buf - begin;
}

ptrdiff_t opcode_pattern_one_byte_asm(const int8_t* buf, AsmCommand& com) {
    const auto begin = buf;

    advance_get_byte(buf);

    com.data = advance_get_byte(buf);

    return buf - begin;
}