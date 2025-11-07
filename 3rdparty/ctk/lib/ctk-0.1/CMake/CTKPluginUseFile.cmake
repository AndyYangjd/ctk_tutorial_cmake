# List all plugins
set(CTK_PLUGIN_LIBRARIES org_commontk_eventadmin)

if(NOT CTK_PLUGIN_LIBRARIES_set)
  set_property(GLOBAL APPEND PROPERTY CTK_PLUGIN_LIBRARIES_VARS CTK_PLUGIN_LIBRARIES)
  set(CTK_PLUGIN_LIBRARIES_set 1)
endif()

# Plugin specific include directories

set(org_commontk_eventadmin_INCLUDE_DIRS "C:/clion_ws/CTK/Plugins/org.commontk.eventadmin;C:/clion_ws/CTK/build/CTK-build/Plugins/org.commontk.eventadmin;C:/clion_ws/CTK/build/CTK-build;C:/clion_ws/CTK/Libs/PluginFramework;C:/clion_ws/CTK/build/CTK-build/Libs/PluginFramework;C:/clion_ws/CTK/Libs/Core;C:/clion_ws/CTK/build/CTK-build/Libs/Core")

# Plugin specific library directories

set(org_commontk_eventadmin_LIBRARY_DIRS "")
