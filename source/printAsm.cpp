#include "Opcode.h"
#include <array>
#include <unordered_map>
#include "library/log.h"

// For instructions operating on byte 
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

// For instructions operating on wide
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

// For instrucions with memory mode 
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

// Opcode mapping instrucion strings
std::unordered_map<OPCODE, const char *> opcode_str_map{
    {OPCODE::MOV_R_RM,   {"mov"}},
    {OPCODE::MOV_IMM_RM, {"mov"}},
    {OPCODE::MOV_IMM_R,  {"mov"}},

    {OPCODE::ADD_R_RM,     {"add"}},
    {OPCODE::ADD_IMM_RM,   {"REPLACE_HERE"}},
    {OPCODE::ADD_IMM_ACML, {"add"}},

    {OPCODE::SUB_R_RM,     {"sub"}},
    {OPCODE::SUB_IMM_RM,   {"REPLACE_HERE"}},
    {OPCODE::SUB_IMM_ACML, {"sub"}},

    {OPCODE::CMP_R_RM,      {"cmp"}},
    {OPCODE::CMP_IMM_RM,   {"REPLACE_HERE"}},
    {OPCODE::CMP_IMM_ACML, {"cmp"}},

    {OPCODE::RET_JNE_JNZ, {"jnz"}},
    {OPCODE::RET_JE_JZ,   {"jz"}},
    {OPCODE::RET_JL_JNGE, {"jnge"}},
    {OPCODE::RET_JLE_JNG, {"jng"}},
    {OPCODE::RET_JB_JNAE, {"jnae"}},
    {OPCODE::RET_JBE_JNA, {"jna"}},
    {OPCODE::RET_JP_JPE,  {"jpe"}},
    {OPCODE::RET_JO,      {"jo"}},
    {OPCODE::RET_JS,      {"js"}},
    {OPCODE::RET_JNL_JGE, {"jge"}},
    {OPCODE::RET_JNLE_JG, {"jg"}},
    {OPCODE::RET_JNB_JAE, {"jae"}},
    {OPCODE::RET_JNBE_JA, {"ja"}},
    {OPCODE::RET_JNP_JPO, {"jpo"}},
    {OPCODE::RET_JNO,     {"jno"}},
    {OPCODE::RET_JNS,     {"jns"}},
    {OPCODE::RET_LOOP,    {"loop"}},
    {OPCODE::RET_JCXZ,    {"jcxz"}},

    {OPCODE::RET_LOOPZ_LOOPE,   {"loope"}},
    {OPCODE::RET_LOOPNZ_LOOPNE, {"loopne"}},
};

// Handling scenario of opcodes with mode 
std::string get_Dest_RM(const AsmCommand &com) {
  std::string dest;
  switch (com.mode) {
  case MODE::M: {
    dest += '[';
    if ((REG_FIELD)com.rm == REG_FIELD::DIRECT_ADDRESS) {
      dest += std::to_string(com.data);
    } else {
      dest += str_mem_arr[com.rm];
    }
    dest += ']';
  } break;
  case MODE::M8: {
    dest += '[';
    dest += str_mem_arr[com.rm];
    auto intStr = std::to_string(com.data); // unique scenario
    if (intStr != "0") {
      dest += " + ";
      dest += intStr;
    }
    dest += ']';
  } break;
  case MODE::M16: {
    dest += '[';
    dest += str_mem_arr[com.rm];
    dest += " + ";
    dest += std::to_string(com.data);
    dest += ']';
  } break;
  case MODE::R: {
    if (com.isWide) {
      dest = str_wreg_arr[com.rm];
    } else {
      dest = str_reg_arr[com.rm];
    }
  } break;
  default:
    Iva::log_error("Not possible happen");
    break;
  }
  return dest;
}

// Getting destination and source string of instruction
void getAsmDestSrcStrs(const AsmCommand& com, std::string& dest, std::string& src) {

  switch (com.opcode) {
  case OPCODE::ADD_R_RM:
  case OPCODE::SUB_R_RM:
  case OPCODE::CMP_R_RM:
  case OPCODE::MOV_R_RM: {
    std::string strRm = get_Dest_RM(com);

    std::string strReg;
    if (com.isWide) {
      strReg = str_wreg_arr[com.reg];
    } else {
      strReg = str_reg_arr[com.reg];
    }

    if (com.spec) {
      dest = strReg;
      src = strRm;
    } else {
      dest = strRm;
      src = strReg;
    }
  } break;
  // case OPCODE::SUB_IMM_RM:
  // case OPCODE::CMP_IMM_RM:
  case OPCODE::ADD_IMM_RM:
  case OPCODE::MOV_IMM_RM: {
    if (com.mode != MODE::R)
      dest += (com.isWide) ? "word " : "byte ";

    dest += get_Dest_RM(com);

    src = std::to_string(com.spec);
  } break;
  case OPCODE::MOV_IMM_R: {
    if (com.isWide) {
      dest = str_wreg_arr[com.reg];
    } else {
      dest = str_reg_arr[com.reg];
    }
    src = std::to_string(com.data);

  } break;
  // Accumulator is always AX for wide and AL for byte
  case OPCODE::ADD_IMM_ACML:
  case OPCODE::SUB_IMM_ACML:
  case OPCODE::CMP_IMM_ACML: {
    if (com.isWide) {
      dest = str_wreg_arr[(size_t)REG_FIELD::AX];
    } else {
      dest = str_reg_arr[(size_t)REG_FIELD::AL];
    }
    src = std::to_string(com.data);
  } break;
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
    #ifndef LABEL_MODE
    dest += '$';
    if (com.data + com.size >= 0)
      dest += '+';
    dest += std::to_string(com.data + com.size);
    #else // labels support
    dest += "label_";
    dest += std::to_string(com.spec);
    // Special case for label. Reg was marked with 2 in labels handling
    if (com.reg == 2) {
       dest += ':';
    }
    #endif
    src.clear();
  } break;
    break;
  default: {
    Iva::log_error("Unknown opcode");
  }
  };
}

// Getting operation string of instruction
const char* getInstrStr(const AsmCommand &com) {
  auto instrStr = opcode_str_map[com.opcode];
  if (com.opcode == OPCODE::ADD_IMM_RM) {
    switch (com.reg) {
    case REG_COM::ADD: {
      instrStr = "add";
    } break;
    case REG_COM::SUB: {
      instrStr = "sub";
    } break;
    case REG_COM::CMP: {
      instrStr = "cmp";
    } break;
    default: {
      Iva::log_error("Intruction was not replaced");
    }
    };
  }
  return instrStr;
}

const char* getRegStr(const REG_FIELD reg) {
  return str_wreg_arr[(int)reg];
}

// Get data in hex string
std::string getHex16bitStr(uint16_t value) {
    const char* HEXNUMS = "0123456789abcdef";
    if (value == 0) {
        return "0";
    }
    std::string hexStr;
    while (value != 0) {
      hexStr = *((0xF & value) + HEXNUMS) + hexStr;
      value >>= 4;
    }
    return hexStr;
}

std::string printCell(const char* regName, const int16_t prev, const int16_t next) {
    std::string strComs = regName;
    strComs += ':';
    strComs += "0x";
    strComs += getHex16bitStr(prev);
    strComs += "->";
    strComs += "0x";
    strComs += getHex16bitStr(next);
    return strComs;
}

std::string getMemStateStr(const MemState& memState, const std::string& dest, const Mem::FlagsState prevFlagsState, int16_t& curIPcell) {

  std::string memStr;

  // Add memory dump (before and after)
  {
    if (memState.then != memState.after) {
      memStr += ' ';
      memStr += printCell(dest.c_str(), memState.then, memState.after);
    }
  }

  // IP
  {
    memStr += ' ';
    memStr += printCell("ip", curIPcell, memState.ipcell);
  }

  // Flags
  {
    std::string strFlags;
    if (prevFlagsState.ZF != memState.flags.ZF) {

      if (prevFlagsState.ZF) {
        strFlags += "Z";
      }
      strFlags += "->";
      if (memState.flags.ZF) {
        strFlags += "Z";
      }
    }
    if (prevFlagsState.SF != memState.flags.SF) {

      if (prevFlagsState.SF) {
        strFlags += "S";
      }
      strFlags += "->";
      if (memState.flags.SF) {
        strFlags += "S";
      }
    }

    if (!strFlags.empty()) {
      memStr += " flags:";
      memStr += strFlags;
    }
  }

  return memStr;
}

std::string getRegValuesStr(const char* regName, int16_t data) {
    std::string strComs = std::format(";{:>6}", regName);
    strComs += ": 0x";
    auto hexStr = getHex16bitStr(data);
    while(4 - hexStr.size() > 0) {
      hexStr = '0' + hexStr; 
    }
    strComs += hexStr;
    strComs += " (";
    strComs += std::to_string(data);
    strComs += ")\n";
    return strComs;
}

std::string getAsmMemStr(const AsmCommand& asmComs, const MemState& memStates, const Mem::FlagsState prevFlagsState, int16_t& curIPcell) {

  std::string asmStr;

  asmStr += getInstrStr(asmComs);
  asmStr += ' ';
  std::string dest;
  std::string src;
  getAsmDestSrcStrs(asmComs, dest, src);
  if (dest.ends_with(':')) {
    asmStr.clear();
  }
  asmStr += dest;
  if (!src.empty()) {
    asmStr += ", ";
    asmStr += src;
  }

  asmStr += " ;";
  asmStr += getMemStateStr(memStates, dest, prevFlagsState, curIPcell);

  return asmStr;
}