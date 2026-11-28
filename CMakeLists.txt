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

# 设置编译优化级别
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} -Og")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -Og")
else()
    set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -O2")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O2")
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
    ${CMAKE_CURRENT_SOURCE_DIR}/CPP/Src/dacai.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/CPP/Src/features.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/CPP/Src/FengpianMsg.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/CPP/Src/Interface.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/CPP/Src/RanseMsg.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/sys/Src/delay.c
    ${CMAKE_CURRENT_SOURCE_DIR}/sys/Src/sys.c
    ${CMAKE_CURRENT_SOURCE_DIR}/sys/Src/usart.c

    # GUI
    ${CMAKE_CURRENT_SOURCE_DIR}/User/GUI/Src/BootScreen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/User/GUI/Src/ProgramScreen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/User/GUI/Src/MonitorScreen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/User/GUI/Src/RunningScreen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/User/GUI/Src/SettingScreen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/User/GUI/Src/HistoryScreen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/User/GUI/Src/Root1Screen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/User/GUI/Src/Root2Screen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/User/GUI/Src/StepDetailScreen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/User/GUI/Src/StepSettingScreen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/User/GUI/Src/ReagentScreen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/User/GUI/Src/PlungerPumpScreen.cpp
    
    
    # BSP层
    ${CMAKE_CURRENT_SOURCE_DIR}/User/BSP/Src/DigitalInput.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/User/BSP/Src/FluidPath.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/User/BSP/Src/tim.cpp
    
    # MID层
    ${CMAKE_CURRENT_SOURCE_DIR}/User/MID/Src/DI_fsm.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/User/MID/Src/MotorReset_fsm.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/User/MID/Src/PlungerPump.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/User/MID/Src/InOutVat.cpp
    
    # APP层
    ${CMAKE_CURRENT_SOURCE_DIR}/User/APP/Src/DI_control.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/User/APP/Src/MotorReset.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/User/APP/Src/TempControl.cpp
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
    ${CMAKE_CURRENT_SOURCE_DIR}/CPP/Inc
    ${CMAKE_CURRENT_SOURCE_DIR}/sys/Inc
    ${CMAKE_CURRENT_SOURCE_DIR}/User/BSP/Inc
    ${CMAKE_CURRENT_SOURCE_DIR}/User/MID/Inc
    ${CMAKE_CURRENT_SOURCE_DIR}/User/APP/Inc
    ${CMAKE_CURRENT_SOURCE_DIR}/User/GUI/Inc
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
