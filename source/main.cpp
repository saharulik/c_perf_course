#include <ios>
#include <iostream>
#include <fstream>
#include <vector>

#ifdef LABEL_MODE
#include <set>
#endif

#include "library/log.h"

#include "Opcode.h"

int main(int argc, char* argv[]) {

  if (argc != 3) {
    Iva::log_error("Invalid number of arguments");
    return 1;
  }

  std::ifstream inputFile(argv[1]);
  if (!inputFile.is_open()) {
    Iva::log_error("Failed to open file ", argv[1]);
    return 1;
  }

  // Reading binary file 
  std::vector<int8_t> file_buffer;
  {
    inputFile.seekg(0, std::ios_base::end);
    auto fileSize = inputFile.tellg();
    file_buffer.resize(fileSize);
    inputFile.seekg(0);
    inputFile.read((char*)file_buffer.data(), fileSize);
    inputFile.close();
  }

  // view in binary
  #if 0 // TODO(IS) think about refactor for debug info
  {
    std::for_each(file_buffer.cbegin(), file_buffer.cend(), [](const auto& bt) {
      std::clog << std::bitset<8>(bt) << std::endl;
    });
  }
  #endif

  // Disassembling
  {

    // Disassembling binary to structures
    std::vector<AsmCommand> rawAsmComs;
    {
      rawAsmComs.reserve(file_buffer.size());
      for (const auto* iter = file_buffer.data(); iter != file_buffer.data() + file_buffer.size();) {
        AsmCommand asmCom;
        iter = disassem(iter, asmCom);
        rawAsmComs.push_back(asmCom);
      }
    }

    // Process jumps
    // Needed to add jumps labels. Because labels not writed in binary instead of
    // it's used to be offset data in jumps commands 

    #ifdef LABEL_MODE // Support jmps labels not needed anymore
    {
      std::set<size_t> pos_label;
      // size_t label_index = 0;
      for (size_t i = 0; i < rawAsmComs.size(); i += 1) {
        if (findJmp(rawAsmComs[i].opcode)) {
          auto offset = rawAsmComs[i].data + rawAsmComs[i].size;
          bool isUp = true;
          if (offset <= 0)
            isUp = false;
          size_t j = 1;
          if (isUp) {
            for (; offset != 0; j++) {
              offset -= rawAsmComs[i + j].size;
            }
          }
          else {
            for (; offset != 0; j++) {
              offset += rawAsmComs[i - j].size;
            }
          }
          const auto pos = i + (isUp ? j - 1 : -j + 1);
          pos_label.insert(pos);
          rawAsmComs[i].spec = pos;
        }
      }

      // Adding labels to instructions as of specific jump
      size_t i = 0;
      for (const auto& label : pos_label) {
        AsmCommand asmLabel;
        asmLabel.opcode = OPCODE::RET_JE_JZ; // Not matter but processing in jumps
        asmLabel.reg = 2;
        asmLabel.spec = label;
        asmLabel.size = 0;
        asmLabel.data = 0;
        rawAsmComs.insert(rawAsmComs.cbegin() + label + i, asmLabel);
        i += 1;
      }
    }
    #endif

    // Process memory
    // Track memory for writing to output
    // Supported: track memory registers changes,
    // flags states, tracking instruction pointer (IP)
    Mem memoryTable;
    std::vector<MemState> memStates;
    std::vector<AsmCommand> asmComs;
    {
      memStates.reserve(rawAsmComs.size());
      asmComs.reserve(rawAsmComs.size());

      #ifndef LABEL_MODE
      int16_t prevIP = 0;
      const auto asmComsSize = rawAsmComs.size();
      for (size_t i = 0; i < asmComsSize; i += 1) {
        asmComs.push_back(rawAsmComs[i]);

        int16_t src;
        REG_FIELD regField;
        memoryTable.get_Reg_Value(rawAsmComs[i], src, regField);
        auto& dest = memoryTable.getMemRegister(regField);
        MemState memState;
        memState.then = dest;
        memoryTable.proc_memory_table(rawAsmComs[i], dest, src);
        memState.after = dest;
        memState.flags = memoryTable.getFlagsState();
        const auto curIP = memoryTable.getIP();
        memState.ipcell = curIP;
        if (auto diff = prevIP + rawAsmComs[i].size - curIP; diff != 0) {
          if (diff > 0) // IP down
            for (; diff != 0; i -= 1)
              diff -= rawAsmComs[i].size;
          if (diff < 0) // IP up
            for (; diff != 0; i += 1)
              diff += rawAsmComs[i].size;
        }
        prevIP = curIP;
        memStates.push_back(memState);
      }
      #else
      asmComs = rawAsmComs;
      for (const auto& asmCom : asmComs) {
        int16_t src;
        REG_FIELD regField;
        memoryTable.get_Reg_Value(asmCom, src, regField);
        auto& dest = memoryTable.getMemRegister(regField);
        MemState memState;
        memState.then = dest;
        memoryTable.proc_memory_table(asmCom, dest, src);
        memState.after = dest;
        memState.flags = memoryTable.getFlagsState();
        memState.ipcell = memoryTable.getIP();
        memStates.push_back(memState);
      }
      #endif
    }

    // Print asm file
    // Printing assembler instructions, memory states on every command and final states on registers, flags and IP
    {
      std::ofstream fileOut(argv[2]);
      std::streambuf* originalCoutBuffer = std::cout.rdbuf();
      std::cout.rdbuf(fileOut.rdbuf());

      std::cout << "bits 16"; // optional
      std::cout << '\n';

      int16_t curIPcell = 0x0;
      const Mem::FlagsState zeroFlagsState;
      Mem::FlagsState curFlagsState = zeroFlagsState;
      for (size_t i = 0; i < asmComs.size(); i += 1) {
        std::cout << getAsmMemStr(asmComs[i], memStates[i], curFlagsState, curIPcell);
        curIPcell = memStates[i].ipcell;
        curFlagsState = memStates[i].flags;
        std::cout << '\n';
      }

      // Final memory state
      {
        std::cout << "\n; Final registers:\n";

        // registers
        auto outReg = [&](const REG_FIELD reg) {
          const auto regVal = memoryTable.getMemRegister(reg);
          if (regVal) {
            std::cout << getRegValuesStr(getRegStr(reg), regVal);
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

        // IP
        std::cout << getRegValuesStr("ip", memoryTable.getIP());

        // Flags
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
      std::cout.rdbuf(originalCoutBuffer);
      fileOut.close();
    }
  }

  return 0;
}
