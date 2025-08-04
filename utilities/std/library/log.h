#ifndef PERFAWARE_LIBRARY_LOG_H_   
#define PERFAWARE_LIBRARY_LOG_H_

#include <iostream>

namespace Iva {

            template<typename ...Args>
            constexpr void log_error([[maybe_unused]] bool expr, [[maybe_unused]] Args && ...args) {
                if (expr) {
                    (std::cout << ... << args);
                    std::cout << std::endl;
                }
            }

            template<typename ...Args>
            constexpr void log_error([[maybe_unused]] Args && ...args) {
                (std::cout << ... << args);
                std::cout << std::endl;
            }

            template<typename ...Args>
            constexpr void log_info([[maybe_unused]] bool expr, [[maybe_unused]] Args && ...args) {
                if (expr) {
                    (std::cout << ... << args);
                    std::cout << std::endl;
                }
            }

            template<typename ...Args>
            constexpr void log_info([[maybe_unused]] Args && ...args) {
                (std::cout << ... << args);
                std::cout << std::endl;
            }

            template<typename ...Args>
            constexpr void log_debug_info([[maybe_unused]] bool expr, [[maybe_unused]] Args && ...args) {
#ifndef NDEBUG
                if (expr) {
                    (std::cout << ... << args);
                    std::cout << std::endl;
                }
#endif
            }

            template<typename ...Args>
            constexpr void log_debug_info([[maybe_unused]] Args && ...args) {
#ifndef NDEBUG
                (std::cout << ... << args);
                std::cout << std::endl;
#endif
            }

}

#endif // PERFAWARE_LIBRARY_LOG_H_