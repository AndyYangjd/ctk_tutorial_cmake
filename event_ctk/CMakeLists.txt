cmake_minimum_required(VERSION 3.15)
project(event_ctk)

add_executable(event_ctk main.cpp)
target_link_libraries(event_ctk
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
        CTKCore
        CTKPluginFramework
)

set_target_properties(event_ctk PROPERTIES
        ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

install(TARGETS event_ctk
        BUNDLE DESTINATION .
        LIBRARY DESTINATION lib
        RUNTIME DESTINATION bin
)