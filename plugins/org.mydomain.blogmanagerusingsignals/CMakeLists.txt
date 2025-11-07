project(org_mydomain_blogmanagerusingsignals)

set(PLUGIN_export_directive "org_mydomain_blogmanagerusingsignals_EXPORT")

set(PLUGIN_SRCS
        ${CMAKE_CURRENT_SOURCE_DIR}/blog_manager_using_signals.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/blog_manager_using_signals_activator.cpp
)

set(PLUGIN_MOC_SRCS
        ${CMAKE_CURRENT_SOURCE_DIR}/blog_manager_using_signals_activator.h
        ${CMAKE_CURRENT_SOURCE_DIR}/blog_manager_using_signals.h
)

set(PLUGIN_UI_FORMS
)

set(PLUGIN_resources
)

#Compute the plugin dependencies
ctkFunctionGetTargetLibraries(PLUGIN_target_libraries)

ctkMacroBuildPlugin(
  NAME ${PROJECT_NAME}
  EXPORT_DIRECTIVE ${PLUGIN_export_directive}
  SRCS ${PLUGIN_SRCS}
  MOC_SRCS ${PLUGIN_MOC_SRCS}
  UI_FORMS ${PLUGIN_UI_FORMS}
  RESOURCES ${PLUGIN_resources}
  TARGET_LIBRARIES ${PLUGIN_target_libraries}
)
