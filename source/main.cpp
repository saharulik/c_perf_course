#include <iostream>
#include <set>
#include "Opcode.h"
#include <io.h>
#include <vector>

bool findJmp(const AsmCommand &com) {
  switch (com.opcode) {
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
    return true;
  }
  };
  return false;
}

std::string getAsmMemStr(const AsmCommand& asmComs, const MemState_new& memStates, const Mem::FlagsState prevFlagsState, int16_t& curIPcell) {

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

int main() {

  std::vector<int8_t> file_buffer;

  if (!_isatty(_fileno(stdin))) { // only possible way to check empty stdin on windows?
    std::cin.seekg(0, std::ios_base::end);
    file_buffer.resize(std::cin.tellg());
    std::cin.seekg(0);
    std::cin.read((char *)file_buffer.data(), file_buffer.size());
  }

  // view in binary
  #if 0 // TODO(IS) think about refactor for debug info
  {
    std::for_each(file_buffer.cbegin(), file_buffer.cend(), [](const auto& bt) {
      std::clog << std::bitset<8>(bt) << std::endl;
    });
  }
  #endif

  {
    std::vector<AsmCommand> asmComs;
    asmComs.reserve(file_buffer.size());
    for (const auto* iter = file_buffer.data(); iter != file_buffer.data() + file_buffer.size();) {
      AsmCommand asmCom;
      iter = disassem(iter, asmCom);
      asmComs.push_back(asmCom);
    }

    // Process jmps
    {
      std::set<size_t> asmLabels;
      for (size_t i = 0; i < asmComs.size(); i += 1) {
        const auto isJmp = findJmp(asmComs[i]);
        if (isJmp) {
          auto index = i + (asmComs[i].data / 2) /* + 1 because 'data' can be negative */;
          index = (index == size_t(-1)) ? 0 : index; 
          asmComs[i].spec = index;
          asmLabels.insert(index);
        }
      }
      size_t i = 0;
      for (const auto& label : asmLabels) {
        AsmCommand asmLabel;
        asmLabel.opcode = OPCODE::RET_JE_JZ; // Not matter but processing in jumps
        asmLabel.reg = 2;
        asmLabel.spec = label;
        asmComs.insert(asmComs.cbegin() + label + i, asmLabel);
        i += 1;
      }
    }

    // Process memory
    Mem memoryTable;
    std::vector<MemState_new> memStates;
    {
      memStates.reserve(asmComs.size());
      for (const auto& asmCom : asmComs) {
        int16_t data;
        REG_FIELD regField;
        memoryTable.get_Reg_Value(asmCom, data, regField);
        auto& dest = memoryTable.getMemRegister(regField);
        MemState_new memState;
        memState.then = dest;
        memoryTable.proc_memory_table(asmCom, dest, data);
        memState.after = dest;
        memState.flags = memoryTable.getFlagsState();
        memState.ipcell = memoryTable.getIP();
        memStates.push_back(memState);
      }
    }

    // Print asm file
    {
      std::cout << "bits 16"; // optional
      std::cout << '\n';

      int16_t curIPcell = 0x0;
      const Mem::FlagsState zeroFlagsState;
      Mem::FlagsState curFlagsState = zeroFlagsState;
      for (size_t i = 0; i < asmComs.size(); i += 1) {
        std::cout << getAsmMemStr(asmComs[i], memStates[i], curFlagsState,
                                  curIPcell);
        curIPcell = memStates[i].ipcell;
        curFlagsState = memStates[i].flags;
        std::cout << '\n';
      }

      // Final registers
      {
        std::cout << "\n; Final registers:\n"; // TODO Complete formatting for final

        // registers
        auto outReg = [&](const REG_FIELD reg) {
          const auto regVal = memoryTable.getMemRegister(reg);
          if (regVal) {
            std::cout << printReg(getRegStr(reg), regVal);
          }
        };

        outReg(REG_FIELD::AX);
        outReg(REG_FIELD::BX);
        outReg(REG_FIELD::CX);
        outReg(REG_FIELD::DX);
        outReg(REG_FIELD::SP);
        outReg(REG_FIELD::BP);
        outReg(REG_FIELD::SI);
        outReg(REG_FIELD::DI);

        std::cout << printReg("ip", memoryTable.getIP());

        std::string flagsStr;
        auto flagsState = memoryTable.getFlagsState();
        if (flagsState.ZF) {
          flagsStr += 'Z';
        }
        if (flagsState.SF) {
          flagsStr += 'S';
        }
        if (!flagsStr.empty()) {
          std::cout << "; flags: ";
          std::cout << flagsStr;
        }
      }
    }
  }

  return 0;
}
