set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR wasm32)

find_program(CLANG_EXECUTABLE NAMES clang clang-17 clang-18 clang-19)
if(NOT CLANG_EXECUTABLE)
    message(FATAL_ERROR "Clang not found! Install LLVM/Clang.")
endif()

set(CMAKE_C_COMPILER ${CLANG_EXECUTABLE})
set(CMAKE_C_COMPILER_TARGET wasm32)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} --target=wasm32")

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -nostdlib -ffreestanding")

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -nostdlib -Wl,--no-entry")
