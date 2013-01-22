# Copyright (c) Glyn Matthews 2012.
# Distributed under the Boost Software License, Version 1.0.
# (See accompanying file LICENSE_1_0.txt or copy at
# http://www.boost.org/LICENSE_1_0.txt)

include_directories(
  ${CPP-NETLIB_SOURCE_DIR}/uri/include
  ${CPP-NETLIB_SOURCE_DIR}/message/include)

set(CPP-NETLIB_MESSAGE_SRCS src/message.cpp)
add_library(cppnetlib-message ${CPP-NETLIB_MESSAGE_SRCS})
target_link_libraries(cppnetlib-message cppnetlib-uri)
set_source_files_properties(${CPP-NETLIB_MESSAGE_SRCS}
    PROPERTIES COMPILE_FLAGS ${CPP-NETLIB_CXXFLAGS})

set(CPP-NETLIB_MESSAGE_DIRECTIVES_SRCS src/directives.cpp)
add_library(cppnetlib-message-directives ${CPP-NETLIB_MESSAGE_DIRECTIVES_SRCS})
set_source_files_properties(${CPP-NETLIB_MESSAGE_DIRECTIVES_SRCS}
    PROPERTIES COMPILE_FLAGS ${CPP-NETLIB_CXXFLAGS})

set(CPP-NETLIB_MESSAGE_WRAPPERS_SRCS src/wrappers.cpp)
add_library(cppnetlib-message-wrappers ${CPP-NETLIB_MESSAGE_WRAPPERS_SRCS})
set_source_files_properties(${CPP-NETLIB_MESSAGE_WRAPPERS_SRCS}
    PROPERTIES COMPILE_FLAGS ${CPP-NETLIB_CXXFLAGS})


if(CPP-NETLIB_BUILD_TESTS)
  enable_testing()
  
  include_directories(
    ${CPP-NETLIB_SOURCE_DIR}/uri/include
    ${CPP-NETLIB_SOURCE_DIR}/message/include)

  if (Boost_FOUND)
    set(
      TESTS
      message_test
      message_transform_test
      )
    foreach (test ${TESTS})
      if (${CMAKE_CXX_COMPILER_ID} MATCHES GNU)
        set_source_files_properties(test/${test}.cpp
            PROPERTIES COMPILE_FLAGS "-Wall")
      endif()
      add_executable(cpp-netlib-${test} test/${test}.cpp)
      target_link_libraries(cpp-netlib-${test}
        ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY} ${Boost_SYSTEM_LIBRARY} ${CMAKE_THREAD_LIBS_INIT} cppnetlib-uri cppnetlib-message cppnetlib-message-directives cppnetlib-message-wrappers)
      if (OPENSSL_FOUND)
        target_link_libraries(cpp-netlib-${test} ${OPENSSL_LIBRARIES})
      endif()
      set_target_properties(cpp-netlib-${test}
        PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CPP-NETLIB_BINARY_DIR}/tests)
      add_test(cpp-netlib-${test}
        ${CPP-NETLIB_BINARY_DIR}/tests/cpp-netlib-${test})
    endforeach (test)
  endif (Boost_FOUND)

endif(CPP-NETLIB_BUILD_TESTS)

include(install.cmake)
