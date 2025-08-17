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

#define INIT_MAP_OPCODE(opcode_name) { OPCODE::##opcode_name, get##opcode_name }

std::unordered_map<OPCODE, std::pair<std::function<std::string(int8_t*& buf, const char&)>, const char*>> opcode_map {
  { OPCODE::MOV_R_RM, { opcode_pattern_mode_1, "mov" } },
  { OPCODE::MOV_IMM_RM, { opcode_pattern_mode_2, "mov" } },
  { OPCODE::MOV_IMM_R, { opcode_pattern_mode_3, "mov" } },

  { OPCODE::ADD_R_RM, { opcode_pattern_mode_1, "add" } },
  { OPCODE::ADD_IMM_RM, { opcode_pattern_mode_2, "add" } },
  { OPCODE::ADD_IMM_ACML, { opcode_pattern_mode_4, "add" } },

  { OPCODE::SUB_R_RM, { opcode_pattern_mode_1, "sub" } },
  { OPCODE::SUB_IMM_RM, { opcode_pattern_mode_2, "sub" } },
  { OPCODE::SUB_IMM_ACML, { opcode_pattern_mode_4, "sub" } },

  { OPCODE::CMP_R_RM, { opcode_pattern_mode_1, "cmp" } },
  { OPCODE::CMP_IMM_RM, { opcode_pattern_mode_2, "cmp" } },
  { OPCODE::CMP_IMM_ACML, { opcode_pattern_mode_4, "cmp" } }
};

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
    std::stringstream strStream;
    strStream.write("bits 16\n", 8);
    for (decltype(file_buffer.data()) buff {file_buffer.data()}; (buff - 1) != &file_buffer.back();) {
      decltype(*buff) byte { *buff };
      int8_t check_opcode {}; 
      for (int8_t index_bit {0}; index_bit < 8; index_bit += 1) {
        check_opcode |= (byte & (128u >> index_bit)); 
        if (opcode_map.count((OPCODE)check_opcode)) {
          auto opcodeStr = opcode_map[(OPCODE)check_opcode].first(buff, *opcode_map[(OPCODE)check_opcode].second);
          Iva::log_debug_info(opcodeStr);
          strStream.write(opcodeStr.c_str(), opcodeStr.size());
          strStream.put('\n');
          break;
        }
      }
    }

    auto file_name { Iva::get_file_name(file_path) };
    strStream.seekg(0, std::ios::end);
    if (!create_out_file(*(file_name.c_str()), *(strStream.str().c_str()), strStream.tellg()))
      abort();
  }

  return 0;
}
