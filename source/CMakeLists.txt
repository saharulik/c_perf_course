set(SRCS main.cpp
         Opcode.h
         Opcode.cpp
         PrintAsm.cpp
         MemProc.cpp)

add_executable(main ${SRCS})

target_link_libraries(main PUBLIC ivastd compiler_flags)