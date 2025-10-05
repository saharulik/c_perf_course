// TODO
// write get buffer for  linux
// for linux repeat all again

// print buffer as binary to terminal

#include <iostream>
#include <functional>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include "library/log.h"
#include "library/array.h"
#include "library/platform.h"
#include "Opcode.h"


bool create_out_file(const char& file_name, const char& stream, const size_t size) {
  std::string new_file_name(&file_name);
  new_file_name += ".out.asm";
  return Iva::fill_file(*(new_file_name.c_str()), stream, size);
}

int main(int argc, char* argv[]) {
  const char& file_path { *argv[1] };
  
    if (argc != 2) { // Expected two arguments
        Iva::log_error("Not valid argument. Expected path to file");
        abort();
    }

    std::vector<int8_t> file_buffer;
    file_buffer.resize(2048);
    size_t file_size;
    {
        #if 1
        if (!Iva::get_file_content(file_path, file_buffer.max_size(), *file_buffer.data(), file_size))
            abort();
        #endif
        file_buffer.resize(file_size);
    }

   // if file was empty
    if (!file_size) {
        Iva::log_error("File is empty");
        abort();
    }

  // view in binary
  #if 1
  {
    for (decltype(file_buffer.size()) i {0}; i < file_buffer.size(); i += 1) {
      // Iva::log_debug_info(file_buffer[i]);
      for (int8_t index_bit {0}; index_bit < 8; index_bit += 1) {
        std::cout << (int)bool(file_buffer[i] & (128u >> index_bit)); 
      }
      std::cout << std::endl;
    }
  }
  #endif

  {
    Disassembler conv;
    conv.disassem(*file_buffer.data(), file_buffer.size());
    conv.proc_memory_table();
    conv.preprocess();
    auto str = conv.getAsmCode();
    
    auto file_name { Iva::get_file_name(file_path) };
    if (!create_out_file(*(file_name.c_str()), *(str.c_str()), str.size()))
      abort();
  }

  return 0;
}
