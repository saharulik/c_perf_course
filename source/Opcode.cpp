#include "Opcode.h"
#include <unordered_map>
#include <array>
#include "library/log.h"

const std::array<const char *, static_cast<size_t>(REG_FIELD::Max)> str_reg_arr {
    "al",
    "cl",
    "dl",
    "bl",
    "ah",
    "ch",
    "dh",
    "bh",
};

const std::array<const char *, static_cast<size_t>(REG_FIELD::Max)> str_wreg_arr {
    "ax",
    "cx",
    "dx",
    "bx",
    "sp",
    "bp",
    "si",
    "di",
};

const std::array<const char *, static_cast<size_t>(REG_FIELD::Max)> str_mem_arr {
    "bx + si",
    "bx + di",
    "bp + si",
    "bp + di",
    "si",
    "di",
    "bp",
    "bx",
};

uint16_t advance_get_2_bytes(int8_t*& buf) {
    buf += 2;
    return *((uint16_t*)(buf - 2));
}

uint8_t advance_get_byte(int8_t*& buf) {
    buf += 1;
    return *((uint8_t*)(buf - 1));
}

void get_mode_reg_rm(const char byte, MODE& mode, int8_t& reg, int8_t& rm) {
    mode = MODE(uint8_t(byte) >> 6);
    reg = (uint8_t(byte) & 0b111000) >> 3;
    rm = uint8_t(byte) & 0b111;
}

DEF_FUN_OPCODE(RM_TO_FROM_R) {
    MODE mode {};
    int8_t reg {};
    int8_t rm {};
    uint8_t opcode { advance_get_byte(buf) };
    bool isWide { bool(opcode & 0b1) }; 
    bool isRegDest { bool(opcode & 0b10) }; 
    get_mode_reg_rm(advance_get_byte(buf), mode, reg, rm);

    std::string strRm;
    switch (mode) {
        case MODE::M: {
            strRm += '[';
            if ((REG_FIELD)rm == REG_FIELD::DIRECT_ADDRESS) {
                strRm += std::to_string(advance_get_2_bytes(buf));
            }
            else {
                strRm += str_mem_arr[rm];
            }
            strRm += ']';
        }
        break;
        case MODE::M8: {
            strRm += '[';
            strRm += str_mem_arr[rm];
            auto intStr { std::to_string(advance_get_byte(buf)) }; // unique scenario
            if (intStr != "0") {
                strRm += " + ";
                strRm += intStr;
            }
            strRm += ']';
        }
        break;
        case MODE::M16: {
            strRm += '[';
            strRm += str_mem_arr[rm];
            strRm += " + ";
            strRm += std::to_string(advance_get_2_bytes(buf));
            strRm += ']';
        }
        break;
        case MODE::R: { // where can be check for not writing wide to low or high, but right now not take respons.
            if (isWide) {
                strRm = str_wreg_arr[rm];
            }
            else {
                strRm = str_reg_arr[rm];
            }
        }
        break;
        default:
        Iva::log_error("Not possible happen");
        break;
    }

    std::string strReg;
    if (isWide) {
        strReg = str_wreg_arr[reg];
    }
    else {
        strReg = str_reg_arr[reg];
    }

    std::string ready_string("mov");
    ready_string += ' ';
    if (isRegDest) {
        ready_string += strReg;
        ready_string += ", ";
        ready_string += strRm;
    }
    else {
        ready_string += strRm; 
        ready_string += ", ";
        ready_string += strReg; 
    }
    return ready_string;
}

DEF_FUN_OPCODE(IMM_TO_REG) {
    int8_t reg {};
    uint8_t opcode { advance_get_byte(buf) };
    reg = opcode & 0b111;
    bool isWide { bool(opcode & 0b1000) };

    std::string strReg;
    std::string strImm;
    if (isWide) {
        strReg = str_wreg_arr[reg];
        strImm += std::to_string(advance_get_2_bytes(buf));
    }
    else {
        strReg = str_reg_arr[reg];
        strImm += std::to_string(advance_get_byte(buf));
    }

    std::string ready_string("mov");
    ready_string += ' ';
    ready_string += strReg;
    ready_string += ", ";
    ready_string += strImm;
    return ready_string;
}

std::string opcode_pattern_mode_1(int8_t*& buf, const char& inst_str) {
    MODE mode {};
    int8_t reg {};
    int8_t rm {};
    uint8_t opcode { advance_get_byte(buf) };
    bool isWide { bool(opcode & 0b1) }; 
    bool isRegDest { bool(opcode & 0b10) }; 
    get_mode_reg_rm(advance_get_byte(buf), mode, reg, rm);

    std::string strRm;
    switch (mode) {
        case MODE::M: {
            strRm += '[';
            if ((REG_FIELD)rm == REG_FIELD::DIRECT_ADDRESS) {
                strRm += std::to_string(advance_get_2_bytes(buf));
            }
            else {
                strRm += str_mem_arr[rm];
            }
            strRm += ']';
        }
        break;
        case MODE::M8: {
            strRm += '[';
            strRm += str_mem_arr[rm];
            auto intStr { std::to_string(advance_get_byte(buf)) }; // unique scenario
            if (intStr != "0") {
                strRm += " + ";
                strRm += intStr;
            }
            strRm += ']';
        }
        break;
        case MODE::M16: {
            strRm += '[';
            strRm += str_mem_arr[rm];
            strRm += " + ";
            strRm += std::to_string(advance_get_2_bytes(buf));
            strRm += ']';
        }
        break;
        case MODE::R: { // where can be check for not writing wide to low or high, but right now not take respons.
            if (isWide) {
                strRm = str_wreg_arr[rm];
            }
            else {
                strRm = str_reg_arr[rm];
            }
        }
        break;
        default:
        Iva::log_error("Not possible happen");
        break;
    }

    std::string strReg;
    if (isWide) {
        strReg = str_wreg_arr[reg];
    }
    else {
        strReg = str_reg_arr[reg];
    }

    std::string ready_string(&inst_str);
    ready_string += ' ';
    if (isRegDest) {
        ready_string += strReg;
        ready_string += ", ";
        ready_string += strRm;
    }
    else {
        ready_string += strRm; 
        ready_string += ", ";
        ready_string += strReg; 
    }
    return ready_string;
}

std::string opcode_pattern_mode_2(int8_t*& buf, const char& inst_str) {
    MODE mode {};
    int8_t reg {};
    int8_t rm {};
    uint8_t opcode { advance_get_byte(buf) };
    bool isWide { bool(opcode & 0b1) }; 
    bool isSign { bool(opcode & 0b10) };
    get_mode_reg_rm(advance_get_byte(buf), mode, reg, rm);

    std::string strRm;

    if (mode != MODE::R)
        strRm += (isWide) ? "word " : "byte ";

    switch (mode) {
        case MODE::M: {
            strRm += '[';
            if ((REG_FIELD)rm == REG_FIELD::DIRECT_ADDRESS) {
                strRm += std::to_string(advance_get_2_bytes(buf));
            }
            else {
                strRm += str_mem_arr[rm];
            }
            strRm += ']';
        }
        break;
        case MODE::M8: {
            strRm += '[';
            strRm += str_mem_arr[rm];
            auto intStr { std::to_string(advance_get_byte(buf)) }; // unique scenario
            if (intStr != "0") {
                strRm += " + ";
                strRm += intStr;
            }
            strRm += ']';
        }
        break;
        case MODE::M16: {
            strRm += '[';
            strRm += str_mem_arr[rm];
            strRm += " + ";
            strRm += std::to_string(advance_get_2_bytes(buf));
            strRm += ']';
        }
        break;
        case MODE::R: { // where can be check for not writing wide to low or high, but right now not take respons.
            if (isWide) {
                strRm = str_wreg_arr[rm];
            }
            else {
                strRm = str_reg_arr[rm];
            }
        }
        break;
        default:
        Iva::log_error("Not possible happen");
        break;
    }

    std::string strImm;
    int16_t immediate {};
    if (isWide && !isSign) {
        immediate = advance_get_2_bytes(buf);
    }
    else {
        immediate = advance_get_byte(buf);
    }
    strImm = std::to_string(immediate);


    std::string ready_string(&inst_str);
    ready_string += ' ';
    ready_string += strRm; 
    ready_string += ", ";
    ready_string += strImm; 
    // if (isRegDest) {
    //     ready_string += strReg;
    //     ready_string += ", ";
    //     ready_string += strRm;
    // }
    // else {
    //     ready_string += strRm; 
    //     ready_string += ", ";
    //     ready_string += strReg; 
    // }
    return ready_string;
}

std::string opcode_pattern_mode_3(int8_t*& buf, const char& inst_str) {
    int8_t reg {};
    uint8_t opcode { advance_get_byte(buf) };
    reg = opcode & 0b111;
    bool isWide { bool(opcode & 0b1000) };

    std::string strReg;
    std::string strImm;
    if (isWide) {
        strReg = str_wreg_arr[reg];
        strImm += std::to_string(advance_get_2_bytes(buf));
    }
    else {
        strReg = str_reg_arr[reg];
        strImm += std::to_string(advance_get_byte(buf));
    }

    std::string ready_string(&inst_str);
    ready_string += ' ';
    ready_string += strReg;
    ready_string += ", ";
    ready_string += strImm;
    return ready_string;
}

std::string opcode_pattern_mode_4(int8_t*& buf, const char& inst_str) {
    int8_t reg {};
    uint8_t opcode { advance_get_byte(buf) };
    bool isWide { bool(opcode & 0b1) };

    std::string strReg;
    std::string strAcml;
    if (isWide) {
        strReg = str_wreg_arr[(decltype(str_wreg_arr.size()))REG_FIELD::AX];
        strAcml += std::to_string(advance_get_2_bytes(buf));
    }
    else {
        strReg = str_reg_arr[(decltype(str_wreg_arr.size()))REG_FIELD::AL];
        strAcml += std::to_string(advance_get_byte(buf));
    }

    std::string ready_string(&inst_str);
    ready_string += ' ';
    ready_string += strReg;
    ready_string += ", ";
    ready_string += strAcml;
    return ready_string;
}