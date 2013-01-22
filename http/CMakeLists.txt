# Copyright (c) Glyn Matthews 2012.
# Distributed under the Boost Software License, Version 1.0.
# (See accompanying file LICENSE_1_0.txt or copy at
# http://www.boost.org/LICENSE_1_0.txt)

################################################################################
#
# Library components building
#

include_directories(
  ${CPP-NETLIB_SOURCE_DIR}/uri/include
  ${CPP-NETLIB_SOURCE_DIR}/message/include
  ${CPP-NETLIB_SOURCE_DIR}/logging/include
  ${CPP-NETLIB_SOURCE_DIR}/http/include
  ${CPP-NETLIB_SOURCE_DIR})

if (OPENSSL_FOUND)
  include_directories(${OPENSSL_INCLUDE_DIR})
endif()

set(CPP-NETLIB_HTTP_MESSAGE_SRCS src/http/request.cpp src/http/response.cpp)
add_library(cppnetlib-http-message ${CPP-NETLIB_HTTP_MESSAGE_SRCS})
#add_dependencies(cppnetlib-http-message
#   ${Boost_LIBRARIES}
#  cppnetlib-message)
target_link_libraries(cppnetlib-http-message
  ${Boost_LIBRARIES}
  cppnetlib-message)
set_source_files_properties(${CPP-NETLIB_HTTP_MESSAGE_SRCS}
    PROPERTIES COMPILE_FLAGS ${CPP-NETLIB_CXXFLAGS})

set(CPP-NETLIB_HTTP_MESSAGE_WRAPPERS_SRCS src/http/message/wrappers.cpp)
add_library(cppnetlib-http-message-wrappers ${CPP-NETLIB_HTTP_MESSAGE_WRAPPERS_SRCS})
set_source_files_properties(${CPP-NETLIB_HTTP_MESSAGE_WRAPPERS_SRCS}
    PROPERTIES COMPILE_FLAGS ${CPP-NETLIB_CXXFLAGS})

#set(CPP-NETLIB_HTTP_SERVER_PARSERS_SRCS src/server_request_parsers_impl.cpp)
#add_library(cppnetlib-http-server-parsers ${CPP-NETLIB_HTTP_SERVER_PARSERS_SRCS})
#set_source_files_properties(${CPP-NETLIB_HTTP_SERVER_PARSERS_SRCS}
#    PROPERTIES COMPILE_FLAGS ${CPP-NETLIB_CXXFLAGS})
#
#set(CPP-NETLIB_HTTP_SERVER_SRCS
#    src/http/server_async_impl.cpp
#    src/http/server_options.cpp
#    src/http/server_socket_options_setter.cpp
#    src/http/server_sync_impl.cpp
#    )
#add_library(cppnetlib-http-server ${CPP-NETLIB_HTTP_SERVER_SRCS})
#target_link_libraries(cppnetlib-http-server
#  ${Boost_LIBRARIES}
#  ${CPP-NETLIB_LOGGING_LIB}
#  cppnetlib-constants
#  cppnetlib-uri
#  cppnetlib-message
#  cppnetlib-message-wrappers
#  cppnetlib-message-directives
#  cppnetlib-http-message
#  cppnetlib-http-message-wrappers
#  cppnetlib-http-server-parsers
#  cppnetlib-utils-thread_pool
#  )
#set_source_files_properties(${CPP-NETLIB_HTTP_SERVER_SRCS}
#    PROPERTIES COMPILE_FLAGS ${CPP-NETLIB_CXXFLAGS})

set(CPP-NETLIB_HTTP_CLIENT_CONNECTIONS_SRCS
    src/http/client_connections.cpp
    src/http/simple_connection_manager.cpp
    src/http/simple_connection_factory.cpp
    src/http/connection_delegate_factory.cpp
    src/http/client_resolver_delegate.cpp
    src/http/client_resolver_delegate_factory.cpp
    src/http/client_connection_delegates.cpp
    src/http/client_connection_factory.cpp
    src/http/client_async_resolver.cpp
    src/http/client_connection_normal.cpp)
add_library(cppnetlib-http-client-connections ${CPP-NETLIB_HTTP_CLIENT_CONNECTIONS_SRCS})
set_source_files_properties(${CPP-NETLIB_HTTP_CLIENT_CONNECTIONS_SRCS}
    PROPERTIES COMPILE_FLAGS ${CPP-NETLIB_CXXFLAGS})

set(CPP-NETLIB_HTTP_CLIENT_SRCS
    src/http/client.cpp)
add_library(cppnetlib-http-client ${CPP-NETLIB_HTTP_CLIENT_SRCS})
target_link_libraries(cppnetlib-http-client
  ${Boost_LIBRARIES}
  ${CPP-NETLIB_LOGGING_LIB}
  cppnetlib-constants
  cppnetlib-uri
  cppnetlib-message
  cppnetlib-message-wrappers
  cppnetlib-message-directives
  cppnetlib-http-message
  cppnetlib-http-message-wrappers
  cppnetlib-http-client-connections
  )

set_source_files_properties(${CPP-NETLIB_HTTP_CLIENT_SRCS}
    PROPERTIES COMPILE_FLAGS ${CPP-NETLIB_CXXFLAGS})

set(CPP-NETLIB_CONSTANTS_SRCS src/constants.cpp)
add_library(cppnetlib-constants ${CPP-NETLIB_CONSTANTS_SRCS})
set_source_files_properties(${CPP-NETLIB_CONSTANTS_SRCS}
    PROPERTIES COMPILE_FLAGS ${CPP-NETLIB_CXXFLAGS})

################################################################################
#
# Testing
#

include(test.cmake)

################################################################################
#
# Instalation
#

include(install.cmake)