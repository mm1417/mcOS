
cmake_minimum_required(VERSION 3.20)

project(mcOS LANGUAGES C ASM_NASM)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_program(LLD_EXECUTABLE NAMES ld.lld REQUIRED)

# Use LLD directly for ELF linking.
set(CMAKE_C_LINK_EXECUTABLE
    "\"${LLD_EXECUTABLE}\" <LINK_FLAGS> <OBJECTS> -o <TARGET>"
)

add_executable(mcOS
    kernel/kernel.c
    arch/x86_64/cpu.asm
)

set_target_properties(mcOS PROPERTIES
    SUFFIX ".elf"
    LINK_DEPENDS "${CMAKE_SOURCE_DIR}/linker.ld"
)

target_include_directories(mcOS PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

target_compile_options(mcOS PRIVATE
    "$<$<COMPILE_LANGUAGE:C>:-ffreestanding;-fno-builtin;-fno-stack-protector;-fno-pic;-fno-pie;-fno-unwind-tables;-fno-asynchronous-unwind-tables;-mno-red-zone;-mno-mmx;-mno-sse;-mno-sse2;-mcmodel=kernel;-Wall;-Wextra;-O0;-g>"
)

target_link_options(mcOS PRIVATE
    -m elf_x86_64
    -static
    "SHELL:-z max-page-size=0x1000 -z noexecstack"
    -T "${CMAKE_SOURCE_DIR}/linker.ld"
)
