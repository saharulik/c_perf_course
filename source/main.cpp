#include <ios>
#include <iostream>
#include <set>
#include <fstream>
#include <vector>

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
    std::vector<AsmCommand> asmComs;
    {
      asmComs.reserve(file_buffer.size());
      for (const auto* iter = file_buffer.data(); iter != file_buffer.data() + file_buffer.size();) {
        AsmCommand asmCom;
        iter = disassem(iter, asmCom);
        asmComs.push_back(asmCom);
      }
    }

    // Process jumps
    // Needed to add jumps labels. Because labels not writed in binary instead of
    // it's used to be offset data in jumps commands 
    {
      std::set<size_t> asmLabels;
      // Find jumps and reading offset
      for (size_t i = 0; i < asmComs.size(); i += 1) {
        const auto isJmp = findJmp(asmComs[i].opcode);
        if (isJmp) {
          auto index = i + (asmComs[i].data / 2) + 1;
          index = (index == size_t(-1)) ? 0 : index; 
          asmComs[i].spec = index;
          asmLabels.insert(index);
        }
      }

      // Adding labels to instructions as of specific jump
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
    // Track memory for writing to output
    // Supported: track memory registers changes,
    // flags states, tracking instruction pointer (IP)
    Mem memoryTable;
    std::vector<MemState> memStates;
    {
      memStates.reserve(asmComs.size());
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
