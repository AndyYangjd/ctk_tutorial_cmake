cmake_minimum_required(VERSION 3.15)
project(event_listener)

add_executable(event_listener
        main.cpp
        event_listener.cpp)
target_link_libraries(event_listener
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
        CTKCore
        CTKPluginFramework
)

set_target_properties(event_listener PROPERTIES
        ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

install(TARGETS event_listener
        BUNDLE DESTINATION .
        LIBRARY DESTINATION lib
        RUNTIME DESTINATION bin
)