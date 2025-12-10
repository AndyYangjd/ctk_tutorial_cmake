cmake_minimum_required(VERSION 3.15)
project(hello_ctk)

add_executable(hello_ctk main.cpp)
target_link_libraries(hello_ctk
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        CTKCore
        CTKPluginFramework
)

set_target_properties(hello_ctk PROPERTIES
        ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

install(TARGETS hello_ctk
        BUNDLE DESTINATION .
        LIBRARY DESTINATION lib
        RUNTIME DESTINATION bin
)