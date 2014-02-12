# Copyright (c) Dean Michael Berris 2010.
# Copyright (c) Glyn Matthews 2013.
# Distributed under the Boost Software License, Version 1.0.
# (See accompanying file LICENSE_1_0.txt or copy at
# http://www.boost.org/LICENSE_1_0.txt)

include_directories(
  ${CPP-NETLIB_SOURCE_DIR}/config/src
  ${CPP-NETLIB_SOURCE_DIR}/uri/src
  ${CPP-NETLIB_SOURCE_DIR}/logging/src
  ${CPP-NETLIB_SOURCE_DIR}/http/src
  ${CPP-NETLIB_SOURCE_DIR})
if (OPENSSL_FOUND)
  include_directories(${OPENSSL_INCLUDE_DIR})
endif (OPENSSL_FOUND)

set( CPP-NETLIB_LOGGING_LIB "" )
if( NOT CPP-NETLIB_DISABLE_LOGGING AND NOT CPP-NETLIB_BUILD_SINGLE_LIB)
  set( CPP-NETLIB_LOGGING_LIB network-logging )
endif()

set(EXAMPLES
  simple_wget
  read_headers
  )

foreach(example ${EXAMPLES})
  add_executable(${example} ${example}.cpp)
  target_link_libraries(${example}
    network-uri
    network-http-v2-client
    ${Boost_LIBRARIES}
    ${ICU_LIBRARIES} ${ICU_I18N_LIBRARIES}
    ${CMAKE_THREAD_LIBS_INIT}
    )
endforeach(example)

if(CPP-NETLIB_BUILD_TESTS)
  add_test(read_headers read_headers http://www.google.com)
  set(download_url http://upload.wikimedia.org/wikipedia/meta/0/08/)
  set(download_file Wikipedia-logo-v2_1x.png)
  add_test(simple_wget simple_wget ${download_url}/${download_file})
  if(OPENSSL_FOUND)
    add_test(read_headers_https read_headers https://www.google.com)
    set(download_url https://github.com/cpp-netlib/cpp-netlib/archive)
    set(download_file cpp-netlib-0.10.1.tar.gz)
    add_test(simple_wget_https simple_wget ${download_url}/${download_file})
  endif()
endif()
