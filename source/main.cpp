// TODO
// write get buffer for windows and linux
// for windows retrieve message buffer with FormatMessage
// for linux repeat all again
// use macro for win and linux

// print buffer as binary to terminal

//#include <unistd.h>
//#include <stdio.h>
//#include <stdlib.h>
//#include <fcntl.h>
//#include <cstdlib>
//#include <system_error>
#include <iostream>
#include "log.h"
#include "platform.h"
#include "array.h"
//#include <sys/types.h>
//#include <sys/stat.h>
//#include <unistd.h>

using namespace Iva::log::debug;

using char_type = char;
using opcode_type = uint8_t;
using size_type = size_t;

enum OPCODE : opcode_type {
  RM_TO_FROM_R = 0x22
};

constexpr opcode_type max_opcode_num { 0xFF };

 Iva::array<const char*, max_opcode_num> array_of_str_opcodes;



 constexpr void print_opcode(const opcode_type& opcode) {
  log_info(opcode > max_opcode_num, "The opcode is bigger than array of string opcodes in function print_opcode");
  std::cout << array_of_str_opcodes[opcode];
}

// Problematic to add cases to switch and look u for OPCODE enum
constexpr bool is_opcode(const opcode_type& opcode) {
  switch(opcode) {
    case OPCODE::RM_TO_FROM_R:
      return true;
    default:
      log_info("Was found not possible opcode in function print_opcode_str");
      return false;
  }
}

int main(int argc, char* argv[]) {
    using namespace Iva::platform;
    #ifdef WINDOWS
    using namespace Iva::platform::windows;
    #elif LINUX
    using namespace Iva::platform::linux;
    #endif

  array_of_str_opcodes.fill("\0");
#if 1
  array_of_str_opcodes[OPCODE::RM_TO_FROM_R] = { "MOV" };
  
  is_opcode(OPCODE::RM_TO_FROM_R);
  
    if (argc != 2) { // Expected two arguments
    std::cerr << "Not valid argument. Expected 1\n";
    abort();
    }

   if (!fill_file_buffer(argv[1]))
       abort();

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
  
  for (int index_buffer = 0; index_buffer < size_of_file_buffer; ++index_buffer) {
    int8_t byte = { file_buffer[index_buffer] };
    std::cout << index_buffer << '\n';
    for (int index_byte = 0; index_byte < 8; ++index_byte) {
      std::cout << (byte & 128) / 128;
      byte = byte << 1;
    }
    std::cout << '\n';
  }
  
  
  //delete[] buf;
  //close(fd);
 #endif
  return 0;
}
