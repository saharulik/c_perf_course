#include "Opcode.h"
#include <cstddef>
#include <unordered_map>
#include <array>
#include <functional>
#include "library/log.h"
#include <format>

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

#if 0
void opcode_pattern_mode_1_asm(const int8_t*& buf, AsmCommand& com);
void opcode_pattern_mode_2_asm(const int8_t*& buf, AsmCommand& com);
void opcode_pattern_mode_3_asm(const int8_t*& buf, AsmCommand& com);
void opcode_pattern_mode_4_asm(const int8_t*& buf, AsmCommand& com);
void opcode_pattern_one_byte_asm(const int8_t*& buf, AsmCommand& com);

#endif

ptrdiff_t opcode_pattern_mode_1_asm(const int8_t* buf, AsmCommand& com);
ptrdiff_t opcode_pattern_mode_2_asm(const int8_t* buf, AsmCommand& com);
ptrdiff_t opcode_pattern_mode_3_asm(const int8_t* buf, AsmCommand& com);
ptrdiff_t opcode_pattern_mode_4_asm(const int8_t* buf, AsmCommand& com);
ptrdiff_t opcode_pattern_one_byte_asm(const int8_t* buf, AsmCommand& com);

struct opcode_mapping {
    std::function<ptrdiff_t(const int8_t* buf, AsmCommand&)> func{};
    const char* opcode_name = nullptr; 
};

std::unordered_map<OPCODE, opcode_mapping> opcode_map {
    {OPCODE::MOV_R_RM, {opcode_pattern_mode_1_asm, "mov"}},
    {OPCODE::MOV_IMM_RM, {opcode_pattern_mode_2_asm, "mov"}},
    {OPCODE::MOV_IMM_R, {opcode_pattern_mode_3_asm, "mov"}},

    {OPCODE::ADD_R_RM, {opcode_pattern_mode_1_asm, "add"}},
    {OPCODE::ADD_IMM_RM, {opcode_pattern_mode_2_asm, "REPLACE_HERE"}},
    {OPCODE::ADD_IMM_ACML, {opcode_pattern_mode_4_asm, "add"}},

    {OPCODE::SUB_R_RM, {opcode_pattern_mode_1_asm, "sub"}},
    {OPCODE::SUB_IMM_RM, {opcode_pattern_mode_2_asm, "REPLACE_HERE"}},
    {OPCODE::SUB_IMM_ACML, {opcode_pattern_mode_4_asm, "sub"}},

    {OPCODE::CMP_R_RM, {opcode_pattern_mode_1_asm, "cmp"}},
    {OPCODE::CMP_IMM_RM, {opcode_pattern_mode_2_asm, "REPLACE_HERE"}},
    {OPCODE::CMP_IMM_ACML, {opcode_pattern_mode_4_asm, "cmp"}},

    {OPCODE::RET_JNE_JNZ, {opcode_pattern_one_byte_asm, "jnz"}},
    {OPCODE::RET_JE_JZ, {opcode_pattern_one_byte_asm, "jz"}},
    {OPCODE::RET_JL_JNGE, {opcode_pattern_one_byte_asm, "jnge"}},
    {OPCODE::RET_JLE_JNG, {opcode_pattern_one_byte_asm, "jng"}},
    {OPCODE::RET_JB_JNAE, {opcode_pattern_one_byte_asm, "jnae"}},
    {OPCODE::RET_JBE_JNA, {opcode_pattern_one_byte_asm, "jna"}},
    {OPCODE::RET_JP_JPE, {opcode_pattern_one_byte_asm, "jpe"}},
    {OPCODE::RET_JO, {opcode_pattern_one_byte_asm, "jo"}},
    {OPCODE::RET_JS, {opcode_pattern_one_byte_asm, "js"}},
    {OPCODE::RET_JNL_JGE, {opcode_pattern_one_byte_asm, "jge"}},
    {OPCODE::RET_JNLE_JG, {opcode_pattern_one_byte_asm, "jg"}},
    {OPCODE::RET_JNB_JAE, {opcode_pattern_one_byte_asm, "jae"}},
    {OPCODE::RET_JNBE_JA, {opcode_pattern_one_byte_asm, "ja"}},
    {OPCODE::RET_JNP_JPO, {opcode_pattern_one_byte_asm, "jpo"}},
    {OPCODE::RET_JNO, {opcode_pattern_one_byte_asm, "jno"}},
    {OPCODE::RET_JNS, {opcode_pattern_one_byte_asm, "jns"}},
    {OPCODE::RET_LOOP, {opcode_pattern_one_byte_asm, "loop"}},
    {OPCODE::RET_JCXZ, {opcode_pattern_one_byte_asm, "jcxz"}},
    {OPCODE::RET_LOOPZ_LOOPE, {opcode_pattern_one_byte_asm, "loope"}},
    {OPCODE::RET_LOOPNZ_LOOPNE, {opcode_pattern_one_byte_asm, "loopne"}},
};

void Disassembler::disassem(const int8_t* beg, const int8_t* const end) {
  while (beg != end) {
    for (int i = 0; i < 8; i += 1) {
      const auto opcode = OPCODE(((uint8_t)0xFF << i) & *beg);
      if (opcode_map.count(opcode)) {
        AsmCommand asm_com;
        asm_com.opcode = opcode;
        const auto bytes = opcode_map[opcode].func(beg, asm_com);
        beg += bytes;
        list_ip.push_back(int16_t(bytes));
        list_coms.push_back(asm_com);
        break;
      }
    }
    beg += 1;
  }
}

const int8_t* disassem(const int8_t* first, AsmCommand& asmCom) {
  for (int i = 0; i < 8; i += 1) {
    const auto opcode = OPCODE(((uint8_t)0xFF << i) & *first);
    if (opcode_map.count(opcode)) {
      asmCom.opcode = opcode;
      return (first + opcode_map[opcode].func(first, asmCom));
    }
  }
  return nullptr;
}

void Disassembler::proc_memory_table() {

  for (decltype(list_coms.size()) i = 0; i < list_coms.size(); i += 1) {
    auto&& com = list_coms[i];
    MemState mem;
    decltype(AsmCommand::data)* dest;
    decltype(AsmCommand::data)  src;

    if (com.opcode == OPCODE::MOV_IMM_R) {
        dest = &memory[(REG_FIELD)com.reg];
        src  = com.data;
    }
    else if (com.opcode == OPCODE::ADD_IMM_RM) {
        dest = &memory[(REG_FIELD)com.rm];
        src  = com.spec; 
    }
    else {
        dest = &memory[(REG_FIELD)com.rm];
        src  = memory[(REG_FIELD)com.reg];
    }

    mem.prev.memcell = *dest;
    mem.prev.ZF = ZF;
    mem.prev.SF = SF;
    mem.prev.ipcell = IP;

    OPERATION oper;
    switch (com.opcode) {
        case OPCODE::MOV_R_RM:
        case OPCODE::MOV_IMM_R: {
            oper = OPERATION::MOVE;
        }
        break;
        case OPCODE::CMP_R_RM: {
            oper = OPERATION::CMP;
        }
        break;
        case OPCODE::SUB_R_RM: {
            oper = OPERATION::SUB;
        }
        break;
        // case OPCODE::SUB_IMM_RM:
        case OPCODE::ADD_IMM_RM: {

            switch (com.reg) {
                case REG_COM::ADD: {
                    oper = OPERATION::ADD;
                }
                break;
                case REG_COM::SUB: {
                    oper = OPERATION::SUB;
                }
                break;
                case REG_COM::CMP: {
                    oper = OPERATION::CMP;
                }
                break;
                default: {
                    Iva::log_error("Intruction was not replaced");
                }
            };
        }
        break;
        default: {
            Iva::log_error("Unknown opcode");
        }
    };
        

    if (oper == OPERATION::MOVE) {
        mem.next.memcell = src;
    }
    else {
        if (oper == OPERATION::SUB) {
            mem.next.memcell = mem.prev.memcell - src;
        }
        else if (oper == OPERATION::ADD) {
            mem.next.memcell = mem.prev.memcell + src;
        }
        else if (oper == OPERATION::CMP) {
            mem.next.memcell = mem.prev.memcell - src;
        }

        if (mem.next.memcell == 0) {
            ZF = true;
        }
        else {
            ZF = false;
        }

        if (mem.next.memcell & 0x8000) {
            SF = true;
        }
        else {
            SF = false;
        }

        if (oper == OPERATION::CMP) {
            mem.next.memcell = mem.prev.memcell;
        }
    }
    IP = list_ip[i];

    *dest = mem.next.memcell; 
    mem.next.ZF = ZF;
    mem.next.SF = SF;
    mem.next.ipcell = IP;

    list_mem.push_back(mem);
  }
}

#if 0
void proc_memory_table(std::vector ) {

  for (decltype(list_coms.size()) i = 0; i < list_coms.size(); i += 1) {
    auto&& com = list_coms[i];
    MemState mem;
    decltype(AsmCommand::data)* dest;
    decltype(AsmCommand::data)  src;

    if (com.opcode == OPCODE::MOV_IMM_R) {
        dest = &memory[(REG_FIELD)com.reg];
        src  = com.data;
    }
    else if (com.opcode == OPCODE::ADD_IMM_RM) {
        dest = &memory[(REG_FIELD)com.rm];
        src  = com.spec; 
    }
    else {
        dest = &memory[(REG_FIELD)com.rm];
        src  = memory[(REG_FIELD)com.reg];
    }

    mem.prev.memcell = *dest;
    mem.prev.ZF = ZF;
    mem.prev.SF = SF;
    mem.prev.ipcell = IP;

    OPERATION oper;
    switch (com.opcode) {
        case OPCODE::MOV_R_RM:
        case OPCODE::MOV_IMM_R: {
            oper = OPERATION::MOVE;
        }
        break;
        case OPCODE::CMP_R_RM: {
            oper = OPERATION::CMP;
        }
        break;
        case OPCODE::SUB_R_RM: {
            oper = OPERATION::SUB;
        }
        break;
        // case OPCODE::SUB_IMM_RM:
        case OPCODE::ADD_IMM_RM: {

            switch (com.reg) {
                case REG_COM::ADD: {
                    oper = OPERATION::ADD;
                }
                break;
                case REG_COM::SUB: {
                    oper = OPERATION::SUB;
                }
                break;
                case REG_COM::CMP: {
                    oper = OPERATION::CMP;
                }
                break;
                default: {
                    Iva::log_error("Intruction was not replaced");
                }
            };
        }
        break;
        default: {
            Iva::log_error("Unknown opcode");
        }
    };
        

    if (oper == OPERATION::MOVE) {
        mem.next.memcell = src;
    }
    else {
        if (oper == OPERATION::SUB) {
            mem.next.memcell = mem.prev.memcell - src;
        }
        else if (oper == OPERATION::ADD) {
            mem.next.memcell = mem.prev.memcell + src;
        }
        else if (oper == OPERATION::CMP) {
            mem.next.memcell = mem.prev.memcell - src;
        }

        if (mem.next.memcell == 0) {
            ZF = true;
        }
        else {
            ZF = false;
        }

        if (mem.next.memcell & 0x8000) {
            SF = true;
        }
        else {
            SF = false;
        }

        if (oper == OPERATION::CMP) {
            mem.next.memcell = mem.prev.memcell;
        }
    }
    IP = list_ip[i];

    *dest = mem.next.memcell; 
    mem.next.ZF = ZF;
    mem.next.SF = SF;
    mem.next.ipcell = IP;

    list_mem.push_back(mem);
  }
}
#endif

void Disassembler::preprocess() {
    for (decltype(list_coms.size()) i{0}; i < list_coms.size(); i += 1) {
        switch (list_coms[i].opcode) {
            case OPCODE::RET_JNE_JNZ:
            case OPCODE::RET_JE_JZ:
            case OPCODE::RET_JL_JNGE:
            case OPCODE::RET_JLE_JNG:
            case OPCODE::RET_JB_JNAE:
            case OPCODE::RET_JBE_JNA:
            case OPCODE::RET_JP_JPE:
            case OPCODE::RET_JO:
            case OPCODE::RET_JS:
            case OPCODE::RET_JNL_JGE:
            case OPCODE::RET_JNLE_JG:
            case OPCODE::RET_JNB_JAE:
            case OPCODE::RET_JNBE_JA:
            case OPCODE::RET_JNP_JPO:
            case OPCODE::RET_JNO:
            case OPCODE::RET_JNS:
            case OPCODE::RET_LOOP:
            case OPCODE::RET_JCXZ:
            case OPCODE::RET_LOOPZ_LOOPE:
            case OPCODE::RET_LOOPNZ_LOOPNE: {
                auto labelInd { i + (list_coms[i].data / 2) };
                postIns.insert(labelInd);
                list_coms[i].spec = labelInd;
            }
            default: {
                Iva::log_error("There should not be another opcodes, except jmps");
            }
        };
    }
}

std::string getHex16bitStr(uint16_t value) {
    if (value == 0) {
        return "0";
    }
    std::string hexStr;
    while (value) {
        hexStr = std::format("{:x}", (0xF & value)) + hexStr;
        value >>= 4;
    }
    return hexStr;
}

std::string printCell(const std::string& regName, decltype(AsmCommand::data) prev, decltype(AsmCommand::data) next) {
    std::string strComs = regName;
    strComs += ':';
    strComs += "0x";
    strComs += getHex16bitStr(prev);
    strComs += "->";
    strComs += "0x";
    strComs += getHex16bitStr(next);
    return strComs;
}

std::string printReg(const std::string& regName, decltype(AsmCommand::data) data) {
    std::string strComs = std::format(";{:>6}", regName);
    strComs += ": 0x";
    strComs += getHex16bitStr(data);
    strComs += " (";
    strComs += std::to_string(data);
    strComs += ")\n";
    return strComs;
}

std::string Disassembler::getAsmCode() {

    std::string strComs = "bits 16\n";
    strComs.reserve(list_coms.size());
    for (decltype(list_coms.size()) i = 0; i < list_coms.size(); i += 1) {

        if (/*labelIter != postIns.cend() && */ postIns.contains(i - 1)) {
            strComs += "label_";
            strComs += std::to_string(i - 1);
            strComs += ':';
            strComs += '\n';
            // ++labelIter;
        }

        auto& com = list_coms[i];
        std::string ready_string { opcode_map[com.opcode].opcode_name };
        std::string dest;
        switch (com.opcode) {
            case OPCODE::ADD_R_RM:     
            case OPCODE::SUB_R_RM:     
            case OPCODE::CMP_R_RM:     
            case OPCODE::MOV_R_RM: {
                std::string strRm;
                switch (com.mode) {
                    case MODE::M: {
                        strRm += '[';
                        if ((REG_FIELD)com.rm == REG_FIELD::DIRECT_ADDRESS) {
                            strRm += std::to_string(com.data);
                        }
                        else {
                            strRm += str_mem_arr[com.rm];
                        }
                        strRm += ']';
                    }
                    break;
                    case MODE::M8: {
                        strRm += '[';
                        strRm += str_mem_arr[com.rm];
                        auto intStr { std::to_string(com.data) };
                        if (intStr != "0") {
                            strRm += " + ";
                            strRm += intStr;
                        }
                        strRm += ']';
                    }
                    break;
                    case MODE::M16: {
                        strRm += '[';
                        strRm += str_mem_arr[com.rm];
                        strRm += " + ";
                        strRm += std::to_string(com.data);
                        strRm += ']';
                    }
                    break;
                    case MODE::R: { // where can be check for not writing wide to low or high, but right now not take respons.
                        if (com.isWide) {
                            strRm = str_wreg_arr[com.rm];
                        }
                        else {
                            strRm = str_reg_arr[com.rm];
                        }
                    }
                    break;
                    default:
                    Iva::log_error("Not possible happen");
                    break;
                }

                std::string strReg;
                if (com.isWide) {
                    strReg = str_wreg_arr[com.reg];
                }
                else {
                    strReg = str_reg_arr[com.reg];
                }

                ready_string += ' ';
                std::string src;
                if (com.spec) {
                    dest = strReg;
                    src  = strRm;
                }
                else {
                    dest = strRm;
                    src  = strReg;
                }

                ready_string += dest; 
                ready_string += ", ";
                ready_string += src; 

            }
            break;
            // case OPCODE::SUB_IMM_RM:   
            // case OPCODE::CMP_IMM_RM:
            case OPCODE::MOV_IMM_RM:   
            case OPCODE::ADD_IMM_RM: {
                // std::string dest;
                if (com.mode != MODE::R)
                    dest += (com.isWide) ? "word " : "byte ";

                switch (com.mode) {
                    case MODE::M: {
                        dest += '[';
                        if ((REG_FIELD)com.rm == REG_FIELD::DIRECT_ADDRESS) {
                            dest += std::to_string(com.data);
                        }
                        else {
                            dest += str_mem_arr[com.rm];
                        }
                        dest += ']';
                    }
                    break;
                    case MODE::M8: {
                        dest += '[';
                        dest += str_mem_arr[com.rm];
                        auto intStr { std::to_string(com.data) }; // unique scenario
                        if (intStr != "0") {
                            dest += " + ";
                            dest += intStr;
                        }
                        dest += ']';
                    }
                    break;
                    case MODE::M16: {
                        dest += '[';
                        dest += str_mem_arr[com.rm];
                        dest += " + ";
                        dest += std::to_string(com.data);
                        dest += ']';
                    }
                    break;
                    case MODE::R: { // where can be check for not writing wide to low or high, but right now not take respons.
                        if (com.isWide) {
                            dest = str_wreg_arr[com.rm];
                        }
                        else {
                            dest = str_reg_arr[com.rm];
                        }
                    }
                    break;
                    default:
                    Iva::log_error("Not possible happen");
                    break;
                }

                std::string strImm;
                strImm = std::to_string(com.spec);

                if (com.opcode == OPCODE::ADD_IMM_RM) {
                    switch (com.reg) {
                        case REG_COM::ADD: {
                            ready_string = "add";
                        }
                        break;
                        case REG_COM::SUB: {
                            ready_string = "sub";
                        }
                        break;
                        case REG_COM::CMP: {
                            ready_string = "cmp";
                        }
                        break;
                        default: {
                            Iva::log_error("Intruction was not replaced");
                        }
                    };
                }
                ready_string += ' ';
                ready_string += dest; 
                ready_string += ", ";
                ready_string += strImm; 
            } 
            break;
            case OPCODE::MOV_IMM_R: {
                if (com.isWide) {
                    dest = str_wreg_arr[com.reg];
                }
                else {
                    dest = str_reg_arr[com.reg];
                }
                std::string strImm { std::to_string(com.data) };
                
                ready_string += ' ';
                ready_string += dest;
                ready_string += ", ";
                ready_string += strImm;
            }
            break;
            case OPCODE::ADD_IMM_ACML: 
            case OPCODE::SUB_IMM_ACML: 
            case OPCODE::CMP_IMM_ACML: {
                std::string strReg;
                if (com.isWide) {
                    strReg = str_wreg_arr[(decltype(str_wreg_arr.size()))REG_FIELD::AX];
                }
                else {
                    strReg = str_reg_arr[(decltype(str_wreg_arr.size()))REG_FIELD::AL];
                }
                std::string strAcml { std::to_string(com.data) };

                ready_string += ' ';
                ready_string += strReg;
                ready_string += ", ";
                ready_string += strAcml;
            }
            break;
            case OPCODE::RET_JNE_JNZ:
            case OPCODE::RET_JE_JZ:
            case OPCODE::RET_JL_JNGE:
            case OPCODE::RET_JLE_JNG:
            case OPCODE::RET_JB_JNAE:
            case OPCODE::RET_JBE_JNA:
            case OPCODE::RET_JP_JPE:
            case OPCODE::RET_JO:
            case OPCODE::RET_JS:
            case OPCODE::RET_JNL_JGE:
            case OPCODE::RET_JNLE_JG:
            case OPCODE::RET_JNB_JAE:
            case OPCODE::RET_JNBE_JA:
            case OPCODE::RET_JNP_JPO:
            case OPCODE::RET_JNO:
            case OPCODE::RET_JNS:
            case OPCODE::RET_LOOP:
            case OPCODE::RET_JCXZ:
            case OPCODE::RET_LOOPZ_LOOPE:
            case OPCODE::RET_LOOPNZ_LOOPNE: {
                ready_string += ' ';
                ready_string += "label_";
                ready_string += std::to_string(com.spec);
            }
            break;
            break;
            default: {
                Iva::log_error("Unknown opcode");
            }
        };
        strComs += ready_string;

        strComs += " ;";
        // Add memory dump
        {
            if (list_mem[i].prev.memcell != list_mem[i].next.memcell) {
                strComs += " ";
                strComs += printCell(dest, list_mem[i].prev.memcell, list_mem[i].next.memcell);
            }
        }

        // Flags
        {
            std::string strFlags;
            if (list_mem[i].prev.ZF != list_mem[i].next.ZF) {

                if (list_mem[i].prev.ZF) {
                    strFlags += "Z";
                }
                strFlags += "->";
                if (list_mem[i].next.ZF) {
                    strFlags += "Z";
                } 
            }
            if (list_mem[i].prev.SF != list_mem[i].next.SF) {

                if (list_mem[i].prev.SF) {
                    strFlags += "S";
                }
                strFlags += "->";
                if (list_mem[i].next.SF) {
                    strFlags += "S";
                }
            }

            if (!strFlags.empty()) {
                strComs += " flags:";
                strComs += strFlags;
            }
        }

        // IP
        {
            strComs = printCell("ip", list_mem[i].prev.ipcell, list_mem[i].next.ipcell);
        }

        strComs += '\n';
    }

    strComs += "\n; Final registers:\n"; // TODO Complete formatting for final registers
    for (decltype(memory.size()) i {0}; i < memory.size(); i += 1) { // Rethink iteration, really stupid
        auto data { memory[(REG_FIELD)i] };
        if (data) {
            strComs += printReg(str_wreg_arr[i], data);
        }
    }
    printReg("IP", IP);


    std::string flagsStr;
    if (ZF) {
        flagsStr += 'Z';
    }
    else if (SF) {
        flagsStr += 'S';
    }
    if (!flagsStr.empty()) {
        strComs += "; flags: ";
        strComs += flagsStr;
    }

    return strComs;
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

#if 0

void opcode_pattern_mode_1_asm(const int8_t*& buf, AsmCommand& com) {
    MODE mode {};
    int8_t reg {};
    int8_t rm {};
    int8_t opcode { advance_get_byte(buf) };
    bool isWide { bool(opcode & 0b1) }; 
    bool isRegDest { bool(opcode & 0b10) }; 
    get_mode_reg_rm(advance_get_byte(buf), mode, reg, rm);

    int16_t data{0};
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
            data= advance_get_2_bytes(buf);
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
}

void opcode_pattern_mode_2_asm(const int8_t*& buf, AsmCommand& com) {
    MODE mode {};
    int8_t reg {};
    int8_t rm {};
    int8_t opcode { advance_get_byte(buf) };
    bool isWide { bool(opcode & 0b1) }; 
    bool isSign { bool(opcode & 0b10) };
    get_mode_reg_rm(advance_get_byte(buf), mode, reg, rm);

    int16_t data{0};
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

    int16_t immediate {};
    if (isWide && !isSign) {
        immediate = advance_get_2_bytes(buf);
    }
    else {
        immediate = advance_get_byte(buf);
    }

    com.mode = mode;
    com.data = data;
    com.reg = reg;
    com.rm =  rm;
    com.isWide = isWide;
    com.spec = immediate;
}

void opcode_pattern_mode_3_asm(const int8_t*& buf, AsmCommand& com) {
    int8_t reg {};
    int8_t opcode { advance_get_byte(buf) };
    reg = opcode & 0b111;
    bool isWide { bool(opcode & 0b1000) };

    int16_t data{0};
    if (isWide) {
        data = advance_get_2_bytes(buf);
    }
    else {
        data = advance_get_byte(buf);
    }

    com.data = data;
    com.reg = reg;
    com.isWide = isWide;
}
void opcode_pattern_mode_4_asm(const int8_t*& buf, AsmCommand& com) {
    int8_t opcode { advance_get_byte(buf) };
    bool isWide { bool(opcode & 0b1) };

    int16_t data{0};
    if (isWide) {
        data = advance_get_2_bytes(buf);
    }
    else {
        data = advance_get_byte(buf);
    }

    com.data = data;
    com.reg = (decltype(com.reg))REG_FIELD::AL;
    com.isWide = isWide;
}
void opcode_pattern_one_byte_asm(const int8_t*& buf, AsmCommand& com) {
    advance_get_byte(buf);

    com.data = advance_get_byte(buf);
}

#endif