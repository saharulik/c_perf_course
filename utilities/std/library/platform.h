#pragma once

#include <cstdint>
#include <string>

// Platform stuff to do
namespace Iva {

    inline bool get_file_content(const char& file_path, const size_t data_size, int8_t& data, size_t& size);

    bool fill_file(const char& file_path, const char& data, const size_t size);

    std::string get_file_name(const char& file_path);


} // Iva
