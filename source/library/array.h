
#ifndef PERFAWARE_LIBRARY_ARRAY_H_
#define PERFAWARE_LIBRARY_ARRAY_H_

// #include <cstddef>

#include "log.h"

namespace Iva {

    using namespace log::debug;

    template<class T, const size_t N>
    struct array {
        using value_type = T;
        using difference_type = ptrdiff_t;
        using reference = value_type&;
        using const_reference = const value_type&;
        using pointer = value_type*;
        using const_pointer = const value_type*;
        using size_type = size_t;

        T c_array[N];
        size_type current_size { N };

        constexpr size_type max_size() const noexcept {
            return N;
        }

        constexpr size_type size() const noexcept {
            return current_size;
        }

        constexpr void resize( size_type count ) noexcept {
            log_info(count > max_size(), "New size of array is bigger than max size");
            current_size = count;
        }

        constexpr reference operator[](size_type pos) {
            log_info(pos > array::max_size(), "Getting out bound element in array");
            return c_array[pos];
        }

        constexpr const_reference operator[](size_type pos) const {
            log_info(pos > array::max_size(), "Getting out bound element in array");
            return c_array[pos];
        }

        constexpr void fill(const T& value) {
            for (size_type i{ 0 }, size{ array::max_size() }; i < size; ++i)
                (*this)[i] = { value };
        }

        constexpr const T& data() const noexcept {
            return (*this)[0];
        }

        constexpr T& data() noexcept {
            return (*this)[0];
        }
    };

}

#endif // PERFAWARE_LIBRARY_ARRAY_H_