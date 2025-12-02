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

  std::string file_buffer;
  std::cin >> file_buffer;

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
  conv.disassem(*file_buffer.data(), file_buffer.size());
  conv.proc_memory_table();
  conv.preprocess();
  auto str = conv.getAsmCode();
  
  std::cout << str.c_str();
  #endif;

  return 0;
}
