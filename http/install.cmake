# Copyright (c) Wojciech Kordalski 2013.
# Distributed under the Boost Software License, Version 1.0.
# (See accompanying file LICENSE_1_0.txt or copy at
# http://www.boost.org/LICENSE_1_0.txt)

set(CPPNETLIB_HTTP_TARGETS cppnetlib-http-message cppnetlib-http-message-wrappers cppnetlib-http-client-connections cppnetlib-http-client cppnetlib-constants)

install(TARGETS ${CPPNETLIB_HTTP_TARGETS}
    EXPORT cppnetlib-depends
    LIBRARY DESTINATION "${INSTALL_LIB_DIR}" COMPONENT lib
    ARCHIVE DESTINATION "${INSTALL_LIB_DIR}" COMPONENT dev
)

install(DIRECTORY include/network DESTINATION "${INSTALL_INC_DIR}/boost" COMPONENT http-dev)
configure_file(CppNetlib-http-Configure.cmake.in "${PROJECT_BINARY_DIR}/CppNetlib-http-Configure.cmake" @ONLY)
install(FILES "${PROJECT_BINARY_DIR}/CppNetlib-http-Configure.cmake" DESTINATION "${INSTALL_CMAKE_DIR}" COMPONENT dev)