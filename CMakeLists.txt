cmake_minimum_required(VERSION 3.11)

set(CMAKE_AR     "$ENV{PSPDEV}/bin/psp-gcc-ar")
set(CMAKE_RANLIB "$ENV{PSPDEV}/bin/psp-gcc-ranlib")
set(CMAKE_NM     "$ENV{PSPDEV}/bin/psp-gcc-nm")

project(
  CheatDeviceRemastered
  VERSION 1.8.4 # v1.0h4
  DESCRIPTION "A Cheat Device for Grand Theft Auto Liberty & Vice City Stories for PlayStation Portable."
  HOMEPAGE_URL "http://cheatdevice.github.io/remastered"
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
  minIni
  StoriesRWSDK
  pspsystemctrl_user
  pspctrl
  pspmalloc
  psprtc
)


set(CURR_GCC_SPECS "${CMAKE_CURRENT_BINARY_DIR}/gcc-specs")

# We need to overwrite the gcc specs in order
# to not include useless libraries
# (e.g: inet stuff with -lpspnet_inet and -lpspnet_resolver)
# (yes PSPSDK should potentially include something like this instead of
# the prxspecs it currently has, but it is what it is)
file(WRITE "${CURR_GCC_SPECS}"

  # compiler-runtime libraries for GCC to manage
  "*libgcc:\n"

  # only need gcc
  "-lgcc\n"

  "\n"

  # libraries GCC will add automatically
  "*lib:\n" 

  # we'll include math, libansic and some general psp sdk stuff
  # really the bare minimum for this project
  "-lm -lansic -lpspmodinfo -lpspuser\n"
)

target_link_options(${PROJECT_NAME} PRIVATE
  -specs=${CURR_GCC_SPECS}
  -Wl,-q,-T${PSPDEV}/psp/sdk/lib/linkfile.prx
  ${PSPDEV}/psp/sdk/lib/prxexports.o
  -Wl,-zmax-page-size=128

  -Wl,-static
  -Wl,--gc-sections
)