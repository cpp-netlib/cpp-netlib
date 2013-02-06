# Copyright (c) Bartosz Taczala
# Distributed under the Boost Software License, Version 1.0.
# (See accompanying file LICENSE_1_0.txt or copy at
# http://www.boost.org/LICENSE_1_0.txt)

# Locate cpp netlib library
# This module defines
# CPPNETLIB_FOUND
# CPPNETLIB_LIBRARIES
# CPPNETLIB_INCLUDE_DIR

FIND_PATH(CPPNETLIB_INCLUDE_DIR network/version.hpp network/message.hpp
    HINTS
    ${CPPNETLIB_ROOT}
    $ENV{CPPNETLIB_ROOT}
    PATH_SUFFIXES include
    PATHS
    ~/Library/Frameworks
    /Library/Frameworks
    /usr/local
    /usr
)

SET(CPPNETLIBRARIES cppnetlib-http-client cppnetlib-http-client-connections cppnetlib-constants
    cppnetlib-http-message-wrappers cppnetlib-http-message cppnetlib-message-directives
    cppnetlib-message-wrappers cppnetlib-message cppnetlib-uri cppnetlib-logging)

FOREACH(onelibrary ${CPPNETLIBRARIES})

message(STATUS "Searching for ${onelibrary}")
    set(cppnetlib_${onelibrary})
    FIND_LIBRARY(cppnetlib_${onelibrary}
        NAMES ${onelibrary}
        HINTS
        ${CPPNETLIB_ROOT}
        $ENV{CPPNETLIB_ROOT}
        PATH_SUFFIXES lib64 lib
        PATHS
        ~/Library/Frameworks
        /Library/Frameworks
        /usr/local
        /usr
    )

    if(cppnetlib_${onelibrary})
        message(STATUS "Found ${cppnetlib_${onelibrary}}")
        list(APPEND libs ${cppnetlib_${onelibrary}} )
    else()
        message(STATUS "Library cppnetlib-constants was not found")
    endif()

ENDFOREACH()

set(CPPNETLIB_LIBRARIES ${libs})


INCLUDE(FindPackageHandleStandardArgs)
# handle the QUIETLY and REQUIRED arguments and set LOG4CPLUS_FOUND to TRUE if
# all listed variables are TRUE
FIND_PACKAGE_HANDLE_STANDARD_ARGS(CppNetLib DEFAULT_MSG CPPNETLIB_LIBRARIES CPPNETLIB_INCLUDE_DIR)

MARK_AS_ADVANCED(CPPNETLIB_INCLUDE_DIR CPPNETLIB_LIBRARIES )
