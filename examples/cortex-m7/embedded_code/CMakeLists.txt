
cmake_minimum_required(VERSION 3.14 FATAL_ERROR)

file(
    DOWNLOAD
    https://github.com/cpm-cmake/CPM.cmake/releases/download/v0.40.5/CPM.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/cmake/CPM.cmake
)
include(${CMAKE_CURRENT_BINARY_DIR}/cmake/CPM.cmake)


set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(TARGET_TRIPLET "arm-none-eabi-")
if(WIN32)
    set(TOOLCHAIN_EXT ".exe")
else()
    set(TOOLCHAIN_EXT "")
endif(WIN32)

find_program(ARM_GCC "${TARGET_TRIPLET}gcc${TOOLCHAIN_EXT}")

if(NOT ARM_GCC)
    message(FATAL_ERROR "arm-none-eabi-gcc not found; "
        "please install the ARM GCC toolchain to build the firmware")
endif()
get_filename_component(ARM_TOOLCHAIN_PATH ${ARM_GCC} DIRECTORY)

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

set(CMAKE_C_COMPILER    ${ARM_TOOLCHAIN_PATH}/${TARGET_TRIPLET}gcc${TOOLCHAIN_EXT})
set(CMAKE_CXX_COMPILER  ${ARM_TOOLCHAIN_PATH}/${TARGET_TRIPLET}g++${TOOLCHAIN_EXT})
set(CMAKE_ASM_COMPILER  ${ARM_TOOLCHAIN_PATH}/${TARGET_TRIPLET}gcc${TOOLCHAIN_EXT})
set(CMAKE_LINKER        ${ARM_TOOLCHAIN_PATH}/${TARGET_TRIPLET}gcc${TOOLCHAIN_EXT})
set(CMAKE_SIZE_UTIL     ${ARM_TOOLCHAIN_PATH}/${TARGET_TRIPLET}size${TOOLCHAIN_EXT})
set(CMAKE_OBJCOPY       ${ARM_TOOLCHAIN_PATH}/${TARGET_TRIPLET}objcopy${TOOLCHAIN_EXT})
set(CMAKE_OBJDUMP       ${ARM_TOOLCHAIN_PATH}/${TARGET_TRIPLET}objdump${TOOLCHAIN_EXT})
set(CMAKE_NM_UTIL       ${ARM_TOOLCHAIN_PATH}/${TARGET_TRIPLET}gcc-nm${TOOLCHAIN_EXT})
set(CMAKE_AR            ${ARM_TOOLCHAIN_PATH}/${TARGET_TRIPLET}gcc-ar${TOOLCHAIN_EXT})
set(CMAKE_RANLIB        ${ARM_TOOLCHAIN_PATH}/${TARGET_TRIPLET}gcc-ranlib${TOOLCHAIN_EXT})


CPMAddPackage(
    NAME CMSIS_6
    GIT_REPOSITORY "https://github.com/ARM-software/CMSIS_6"
    GIT_TAG "v6.3.0"
    GIT_SHALLOW TRUE
)

project(hello)

set(HELLO_ELF
    ${CMAKE_CURRENT_SOURCE_DIR}/build/hello.elf)

set(MCPU_FLAGS "-mthumb -mcpu=cortex-m7")

set(CMAKE_COMMON_FLAGS "-fomit-frame-pointer -ffunction-sections -fdata-sections -fno-exceptions -Wall -save-temps")
set(CMAKE_C_FLAGS 	"${CMAKE_C_FLAGS} ${MCPU_FLAGS} ${VFP_FLAGS} ${CMAKE_COMMON_FLAGS}")
set(CMAKE_CXX_FLAGS "${MCPU_FLAGS} ${VFP_FLAGS} ${CMAKE_COMMON_FLAGS}")
set(CMAKE_ASM_FLAGS "${MCPU_FLAGS} ${VFP_FLAGS} ${CMAKE_COMMON_FLAGS}")
set(CMAKE_EXE_LINKER_FLAGS "${LD_FLAGS} --specs=rdimon.specs -lc -lrdimon -Wl,--gc-sections")

add_executable(${PROJECT_NAME}
    ${CMAKE_CURRENT_SOURCE_DIR}/src/startup_ARMCM7.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/system_ARMCM7.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/main.c
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMSIS_6_SOURCE_DIR}/CMSIS/Core/Include
)

set(LINKER_SCRIPT "${CMAKE_CURRENT_SOURCE_DIR}/Device_gcc.ld")
set_target_properties(${PROJECT_NAME} PROPERTIES LINK_DEPENDS ${LINKER_SCRIPT})

target_link_libraries(${PROJECT_NAME}
    -T${LINKER_SCRIPT}
    #-nostartfiles
    m
    #-nostdlib
)
