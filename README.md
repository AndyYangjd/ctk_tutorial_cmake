# ctk_tutorial_cmake

This repo is a tutorial for CTK Plugin Framework, and the most of code is refer from https://github.com/myhhub/CTK-project.git.
Thanks a lot for this.

The main content contains below:

1. plugin framework test
2. admin test
3. plugin manager test

The characteristic and difference to other tutorial is below:

1. add the compiled share lib of releate CTK(win11, dll) with qt5.15
2. using CMake as the build system, not QMake

This repo is only tested in Qt-5.1.5.2 with CLion.

This repo is composed of several folder, and the short desp is below:

```txt
ctk_tutorial_cmake
|
|---3rdparty: the third party
|   |
|   |---ctk: the compiled shared ctk lib
|
|---hello_ctk: the hello world demo,which load and start the hello service and call the sayHello service
|---event_ctk: the eventAdmin demo, which test the plugin communications between blogmanager and blogeventhandler
|---event_listener: the service listener, which will register the framework/plug/service/ callback function
|---service_tracker: test the org.mydomain.log and org.mydomain.login plugins, which will call login service.
|
|---plugins: all plugins which will be called
|   |
|   |---org.mydomain.servicehello: the seriver provider which support sayHell serivce
|   |
|   |---org.mydomain.blogeventhandler: the event subscriber which is map to blogmanager
|   |---org.mydomain.blogmanager: the event publisher which the info generator
|   |---org.mydomain.blogeventhandlerusingslots: the event subscriber with Qt-Slots which is map to blogmanager
|   |---org.mydomain.blogmanagerusingsignals: the event publisher with Qt-Signals which the info generator
|   |
|   |---org.mydomain.log: the log plugin which suppply the log-service
|   |---org.mydomain.login: supply the login serivce which depends on log-serivce
|
```

Compile command is below:

```powershell
cmake -S . -B build -DCMAKE_INSTALL_PREFIX="$PWD/install"

cmake --build build --config Debug

cmake --install build --config Debug --prefix "$PWD/install"
```

