# Copyright (c) Glyn Matthews 2012.
# Distributed under the Boost Software License, Version 1.0.
# (See accompanying file LICENSE_1_0.txt or copy at
# http://www.boost.org/LICENSE_1_0.txt)

# Include files of this component.
include_directories(include)

# Library building
set(CPP-NETLIB_CONCURRENCY_SRCS src/thread_pool.cpp)
add_library(cppnetlib-concurrency ${CPP-NETLIB_CONCURRENCY_SRCS})
target_link_libraries(cppnetlib-concurrency ${Boost_SYSTEM_LIBRARY} ${CMAKE_THREAD_LIBS_INIT})
set_source_files_properties(${CPP-NETLIB_CONCURRENCY_SRCS}
    PROPERTIES COMPILE_FLAGS ${CPP-NETLIB_CXXFLAGS})
    
set_target_properties(cppnetlib-concurrency PROPERTIES
    SOVERSION ${CPP-NETLIB_SOVERSION}
    VERSION ${CPP-NETLIB_VERSION}
)

# Test building
if(CPP-NETLIB_BUILD_TESTS)
  enable_testing()
  set_source_files_properties(test/thread_pool_test.cpp
      PROPERTIES COMPILE_FLAGS "-Wall")
  add_executable(cpp-netlib-thread_pool_test test/thread_pool_test.cpp)
  target_link_libraries(cpp-netlib-thread_pool_test
    cppnetlib-concurrency
    ${Boost_LIBRARIES}
    ${CMAKE_THREAD_LIBS_INIT})
  set_target_properties(cpp-netlib-thread_pool_test
    PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CPP-NETLIB_BINARY_DIR}/tests)
  add_test(cpp-netlib-thread_pool_test ${CPP-NETLIB_BINARY_DIR}/tests/cpp-netlib-thread_pool_test)
endif(CPP-NETLIB_BUILD_TESTS)

include(install.cmake)