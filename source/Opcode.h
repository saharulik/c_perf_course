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
};

// Modes for instructions
enum class MODE : int8_t {
    M   = 0b00, // Memory, with no displacement ("cmp bx, [bp]", "mov al, [bx + si]")
    M8  = 0b01, // Memory, with 8-bit displacement ("cmp bh, [bp + si + 4]")
    M16 = 0b10, // Memory, with 16-bit displacement ("mov al, [bx + si + 4999]")
    R   = 0b11, // Only registers ("mov ax, 8", "add ax, bx")
};

// Used for opcodes
// ADD_IMM_RM
// SUB_IMM_RM
// CMP_IMM_RM
// (Have same opcode codes)
// To determinate kind of operation with immediate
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
    DIRECT_ADDRESS = DH, // unique situation
    Max = BH + 1
};

// Instruction structure
struct AsmCommand {
  OPCODE  opcode;
  MODE    mode;
  int16_t data; // address, offest
  int8_t  reg; // register to write or read
  int8_t  rm; // register/memory to write or read
  bool    isWide; // is handling with wide or byte
  int16_t spec; // special cases (destination is reg or not, immediate for writing to addresses)

  int16_t size; // Size of instruction in bytes
};

// Binary file of 8086 is structured to just array of instructions
// Every instruction is started with opcode.
// Opcode determinate next instruction like mov, add, sub, cmp and etc.
// In firts byte of every instruction is going to be opcode
// Firstly by reading opcode the instrucion is determined.
// After getting instruction the specific algorithm is called to handle.
// See Opcode.cpp for handling algorithms
// Typical instruction structure:
//
//         BYTE 1               BYTE 2             BYTE 3               BYTE 4    
//    __________________  __________________  _ _ _ _ _ _ _ _ _   _ _ _ _ _ _ _ _ _
//   | 1 2 3 4 5 6 7 8 | | 1 2 3 4 5 6 7 8 | |                 | |                 |
//   | OPCODE      D W | | MOD REG   R/M   | | LOW DISP/DATA   | | HIGH DISP/DATA  |
//   ___________________ ___________________  _ _ _ _ _ _ _ _ _  _ _ _ _ _ _ _ _ _ _
//
//        BYTE 5              BYTE 6
//   _ _ _ _ _ _ _ _ _   _ _ _ _ _ _ _ _ _
//  |                 | |                 | 
//  |  LOW DATA       | | HIGH DATA       |
//   _ _ _ _ _ _ _ _ _  _ _ _ _ _ _ _ _ _
// 
// D - Destination (to register/from register)
// W - wide or byte operation
// MOD - register mode or memory
// REG - register to write/read
// R/M (register/memory) - from register/memory or to
const int8_t* disassem(const int8_t* first, AsmCommand& asmCom);

bool findJmp(const OPCODE opcode);

// This is memory table class
// Used for track memory changes in registers and memory + flags and IP
class Mem {
  std::array<int16_t, 8> registers {
    0x0, // AX
    0x0, // CX
    0x0, // DX
    0x0, // BX
    0x0, // SP
    0x0, // BP
    0x0, // SI
    0x0, // DI
  };

  public:

    // Some flags not supported because it's optional and not affect on tasks realization 
    struct FlagsState {
      bool ZF { false }; // Zero flag (if last operation leave register/memory with zero value the flag is set, except mov)
      bool SF { false }; // Signed flag (Used to check if last operation leave register/memory with 1 on last bit, except mov)
    };
    
  private:

  FlagsState flags;

  int16_t IP { 0x0 };

  public:
  
  // Used to determinate source and destination
  void get_Reg_Value(const AsmCommand& com, int16_t& src, REG_FIELD& reg) {
    if (   com.opcode == OPCODE::MOV_IMM_R
        || com.opcode == OPCODE::ADD_IMM_ACML
        || com.opcode == OPCODE::SUB_IMM_ACML
        || com.opcode == OPCODE::CMP_IMM_ACML) {
      src = com.data;
      reg = (REG_FIELD)com.reg;
    }
    else if (com.opcode == OPCODE::ADD_IMM_RM) {
        src = com.spec;
        reg = (REG_FIELD)com.rm;
    }
    else if (findJmp(com.opcode)) {
      src = com.data;
      reg = REG_FIELD::AL; // for passing destination, anyway same value for then and after
    }
    else {
        src = registers[(size_t)(REG_FIELD)com.reg];
        reg = (REG_FIELD)com.rm;
    }
  }

  int16_t& getMemRegister(const REG_FIELD reg) {
    return registers[(size_t)reg];
  }

  void setFlags(const int16_t dest) {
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

  void compare(const int16_t dest, const int16_t src) {
    setFlags(dest - src);
  }

  void jump(const int16_t src) {
    if (!getFlagsState().ZF)
      IP += src;
  }

  // Proccessing memory with instruction (dest and src needed to print memory changes)
  void proc_memory_table(const AsmCommand& com, int16_t& dest, const int16_t src);
  
};

class MemState {
public:
  int16_t then;
  int16_t after;
  Mem::FlagsState flags;
  int16_t ipcell;
};

// Get register string 
const char* getRegStr(const REG_FIELD reg);

// Used for print final register state
std::string getRegValuesStr(const char* regName, int16_t data);

// Get instruction string with memory changes
std::string getAsmMemStr(const AsmCommand& asmComs, const MemState& memStates, const Mem::FlagsState prevFlagsState, int16_t& curIPcell);