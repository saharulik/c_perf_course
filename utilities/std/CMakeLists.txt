
# source files for CMake std library
set(SRCS windows.cpp
         )

add_library(ivastd STATIC ${SRCS})

# state that anybody linking to us needs to include the current source dir
# to find MathFunctions.h, while we don't.
target_include_directories(ivastd
                           INTERFACE
                            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
                            $<INSTALL_INTERFACE:include>
                           )

target_link_libraries(ivastd PUBLIC compiler_flags)