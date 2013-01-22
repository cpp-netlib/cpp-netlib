# Copyright (c) Dean Michael Berris 2010.
# Copyright (c) Google, Inc. 2012.
# Distributed under the Boost Software License, Version 1.0.
# (See accompanying file LICENSE_1_0.txt or copy at
# http://www.boost.org/LICENSE_1_0.txt)

cmake_minimum_required(VERSION 2.8)
project(CPP-NETLIB)

################################################################################
#
# Configuration options
#

option( CPP-NETLIB_BUILD_TESTS "Build the unit tests." ON )
option( CPP-NETLIB_BUILD_EXAMPLES "Build the examples using cpp-netlib." ON )
option( CPP-NETLIB_ALWAYS_LOGGING "Allow cpp-netlib to log debug messages even in non-debug mode." OFF )
option( CPP-NETLIB_DISABLE_LOGGING "Disable logging definitely, no logging code will be generated or compiled." OFF )

# Logging checking
if(CPP-NETLIB_ALLWAYS_LOGGING)
  set(CPP-NETLIB_DO_LOGGING 1)
else(CPP-NETLIB_ALLWAYS_LOGGING)
  if(CMAKE_BUILD_TYPE MATCHES Debug)
    set(CPP-NETLIB_DO_LOGGING 1)
  else(CMAKE_BUILD_TYPE MATCHES Debug)
    set(CPP-NETLIB_DO_LOGGING 0)
  endif(CMAKE_BUILD_TYPE MATCHES Debug)
endif(CPP-NETLIB_ALLWAYS_LOGGING)

if(CPP-NETLIB_DISABLE_LOGGING)
  set(CPP-NETLIB_DO_LOGGING 0)
endif(CPP-NETLIB_DISABLE_LOGGING)

### INSTALATION DIRECTORIES
set(INSTALL_LIB_DIR lib CACHE PATH "Installation directory for library")
set(INSTALL_INC_DIR include CACHE PATH "Installation directory for header files")
set(INSTALL_DOC_DIR share/doc CACHE PATH "Installation directory for documentation files")
if(WIN32 AND NOT CYGWIN)
  set(DEF_INSTALL_CMAKE_DIR CMake)
else()
  set(DEF_INSTALL_CMAKE_DIR lib/CMake/cppnetlib)
endif()
set(INSTALL_CMAKE_DIR ${DEF_INSTALL_CMAKE_DIR} CACHE PATH "Installation directory for CMake files")

foreach(p LIB BIN INC CMAKE)
  set(var INSTALL_${p}_DIR)
  if(NOT IS_ABSOLUTE "${${var}}")
    set(${var} "${CMAKE_INSTALL_PREFIX}/${${var}}")
  endif()
endforeach()

################################################################################
#
# Version setting
#
set(CPP-NETLIB_MAJOR_VERSION 1)
set(CPP-NETLIB_MINOR_VERSION 0)
set(CPP-NETLIB_PATCH_VERSION 0)
set(CPP-NETLIB_STATE_VERSION "alpha")
set(CPP-NETLIB_SOVERSION
  ${CPP-NETLIB_MAJOR_VERSION}
)
set(CPP-NETLIB_VERSION
  ${CPP-NETLIB_MAJOR_VERSION}.${CPP-NETLIB_MINOR_VERSION}.${CPP-NETLIB_PATCH_VERSION}
)
set(CPP-NETLIB_FULL_VERSION ${CPP-NETLIB_VERSION}-${CPP-NETLIB_STATE_VERSION})

################################################################################
#
# Boost libraries and others
#

set(CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR})
find_package( ICU )

if(BUILD_SHARED_LIBS)
  set(Boost_USE_STATIC_LIBS OFF)
else()
  set(Boost_USE_STATIC_LIBS ON)
endif()
set(Boost_USE_MULTITHREADED ON)
if(CPP-NETLIB_BUILD_TESTS)
  set(Boost_COMPONENTS unit_test_framework system regex date_time filesystem program_options )
else()
  set(Boost_COMPONENTS system regex date_time filesystem program_options )
endif()
find_package( Boost 1.51 REQUIRED ${Boost_COMPONENTS} )
find_package( OpenSSL )
find_package( Threads )
set(CMAKE_VERBOSE_MAKEFILE false)

if(CMAKE_BUILD_TYPE MATCHES Debug)
  add_definitions(-DNETWORK_DEBUG)
endif()

if (OPENSSL_FOUND)
  add_definitions(-DNETWORK_ENABLE_HTTPS)
  include_directories(${OPENSSL_INCLUDE_DIR})
endif()

if(MSVC)
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /bigobj")
endif()

include(CheckCXX11.cmake)

if (${CMAKE_CXX_COMPILER_ID} MATCHES GNU)
  set(CPP-NETLIB_CXXFLAGS "-Wall -std=c++11")
elseif (${CMAKE_CXX_COMPILER_ID} MATCHES Clang)
  CHECK_CXX_COMPILER_FLAG(-std=c++11 HAVE_STD11)
  set(CPP-NETLIB_CXXFLAGS "-Wall -std=c++11 -stdlib=libc++")
endif()

message("C++ Compiler ID: ${CMAKE_CXX_COMPILER_ID}")
message("C++ Flags: ${CMAKE_CXX_FLAGS} link flags: ${CMAKE_CXX_LINK_FLAGS}")
if (Boost_FOUND)
  if (MSVC)
    add_definitions(-D_SCL_SECURE_NO_WARNINGS)
  endif(MSVC)
  if (WIN32)
    add_definitions(-D_WIN32_WINNT=0x0501)
  endif(WIN32)
  include_directories(${Boost_INCLUDE_DIRS})
endif(Boost_FOUND)

################################################################################
#
# Printing build options
#

message(STATUS "CPP-NETLIB options selected:")
message(STATUS "  CPP-NETLIB_BUILD_TESTS:       ${CPP-NETLIB_BUILD_TESTS}\t(Build the unit tests: ON, OFF)")
message(STATUS "  CPP-NETLIB_BUILD_EXAMPLES:    ${CPP-NETLIB_BUILD_EXAMPLES}\t(Build the examples using cpp-netlib: ON, OFF)")
message(STATUS "  CPP-NETLIB_ALWAYS_LOGGING:    ${CPP-NETLIB_ALWAYS_LOGGING}\t(Allow cpp-netlib to log debug messages even in non-debug mode: ON, OFF)")
message(STATUS "  CPP-NETLIB_DISABLE_LOGGING:   ${CPP-NETLIB_DISABLE_LOGGING}\t(Disable logging definitely, no logging code will be generated or compiled: ON, OFF)")
message(STATUS "CMake build options selected:")

################################################################################
#
# The code following this point is for the new directory structure
#

################################################################################
#
# GMock testing utility
#

if(CPP-NETLIB_BUILD_TESTS)
  enable_testing()
  if(MSVC11)
    add_definitions(-D_VARIADIC_MAX=10)
  endif(MSVC11)

  if(MSVC)
    set(gtest_force_shared_crt ON CACHE BOOL "Override gtest option.")
  endif(MSVC)

  # gmock automatically searches for gtest
  add_subdirectory(deps/gmock)

  set(GTEST_ROOT ${CPP-NETLIB_SOURCE_DIR}/deps/gtest)
  set(GTEST_FOUND ON)
  set(GTEST_INCLUDE_DIRS ${GTEST_ROOT}/include)
  set(GTEST_LIBRARIES gtest)
  set(GTEST_MAIN_LIBRARIES gtest_main)
  set(GTEST_BOTH_LIBRARIES ${GTEST_LIBRARIES} ${GTEST_MAIN_LIBRARIES})

  set(GMOCK_ROOT ${CPP-NETLIB_SOURCE_DIR}/deps/gmock)
  set(GMOCK_FOUND ON)
  set(GMOCK_INCLUDE_DIRS ${GTEST_INCLUDE_DIRS} {${GMOCK_DIR}/include)
  set(GMOCK_LIBRARIES {$GTEST_LIBRARIES} gmock)
  set(GMOCK_MAIN_LIBRARIES gmock_main)
  set(GMOCK_BOTH_LIBRARIES ${GMOCK_LIBRARIES} ${GMOCK_MAIN_LIBRARIES})
endif()

################################################################################
#
# Build configuration file
#

configure_file(config.hpp.in "${CMAKE_CURRENT_BINARY_DIR}/network/config.hpp" @ONLY)

################################################################################
#
# Building components
#

if( CPP-NETLIB_DISABLE_LOGGING )
  set( CPP-NETLIB_LOGGING_LIB )
else( CPP-NETLIB_DISABLE_LOGGING )
  set( CPP-NETLIB_LOGGING_LIB cppnetlib-logging )
endif()

include_directories(${PROJECT_BINARY_DIR})

add_subdirectory(uri)
add_subdirectory(message)
add_subdirectory(logging)
add_subdirectory(concurrency)
add_subdirectory(http)
#add_subdirectory(mime)

################################################################################
#
# Building examples
#

if(CPP-NETLIB_BUILD_EXAMPLES)
  add_subdirectory(contrib/http_examples)
endif()

################################################################################
#
# Installing library
#

# TODO: Installation scripts

install(DIRECTORY ${PROJECT_BINARY_DIR}/network DESTINATION "${INSTALL_INC_DIR}/boost" COMPONENT dev)
# TODO: INSTALL DOC

################################################################################
#
# Exporting package to cmake packaging system
#

# TODO: Exporting package to cmake
set(CPPNETLIB_EXPORT_TARGETS
    cppnetlib-concurrency
    cppnetlib-logging
    cppnetlib-message cppnetlib-message-directives cppnetlib-message-wrappers
    cppnetlib-http-message cppnetlib-http-message-wrappers cppnetlib-http-client-connections cppnetlib-http-client cppnetlib-constants
    cppnetlib-uri
    )
export(TARGETS ${CPPNETLIB_EXPORT_TARGETS} FILE "${PROJECT_BINARY_DIR}/CppNetlibLibraryDepends.cmake")

export(PACKAGE CppNetlib)

### CONFIGURE
file(RELATIVE_PATH CONF_REL_INCLUDE_DIR "${INSTALL_CMAKE_DIR}"
   "${INSTALL_INC_DIR}")
configure_file(CppNetlibConfig.cmake.in
  "${PROJECT_BINARY_DIR}/CppNetlibConfig.cmake" @ONLY)
configure_file(CppNetlibConfigVersion.cmake.in
  "${PROJECT_BINARY_DIR}/CppNetlibConfigVersion.cmake" @ONLY)

### INSTALL
install(FILES
  "${PROJECT_BINARY_DIR}/CppNetlibConfig.cmake"
  "${PROJECT_BINARY_DIR}/CppNetlibConfigVersion.cmake"
  DESTINATION "${INSTALL_CMAKE_DIR}" COMPONENT dev)

install(EXPORT cppnetlib-depends DESTINATION "${INSTALL_CMAKE_DIR}" COMPONENT dev)
