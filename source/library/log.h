#ifndef PERFAWARE_LIBRARY_LOG_H_   
#define PERFAWARE_LIBRARY_LOG_H_

#include <iostream>

namespace Iva {

    using char_type = char;

    namespace log {

        namespace debug {

            constexpr void log_info([[maybe_unused]] bool expr, [[maybe_unused]] const char_type* msg) {
#ifdef DEBUG_INFO
                if (expr)
                    std::clog << msg << std::endl;
#endif
            }
            constexpr void log_info([[maybe_unused]] const char_type* msg) {
#ifdef DEBUG_INFO
                std::clog << msg << std::endl;
#endif
            }
        }
    }
}

#endif // PERFAWARE_LIBRARY_LOG_H_