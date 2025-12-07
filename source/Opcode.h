#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <unordered_set>
#include <unordered_map>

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
  std::unordered_map<REG_FIELD, decltype(AsmCommand::data)> registers {
    { REG_FIELD::AX, { 0x0 } },
    { REG_FIELD::CX, { 0x0 } },
    { REG_FIELD::DX, { 0x0 } },
    { REG_FIELD::BX, { 0x0 } },
    { REG_FIELD::SP, { 0x0 } },
    { REG_FIELD::BP, { 0x0 } },
    { REG_FIELD::SI, { 0x0 } },
    { REG_FIELD::DI, { 0x0 } },
  };

  bool ZF { false };
  bool SF { false };
  decltype(AsmCommand::data) IP { 0x0 };



  int16_t getMemCell(const AsmCommand& com, int16_t& src) {
      if (com.opcode == OPCODE::MOV_IMM_R) {
          dest = &registers[(REG_FIELD)com.reg];
          src = com.data;
      }
      else if (com.opcode == OPCODE::ADD_IMM_RM) {
          dest = &registers[(REG_FIELD)com.rm];
          return com.spec; 
      }
      else {
          dest = &registers[(REG_FIELD)com.rm];
          return registers[(REG_FIELD)com.reg];
      }
  }
};

struct Disassembler {
  std::vector<AsmCommand> list_coms;
  std::vector<MemState> list_mem;
  std::vector<int16_t> list_ip;
  std::unordered_set<decltype(list_coms.size())> postIns;

  std::unordered_map<REG_FIELD, int16_t> memory {
    { REG_FIELD::AX, { 0x0 } },
    { REG_FIELD::CX, { 0x0 } },
    { REG_FIELD::DX, { 0x0 } },
    { REG_FIELD::BX, { 0x0 } },
    { REG_FIELD::SP, { 0x0 } },
    { REG_FIELD::BP, { 0x0 } },
    { REG_FIELD::SI, { 0x0 } },
    { REG_FIELD::DI, { 0x0 } },
  };
  bool ZF { false };
  bool SF { false };
  decltype(AsmCommand::data) IP { 0x0 };

  void disassem(const int8_t* beg, const int8_t* const end);
  void proc_memory_table();
  void preprocess();
  std::string getAsmCode();
};