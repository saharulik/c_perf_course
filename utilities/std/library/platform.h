#include <cstdint>
#ifndef PERFAWARE_LIBRARY_PLATFORM_H_   
#define PERFAWARE_LIBRARY_PLATFORM_H_

// Platform stuff to do
namespace Iva {

    inline bool get_file_content(const char& file_path, const size_t data_size, int8_t& data, size_t& size);

} // Iva

#endif // PERFAWARE_LIBRARY_PLATFORM_H_
