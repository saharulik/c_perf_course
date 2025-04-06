#ifndef PERFAWARE_LIBRARY_LOG_H_   
#define PERFAWARE_LIBRARY_LOG_H_

#include <iostream>

namespace Iva {

    namespace log {

        namespace debug {

            template<typename ...Args>
            constexpr void log_info([[maybe_unused]] bool expr, [[maybe_unused]] Args && ...args) {
#ifdef DEBUG_INFO
                if (expr) {
                    (std::cout << ... << args);
                    std::cout << std::endl;
                }
#endif
            }

            template<typename ...Args>
            constexpr void log_info([[maybe_unused]] Args && ...args) {
#ifdef DEBUG_INFO
                (std::cout << ... << args);
                std::cout << std::endl;
#endif
            }
        }
    }
}

#endif // PERFAWARE_LIBRARY_LOG_H_