#pragma once

#include <cstdint>
#include <string>
#include <array>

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

  RET_JE_JZ   = 0b01110100,
  RET_JL_JNGE = 0b01111100,
  RET_JLE_JNG = 0b01111110,
  RET_JB_JNAE = 0b01110010,
  RET_JBE_JNA = 0b01110110,
  RET_JP_JPE  = 0b01111010,
  RET_JO      = 0b01110000,
  RET_JS      = 0b01111000,
  RET_JNE_JNZ = 0b01110101,
  RET_JNL_JGE = 0b01111101,
  RET_JNLE_JG = 0b01111111,
  RET_JNB_JAE = 0b01110011,
  RET_JNBE_JA = 0b01110111,
  RET_JNP_JPO = 0b01111011,
  RET_JNO     = 0b01110001,
  RET_JNS     = 0b01111001,
  RET_LOOP    = 0b11100010,
  RET_JCXZ    = 0b11100011,

  RET_LOOPZ_LOOPE   = 0b11100001,
  RET_LOOPNZ_LOOPNE = 0b11100000,
  MAX = 8
};

enum class OPERATION {
  MOVE,
  ADD,
  SUB,
  CMP
};

enum class MODE : int8_t {
    M   = 0b00,
    M8  = 0b01,
    M16 = 0b10,
    R   = 0b11,
};

enum REG_COM : int8_t {
    ADD = 0b000,
    SUB = 0b101,
    CMP = 0b111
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

struct AsmCommand {
  OPCODE opcode;
  MODE mode;
  int16_t data;
  int8_t reg;
  int8_t rm;
  bool isWide;
  int16_t spec;

  int16_t size;
};

struct MemState {

  struct Snapshot {
    decltype(AsmCommand::data) memcell;
    bool ZF;  
    bool SF;
    decltype(AsmCommand::data) ipcell;
  };

  Snapshot prev;
  Snapshot next;
};

const int8_t* disassem(const int8_t* first, AsmCommand& asmCom);

// get_mem_state(const AsmCommand& asmCom)

class Mem {
  std::array<int16_t, 8> registers {
    0x0, // REG_FIELD::AX
    0x0, // REG_FIELD::CX
    0x0, // REG_FIELD::DX
    0x0, // REG_FIELD::BX
    0x0, // REG_FIELD::SP
    0x0, // REG_FIELD::BP
    0x0, // REG_FIELD::SI
    0x0, // REG_FIELD::DI
  };

  public:

    // Some flags not supported because it's optional and not affect on task realization 
    struct FlagsState {
      bool ZF { false };
      bool SF { false };
    };
    
  private:

  FlagsState flags;

  int16_t IP { 0x0 };

  public:
  
  void get_Reg_Value(const AsmCommand& com, int16_t& src, REG_FIELD& reg) {
    if (com.opcode == OPCODE::MOV_IMM_R) {
      src = com.data;
      reg = (REG_FIELD)com.reg;
    }
    else if (com.opcode == OPCODE::ADD_IMM_RM) {
        src = com.spec;
        reg = (REG_FIELD)com.rm;
      }
      else {
        src = registers[(size_t)(REG_FIELD)com.reg];
        reg = (REG_FIELD)com.rm;
      }
  }

  int16_t& getMemRegister(const REG_FIELD reg) {
    return registers[(size_t)reg];
  }

  void setFlags(const int16_t &dest) {
    if (dest == 0) {
      flags.ZF = true;
    }
    else {
      flags.ZF = false;
    }

    if (dest & 0x8000) {
      flags.SF = true;
    }
    else {
      flags.SF = false;
    }
  }

  FlagsState getFlagsState() const {
    return flags;
  }

  int16_t getIP() const {
    return IP;
  }
  
  void add(int16_t& dest, const int16_t src) {
    dest += src;
    setFlags(dest);
  }

  void sub(int16_t& dest, const int16_t src) {
    dest -= src;
    setFlags(dest);
  }

  void move(int16_t& dest, const int16_t src) {
    dest = src;
  }

  void compare(const int16_t& dest, const int16_t src) {
    setFlags(dest - src);
  }

  void proc_memory_table(const AsmCommand& com, int16_t& dest, const int16_t src);
  
};

class MemState_new {
public:
  int16_t then;
  int16_t after;
  Mem::FlagsState flags;
  int16_t ipcell;
};

size_t proc_jmps(AsmCommand *list_coms, size_t size);

std::string getAsmStr(const AsmCommand& asmCom);
std::string getMemStateStr(const MemState_new& memState);

void getAsmDestSrcStrs(const AsmCommand& com, std::string& dest, std::string& src);
const char* getInstrStr(const AsmCommand& com);
const char* getRegStr(const REG_FIELD reg);
std::string printReg(const char* regName, int16_t data);

std::string getMemStateStr(const MemState_new& memState, const std::string& dest, const Mem::FlagsState prevFlagsState, int16_t& curIPcell);