cmake_minimum_required(VERSION 4.2)

project(c_perf_course)

OPTION(ENABLE_LABEL_MODE "Use label mode" OFF)

add_library(compiler_flags INTERFACE)
target_compile_features(compiler_flags INTERFACE cxx_std_23)

# Set compiler flags
set(gcc_like_cxx "$<COMPILE_LANG_AND_ID:CXX,ARMClang,AppleClang,Clang,GNU,LCC>")
set(msvc_cxx "$<COMPILE_LANG_AND_ID:CXX,MSVC>")
target_compile_options(compiler_flags INTERFACE
  "$<${gcc_like_cxx}:$<BUILD_INTERFACE:-Wall;-Wextra;-Wshadow;-Wformat=2;-Wunused>>"
  "$<${msvc_cxx}:$<BUILD_INTERFACE:-W4>>"
)

if (ENABLE_LABEL_MODE)
  add_definitions(
    -DLABEL_MODE
  )
endif()

add_subdirectory(source)
add_subdirectory(utilities/std)

# Testing

# Looking for all .asm in dir assets
file(GLOB_RECURSE ASM_FILES "${CMAKE_SOURCE_DIR}/assets/*.asm")

# Copy to build
foreach(ASM_FILE ${ASM_FILES})

  get_filename_component(COPIED_ASM ${ASM_FILE} NAME)
  add_custom_command(
    OUTPUT ${COPIED_ASM}
    COMMAND ${CMAKE_COMMAND} -E copy_if_newer ${ASM_FILE} ${CMAKE_CURRENT_BINARY_DIR} # copy only if source file is newer than copied
    COMMENT "Copying assets to target output directory"
  )

  list(APPEND ASM_LIST ${COPIED_ASM})
endforeach()

# Create target to execute copy command and add depends for next target
add_custom_target(
  CopyAsmFilesToBuild
  ALL
  SOURCES ${ASM_LIST}
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)

enable_language(ASM_NASM)

# Compile .asm files in build dir
foreach(ASM_FILE ${ASM_LIST})

  # TODO: copy compile only file that changed 
  get_filename_component(OUTPUT_BIN ${ASM_FILE} NAME_WE)
  add_custom_command(
    OUTPUT ${OUTPUT_BIN}
    COMMAND ${CMAKE_ASM_NASM_COMPILER} ${ASM_FILE} -o ${OUTPUT_BIN}
    DEPENDS CopyAsmFilesToBuild ${ASM_LIST}
    COMMENT "Create binary ${OUTPUT_BIN}"
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
  )

  list(APPEND BIN_LIST ${OUTPUT_BIN})
endforeach()

# Final target to execute previous commands
add_custom_target(
  GenerateBins
  ALL
  SOURCES ${BIN_LIST}
  DEPENDS CopyAsmFilesToBuild
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)

enable_testing()

# By iterating throw sources of target GenerateBins getting tests 
foreach(OUTPUT_BIN ${BIN_LIST})

  # Disassembling tests
  set(OUTPUT_ASM "${OUTPUT_BIN}.out.asm")
  add_test(NAME ${OUTPUT_BIN}
           COMMAND main ${OUTPUT_BIN} ${OUTPUT_ASM}
           WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})

  set_tests_properties(${OUTPUT_BIN}
                       PROPERTIES
                       REQUIRED_FILES ${OUTPUT_BIN}
                       FIXTURES_SETUP "${OUTPUT_BIN}_compile_fixtures" # Setup for depended test (executed before compile test)
                       )

  # Tests of compiling disassembling code, fail if not compiled
  set(COMP_TEST "${OUTPUT_BIN}_compile")
  set(OUTPUT_BIN_COMP "${OUTPUT_BIN}_out")
  add_test(NAME ${COMP_TEST}
           COMMAND ${CMAKE_ASM_NASM_COMPILER} ${OUTPUT_ASM} -o ${OUTPUT_BIN_COMP}
           WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})

  set_tests_properties(${COMP_TEST}
                       PROPERTIES
                       REQUIRED_FILES ${OUTPUT_ASM}
                       FIXTURES_REQUIRED "${OUTPUT_BIN}_compile_fixtures"  # Require to execute disassembling test before compiling
                       FIXTURES_SETUP "${OUTPUT_BIN}_compare_fixtures"
                       )

  # Tests of comparing two binaries original and received
  set(CMP_TEST "${OUTPUT_BIN}_compare")
  add_test(NAME ${CMP_TEST}
           COMMAND ${CMAKE_COMMAND} -E compare_files ${OUTPUT_BIN_COMP} ${OUTPUT_BIN}
           WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})

  set_tests_properties(${CMP_TEST}
                       PROPERTIES
                       REQUIRED_FILES ${OUTPUT_BIN_COMP}
                       REQUIRED_FILES ${OUTPUT_BIN}
                       FIXTURES_REQUIRED "${OUTPUT_BIN}_compare_fixtures" # Require to execute compiling test before comparing
                       )

endforeach()