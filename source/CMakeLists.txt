set(SRCS main.cpp
         Opcode.h
         Opcode.cpp
         printAsm.cpp)

add_executable(main ${SRCS})

target_link_libraries(main PUBLIC ivastd compiler_flags)