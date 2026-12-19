cmake_minimum_required(VERSION 3.11)

set(CMAKE_AR     "$ENV{PSPDEV}/bin/psp-gcc-ar")
set(CMAKE_RANLIB "$ENV{PSPDEV}/bin/psp-gcc-ranlib")
set(CMAKE_NM     "$ENV{PSPDEV}/bin/psp-gcc-nm")

project(
  CheatDeviceRemastered
  VERSION 1.8.4 # v1.0h4
  DESCRIPTION "A Cheat Device for Grand Theft Auto Liberty & Vice City Stories for PlayStation Portable."
  HOMEPAGE_URL "http://cheatdeviceremastered.com"
  LANGUAGES C ASM
)

# Include PSPSDK CMake stuff
include("$ENV{PSPDEV}/psp/share/pspdev.cmake")

set(PROJECT_AUTHOR "Freakler")

# Versioning stuff
set(PROJECT_VERSION "v1.0h4")

set(CMAKE_C_FLAGS_RELEASE     "")
set(CMAKE_C_FLAGS_MINSIZEREL  "")
set(CMAKE_C_FLAGS_DEBUG       "")

add_compile_options(
  -Os
  -G0
  
  -mtune=mips32r2
  
  -ffunction-sections
  -fdata-sections
  
  -flto=auto
  -ffat-lto-objects
  
  -msingle-float
  -mno-check-zero-division
  
  -fshort-wchar
  -fsingle-precision-constant
  -fno-pic
  -fno-asynchronous-unwind-tables
  -fno-unwind-tables
  -fno-stack-protector
  -fno-math-errno
)

add_definitions(-DNDEBUG -DINI_READONLY -DINI_ANSIONLY -DINI_REAL=float)

add_subdirectory(lib/minIni-PSP)
add_subdirectory(lib/StoriesRWSDK)
add_subdirectory(src)

# Get version info from cmake to project
configure_file(
  src/versioning.h.in
  ${CMAKE_CURRENT_BINARY_DIR}/versioning.h
  @ONLY # Only replace vars with this "@syntax@"
)

add_prx_module(${PROJECT_NAME} ${MAIN_SOURCES})

set_target_properties(${PROJECT_NAME} PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
  LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
  ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/archive"
  C_STANDARD 23
  C_STANDARD_REQUIRED ON
)

target_include_directories(${PROJECT_NAME} PRIVATE
  include
  ${CMAKE_CURRENT_BINARY_DIR}
)

target_compile_options(${PROJECT_NAME} PRIVATE
  -mpreferred-stack-boundary=4 # fix annoying unaligned crashes with gta

  -Wall
  -Wextra
  -Werror
  -Wno-unused-function
  -Wno-unused-const-variable
  -Wno-unused-parameter
  -Wno-unused-variable
)

target_link_libraries(${PROJECT_NAME} PRIVATE
  ansic
  minIni
  StoriesRWSDK
  pspsystemctrl_user
  pspctrl
  pspmalloc
)

target_link_options(${PROJECT_NAME} PRIVATE
  -specs=${PSPDEV}/psp/sdk/lib/prxspecs
  -Wl,-q,-T${PSPDEV}/psp/sdk/lib/linkfile.prx
  ${PSPDEV}/psp/sdk/lib/prxexports.o
  -Wl,-zmax-page-size=128

  -Wl,-static
  -Wl,--gc-sections
)