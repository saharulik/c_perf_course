// TODO
// write get buffer for  linux
// for linux repeat all again

// print buffer as binary to terminal

#include <iostream>
#include <functional>
#include <unordered_map>
#include "library/log.h"
#include "library/array.h"
#include "library/platform.h"
#include "Opcode.h"

#define INIT_MAP_OPCODE(opcode_name) { OPCODE::##opcode_name, get##opcode_name }

std::unordered_map<OPCODE, std::function<std::string(int8_t*& buf)>> opcode_map {
  INIT_MAP_OPCODE(RM_TO_FROM_R),
};

int main(int argc, char* argv[]) {
  
    if (argc != 2) { // Expected two arguments
        Iva::log_error("Not valid argument. Expected path to file");
        abort();
    }

    std::vector<int8_t> file_buffer;
    file_buffer.resize(2048);
    size_t file_size;
    {
        if (!Iva::get_file_content(*argv[1], file_buffer.max_size(), *file_buffer.data(), file_size))
            abort();

        file_buffer.resize(file_size);
    }

   // if file was empty
    if (!file_size) {
        Iva::log_error("File is empty");
        abort();
    }

  for (decltype(file_buffer.data()) buff {file_buffer.data()}; (buff - 1) != &file_buffer.back();) {
    decltype(*buff) byte { *buff };
    int8_t check_opcode {}; 
    for (int index_bit { 0 }; index_bit < 8; index_bit += 1) {
      check_opcode |= (byte & (128u >> index_bit)); 
      if (opcode_map.count((OPCODE)check_opcode)) {
        Iva::log_info(opcode_map[(OPCODE)check_opcode](buff));
        break;
      }
    }
  }

  return 0;
}
