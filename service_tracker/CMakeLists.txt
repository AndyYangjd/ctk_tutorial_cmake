cmake_minimum_required(VERSION 3.15)
project(service_tracker)

add_executable(service_tracker main.cpp)
target_link_libraries(service_tracker
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        CTKCore
        CTKPluginFramework
)

set_target_properties(service_tracker PROPERTIES
        ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

install(TARGETS service_tracker
        BUNDLE DESTINATION .
        LIBRARY DESTINATION lib
        RUNTIME DESTINATION bin
)