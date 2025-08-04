// TODO
// write get buffer for  linux
// for linux repeat all again

// print buffer as binary to terminal

//#include <unistd.h>
//#include <stdio.h>
//#include <stdlib.h>
//#include <fcntl.h>
//#include <cstdlib>
//#include <system_error>
#include <iostream>
#include <unordered_map>
#include "library/log.h"
#include "library/array.h"
#include "library/platform.h"
//#include <sys/types.h>
//#include <sys/stat.h>
//#include <unistd.h>

using char_type = char;
using opcode_type = uint8_t;
using size_type = size_t;

enum class OPCODE : uint8_t {
  RM_TO_FROM_R = 0b100010  ,
  RR           = 0b11111111,
  MAX = RR
};

enum class MODE : char {
    MM   = 0b00,
    MM8  = 0b01,
    MM16 = 0b10,
    RM   = 0b11,
};

constexpr size_t size_of_array_opcode { static_cast<const size_t>(OPCODE::MAX) };
using opcode_array_type = Iva::array<const char*, size_of_array_opcode>;

opcode_array_type array_of_str_opcodes;

constexpr void print_opcode(const OPCODE opcode) {
  const opcode_array_type::size_type index = static_cast<const opcode_array_type::size_type>(opcode);
  Iva::log_info(array_of_str_opcodes[index]);
}

// Problematic to add cases to switch and look u for OPCODE enum
constexpr bool is_opcode(const OPCODE opcode) {
  switch(opcode) {
    case OPCODE::RM_TO_FROM_R:
      return true;
    default:
      Iva::log_debug_info("Was found not possible opcode in function is_opcode");
      return false;
  }
}

constexpr OPCODE get_opcode(int8_t byte) {
    OPCODE res_opcode = OPCODE::MAX;
    for (int index_byte = 0; index_byte < 8; ++index_byte) {
        Iva::log_debug_info(((byte & 128) / 128));
        byte = byte >> 1;
        res_opcode = static_cast<OPCODE>(byte);
        if (is_opcode(res_opcode))
            return res_opcode;
    }
    return OPCODE::MAX;
}

constexpr void insert_opcode(const OPCODE opcode, const char* str) {
    array_of_str_opcodes[static_cast<opcode_array_type::size_type>(opcode)] = { str };
}

int main(int argc, char* argv[]) {

    array_of_str_opcodes.fill(nullptr);
  
    if (argc != 2) { // Expected two arguments
        std::cerr << "Not valid argument. Expected path to file" << std::endl;
        abort();
    }

    Iva::array<int8_t, 2048> file_buffer;
    {
        size_t file_size;
        if (!Iva::get_file_content(*argv[1], file_buffer.max_size(), file_buffer.data(), file_size))
            abort();

        file_buffer.resize(file_size);
    }

//  off_t offset = lseek(fd, 0, SEEK_END);
//  if (offset == -1) {
//      perror("Failed to get offset of file\n");
//      abort();
//  } else if (offset < 2) {
//    std::cout << "Too few size: " << offset << std::endl;
//    std::exit(1);
//  }
//  std::cout << "Size of file: " << offset << '\n';
//  lseek(fd, offset, SEEK_END);

//  struct stat sb;
//  if (fstat(fd, &sb) == -1) {
//          perror("stat");
//          exit(EXIT_FAILURE);
//      }
//  std::cout << "Size of file: " << sb.st_size << '\n';

  //buf = new uint8_t [sb.st_size]; // Who know max size to allocate, check on failure allocation
  //if (buf == nullptr) {
  //    perror("Failed to allocate memory\n");
  //    abort();
  //}
  
  //ssize_t readed = read(fd, buf, sb.st_size);
  //if (readed == -1) {
  //    std::cout << "Failed to write to buf" << std::endl;
  //    std::exit(1);
  //} else if (readed != sb.st_size) {
  //    std::cout << "Not all data was written to buf: " << readed << std::endl;
  //    std::exit(1);
  //}
  //std::cout << "Was written: " << readed << std::endl;
  
  
//  for (int o = 0; o < sb.st_size; ++o) {
//    off_t byte = buf[o];
//    std::cout << byte << '\n';
//    for (int i = 0; i < 8; ++i) {
//      std::cout << (byte & 1);
//      byte = byte >> 1;
//    }
//    std::cout << '\n';
//  }

    const size_t file_size { file_buffer.size() };

   // if file was empty
    if (!file_size) {
        std::cerr << "File is empty" << std::endl;
        abort();
    }

  
  for (size_t index_buffer { 0 } ; index_buffer < file_size; ++index_buffer) {
    int8_t byte = { file_buffer[index_buffer] };
    std::cout << index_buffer << '\n';
    for (int index_byte = 0; index_byte < 8; ++index_byte) {
      std::cout << (byte & 128) / 128;
      byte = byte << 1;
      switch (static_cast<OPCODE>(byte)) {
        case OPCODE::RM_TO_FROM_R: {
            // (byte & 128) / 128;             // 7 bit
            // byte = byte << 1;
            // bool wide = (byte & 128) / 128; // 8 bitl
        }
        break;
        default:
        break;
      }
      // if (is_opcode(static_cast<OPCODE>(byte)))
        

    }
    std::cout << '\n';
  }
  
  
  //delete[] buf;
  //close(fd);
  return 0;
}
