project(libms CXX ASM)

add_library(libms OBJECT
  include/libms.h

  src/lms_Binary.cpp
  src/lms_Internal.h
  src/lms_Memory.cpp
  src/lms_Message.cpp
)

target_compile_options(libms PRIVATE -fno-exceptions)
target_compile_options(libms PRIVATE -fno-strict-aliasing)
target_include_directories(libms PUBLIC include/)
