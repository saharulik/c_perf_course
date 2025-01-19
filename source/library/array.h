
#ifndef PERFAWARE_LIBRARY_ARRAY_H_
#define PERFAWARE_LIBRARY_ARRAY_H_

#include <cstddef>

#include "log.h"

namespace Iva {

    using namespace log::debug;

    using size_type = size_t;

    template<class T, size_type N>
    struct array {
        using value_type = T;
        using difference_type = ptrdiff_t;
        using reference = value_type&;
        using const_reference = const value_type&;
        using pointer = value_type*;
        using const_pointer = const value_type*;

        static constexpr size_type size_of_array{ N };
        T c_array[size_of_array];

        constexpr size_type size() const noexcept {
            return size_of_array;
        }

        constexpr reference operator[](size_type pos) {
            log_info(pos > array::size(), "Getting out bound element in array");
            return c_array[pos];
        }

        constexpr const_reference operator[](size_type pos) const {
            log_info(pos > array::size(), "Getting out bound element in array");
            return c_array[pos];
        }

        constexpr void fill(const T& value) {
            for (size_type i{ 0 }, size{ array::size() }; i < size; ++i)
                (*this)[i] = { value };
        }
    };

}

#endif // PERFAWARE_LIBRARY_ARRAY_H_