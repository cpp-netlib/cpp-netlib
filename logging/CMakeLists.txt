# Copyright (c) Glyn Matthews 2012.
# Distributed under the Boost Software License, Version 1.0.
# (See accompanying file LICENSE_1_0.txt or copy at
# http://www.boost.org/LICENSE_1_0.txt)


if( CPP-NETLIB_ALWAYS_LOGGING )
  add_definitions( /D NETWORK_ENABLE_LOGGING )
endif()

if( NOT CPP-NETLIB_DISABLE_LOGGING )
  include_directories(include)

  set(CPP-NETLIB_LOGGING_SRCS src/logging.cpp)
  add_library(cppnetlib-logging ${CPP-NETLIB_LOGGING_SRCS})
  set_source_files_properties(${CPP-NETLIB_LOGGING_SRCS}
      PROPERTIES COMPILE_FLAGS ${CPP-NETLIB_CXXFLAGS})

  if(CPP-NETLIB_BUILD_TESTS)
    enable_testing()
    include_directories(${CPP-NETLIB_SOURCE_DIR}/uri/include)
    include_directories(${CPP-NETLIB_SOURCE_DIR}/message/include)
    include_directories(${CPP-NETLIB_SOURCE_DIR}/logging/include)

    if (Boost_FOUND)
      set(
        TESTS
        logging_log_record
        logging_custom_handler
        )
      foreach (test ${TESTS})
        if (${CMAKE_CXX_COMPILER_ID} MATCHES GNU)
          set_source_files_properties(test/${test}.cpp
              PROPERTIES COMPILE_FLAGS "-Wall")
        endif()
        add_executable(cpp-netlib-${test} test/${test}.cpp)
        add_dependencies(cpp-netlib-${test} cppnetlib-logging)
        target_link_libraries(cpp-netlib-${test}
          ${Boost_LIBRARIES} cppnetlib-logging)
        set_target_properties(cpp-netlib-${test}
          PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CPP-NETLIB_BINARY_DIR}/tests)
        add_test(cpp-netlib-${test}
          ${CPP-NETLIB_BINARY_DIR}/tests/cpp-netlib-${test})
      endforeach (test)
    endif()
  endif(CPP-NETLIB_BUILD_TESTS)

endif()

include(install.cmake)
