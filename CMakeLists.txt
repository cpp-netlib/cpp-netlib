#            Copyright (c) Dean Michael Berris 2010.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

cmake_minimum_required(VERSION 2.8)
project(CPP-NETLIB)

option (BOOST_DYN_LINK
  "Build the project using dynamic linking for the boost testing libs"
  OFF)
option (BUILD_TESTS
  "Build the project tests"
  ON)
option (BUILD_EXAMPLES,
  "Build the project examples"
  ON)

if (BOOST_DYN_LINK)
  message ("Linking boost testing libs dynamically...")
  add_definitions(-DBOOST_TEST_DYN_LINK)
elseif (BOOST_DYN_LINK)
  set(Boost_USE_STATIC_LIBS ON)
endif(BOOST_DYN_LINK)

set(Boost_USE_MULTI_THREADED ON)
find_package( Boost 1.45.0 REQUIRED system regex date_time thread filesystem program_options )
find_package( OpenSSL )
find_package( Threads )

if (BUILD_EXAMPLES)
    find_package( Boost 1.45.0 REQUIRED chrono)
endif(BUILD_EXAMPLES)
if (BUILD_TESTS)
    find_package( Boost 1.45.0 REQUIRED unit_test_framework)
endif(BUILD_TESTS)

set(CMAKE_VERBOSE_MAKEFILE true)

if (CMAKE_BUILD_TYPE MATCHES Debug)
    add_definitions(-DBOOST_NETWORK_DEBUG)
endif()

if (OPENSSL_FOUND)
    add_definitions(-DBOOST_NETWORK_ENABLE_HTTPS)
    include_directories(${OPENSSL_INCLUDE_DIR})
endif()

if (${CMAKE_CXX_COMPILER_ID} MATCHES GNU)
  set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall")
endif()

if (Boost_FOUND)
    if (MSVC)
      add_definitions(-D_SCL_SECURE_NO_WARNINGS)
    endif(MSVC)
    if (WIN32)
      add_definitions(-D_WIN32_WINNT=0x0501)
    endif(WIN32)
    include_directories(${Boost_INCLUDE_DIRS})
    enable_testing()
    add_subdirectory(libs/network/src)
    if (BUILD_TESTS)
      add_subdirectory(libs/network/test)
      if (NOT MSVC)
        add_subdirectory(libs/mime/test)
      endif(NOT MSVC)
    endif(BUILD_TESTS)
    if (BUILD_EXAMPLES)
      add_subdirectory(libs/network/example)
    endif(BUILD_EXAMPLES)
endif(Boost_FOUND)

if (MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /bigobj")
endif()

enable_testing()
