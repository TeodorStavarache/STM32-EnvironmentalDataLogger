cmake_minimum_required(VERSION 3.16)

# Setează sistemul țintă înainte de comanda project()
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)
set(CMAKE_OBJCOPY arm-none-eabi-objcopy)
set(CMAKE_SIZE arm-none-eabi-size)

set(CMAKE_C_COMPILER_WORKS 1)
set(CMAKE_ASM_COMPILER_WORKS 1)

project(BareMetal_GPIO_Test C ASM)

# Configurare flag-uri de compilare cross-platform (Cortex-M4)
set(MCU_FLAGS "-mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${MCU_FLAGS} -Wall -Wextra -O0 -g3")
set(CMAKE_ASM_FLAGS "${CMAKE_ASM_FLAGS} ${MCU_FLAGS} -x assembler-with-cpp")

# Linker script-ul
set(LINKER_SCRIPT "${CMAKE_SOURCE_DIR}/STM32F401RETX_FLASH.ld")
set(CMAKE_EXE_LINKER_FLAGS "-T${LINKER_SCRIPT} -Wl,-Map=${PROJECT_NAME}.map,--cref -Wl,--gc-sections")

# Directoare pentru headere
include_directories(
    Drivers/Inc
    Inc
    Src
)

# Folosim globbing simplu pentru a prinde fișierele C din folderul Src și Drivers/Src fără erori de cale
file(GLOB SOURCES 
    "Src/*.c"
    "Drivers/Src/gpio.c"
)

file(GLOB_RECURSE ASM_SOURCES "Startup/*.s")

# Crearea executabilului ELF
add_executable(${PROJECT_NAME}.elf ${SOURCES} ${ASM_SOURCES})

# Generare binar (.bin)
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary ${PROJECT_NAME}.elf ${PROJECT_NAME}.bin
    COMMAND ${CMAKE_SIZE} ${PROJECT_NAME}.elf
)