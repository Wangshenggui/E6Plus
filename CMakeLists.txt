cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME E6Plus)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})

# Add STM32CubeMX generated sources
add_subdirectory(cmake/stm32cubemx)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user sources here
    ${CMAKE_CURRENT_SOURCE_DIR}/CPP/dacai.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/CPP/features.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/CPP/FengpianMsg.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/CPP/Interface.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/CPP/RanseMsg.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/sys/delay.c
    ${CMAKE_CURRENT_SOURCE_DIR}/sys/sys.c
    ${CMAKE_CURRENT_SOURCE_DIR}/sys/usart.c

    # GUI
    ${CMAKE_CURRENT_SOURCE_DIR}/GUI/Src/BootScreen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/GUI/Src/ProgramScreen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/GUI/Src/MonitorScreen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/GUI/Src/RunningScreen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/GUI/Src/SettingScreen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/GUI/Src/HistoryScreen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/GUI/Src/Root1Screen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/GUI/Src/Root2Screen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/GUI/Src/StepDetailScreen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/GUI/Src/StepSettingScreen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/GUI/Src/ReagentScreen.cpp
    
    
    # BSP层
    ${CMAKE_CURRENT_SOURCE_DIR}/BSP/DigitalInput.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/BSP/FluidPath.cpp
    
    # MID层
    ${CMAKE_CURRENT_SOURCE_DIR}/MID/DI_fsm.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/MID/MotorReset_fsm.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/MID/PlungerPump.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/MID/InOutVat.cpp
    
    # APP层
    ${CMAKE_CURRENT_SOURCE_DIR}/APP/DI_control.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/APP/MotorReset.cpp
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
    ${CMAKE_CURRENT_SOURCE_DIR}/CPP
    ${CMAKE_CURRENT_SOURCE_DIR}/sys
    ${CMAKE_CURRENT_SOURCE_DIR}/BSP
    ${CMAKE_CURRENT_SOURCE_DIR}/MID
    ${CMAKE_CURRENT_SOURCE_DIR}/APP
    ${CMAKE_CURRENT_SOURCE_DIR}/GUI/Inc
)

# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined symbols
)

# 添加字符编码转换选项
target_compile_options(${CMAKE_PROJECT_NAME} PRIVATE
    -fexec-charset=GBK
    -finput-charset=UTF-8
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx

    # Add user defined libraries
)
