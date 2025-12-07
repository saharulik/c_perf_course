// TODO
// write get buffer for  linux
// for linux repeat all again

// print buffer as binary to terminal

#include <iostream>
#include <algorithm>
#include <bitset>
#include "library/log.h"
#include "Opcode.h"

int main() {

  std::vector<int8_t> file_buffer;

  {
    std::cin.seekg(0, std::ios_base::end);
    file_buffer.resize(std::cin.tellg());
    std::cin.seekg(0);
    std::cin.read((char*)file_buffer.data(), file_buffer.size());
  }

  // view in binary
  #if 1 // TODO(IS) think about refactor for debug info
  {
    std::for_each(file_buffer.cbegin(), file_buffer.cend(), [](const auto& bt) {
      std::clog << std::bitset<8>(bt) << std::endl;
    });
  }
  #endif

  #if 1
  Disassembler conv;
  conv.disassem(file_buffer.data(), file_buffer.data() + file_buffer.size());
  conv.proc_memory_table();
  conv.preprocess();
  auto str = conv.getAsmCode();
  
  std::cout << str.c_str();
  #endif

  std::vector<AsmCommand> asmComs;
  for (const auto* iter = file_buffer.data(); iter != file_buffer.data() + file_buffer.size();) {
    AsmCommand asmCom;
    iter = disassem(iter, asmCom);
    asmComs.push_back(asmCom);
  }

  // get_mem_states()

  return 0;
}
