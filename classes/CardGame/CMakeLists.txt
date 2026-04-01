cmake_minimum_required(VERSION 3.10)
project(CardGame)

set(CMAKE_CXX_STANDARD 11)

# ---- cocos2d-x 引擎路径 ----
set(COCOS2DX_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/cocos2d)

# ---- 编译选项 ----
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11 -Wno-deprecated-declarations -Wno-reorder -Wno-invalid-offsetof -fPIC -g -Wall")

add_definitions(-DCC_USE_JPEG=1 -DCC_USE_PNG=1 -DCC_USE_TIFF=1 -DCC_USE_NAVMESH=1 -DCOCOS2D_DEBUG=1 -DLINUX)

# ---- 项目源文件 ----
set(GAME_SOURCES
    Classes/AppDelegate.cpp
    Classes/configs/loaders/LevelConfigLoader.cpp
    Classes/controllers/GameController.cpp
    Classes/controllers/PlayFieldController.cpp
    Classes/controllers/StackController.cpp
    Classes/managers/UndoManager.cpp
    Classes/models/CardModel.cpp
    Classes/models/GameModel.cpp
    Classes/models/UndoModel.cpp
    Classes/services/GameModelFromLevelGenerator.cpp
    Classes/services/MatchService.cpp
    Classes/utils/CardStringUtils.cpp
    Classes/views/CardView.cpp
    Classes/views/GameView.cpp
    Classes/views/PlayFieldView.cpp
    Classes/views/StackView.cpp
    proj.linux/main.cpp
)

# ---- 头文件搜索路径 ----
include_directories(
    ${COCOS2DX_ROOT}
    ${COCOS2DX_ROOT}/cocos
    ${COCOS2DX_ROOT}/deprecated
    ${COCOS2DX_ROOT}/cocos/platform
    ${COCOS2DX_ROOT}/extensions
    ${COCOS2DX_ROOT}/external
    ${COCOS2DX_ROOT}/external/glfw3/include/linux
    ${COCOS2DX_ROOT}/cocos/audio/include
    $ENV{HOME}/.local/include
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/configs/loaders
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/configs/models
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/models
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/views
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/controllers
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/managers
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/services
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/utils
)

# ---- 可执行文件 ----
add_executable(${PROJECT_NAME} ${GAME_SOURCES})

set(EXECUTABLE_OUTPUT_PATH ${CMAKE_BINARY_DIR}/bin/Debug/CardGame)

# ---- 使用预编译的引擎库 ----
set(ENGINE_LIB_DIR ${CMAKE_BINARY_DIR}/lib)

target_link_libraries(${PROJECT_NAME}
    ${ENGINE_LIB_DIR}/libcocos2d.a
    GL GLU
    $ENV{HOME}/.local/lib/libGLEW.a
    ${COCOS2DX_ROOT}/external/glfw3/prebuilt/linux/libglfw3.a
    ${COCOS2DX_ROOT}/external/linux-specific/fmod/prebuilt/64-bit/libfmod.so
    fontconfig freetype
    /usr/lib/x86_64-linux-gnu/libgtk-3.so.0
    /usr/lib/x86_64-linux-gnu/libgdk-3.so.0
    /usr/lib/x86_64-linux-gnu/libglib-2.0.so.0
    ${COCOS2DX_ROOT}/external/sqlite3/libraries/linux/libsqlite3.a
    ${ENGINE_LIB_DIR}/libunzip.a
    ${ENGINE_LIB_DIR}/libtinyxml2.a
    ${ENGINE_LIB_DIR}/libflatbuffers.a
    ${ENGINE_LIB_DIR}/libxxhash.a
    z
    ${COCOS2DX_ROOT}/external/freetype2/prebuilt/linux/64-bit/libfreetype.a
    ${COCOS2DX_ROOT}/external/websockets/prebuilt/linux/64-bit/libwebsockets.a
    /usr/lib/x86_64-linux-gnu/libcurl.so.4
    ${COCOS2DX_ROOT}/external/openssl/prebuilt/linux/64-bit/libssl.a
    ${COCOS2DX_ROOT}/external/openssl/prebuilt/linux/64-bit/libcrypto.a
    ${COCOS2DX_ROOT}/external/jpeg/prebuilt/linux/64-bit/libjpeg.a
    ${COCOS2DX_ROOT}/external/webp/prebuilt/linux/64-bit/libwebp.a
    ${COCOS2DX_ROOT}/external/tiff/prebuilt/linux/64-bit/libtiff.a
    png
    ${COCOS2DX_ROOT}/external/chipmunk/prebuilt/linux/64-bit/libchipmunk.a
    ${COCOS2DX_ROOT}/external/bullet/prebuilt/linux/64-bit/libBulletDynamics.a
    ${COCOS2DX_ROOT}/external/bullet/prebuilt/linux/64-bit/libBulletCollision.a
    ${COCOS2DX_ROOT}/external/bullet/prebuilt/linux/64-bit/libBulletMultiThreaded.a
    ${COCOS2DX_ROOT}/external/bullet/prebuilt/linux/64-bit/libLinearMath.a
    ${COCOS2DX_ROOT}/external/bullet/prebuilt/linux/64-bit/libMiniCL.a
    ${ENGINE_LIB_DIR}/librecast.a
    dl X11 Xi Xrandr
    /usr/lib/x86_64-linux-gnu/libXxf86vm.so.1
    /usr/lib/x86_64-linux-gnu/libXinerama.so.1
    /usr/lib/x86_64-linux-gnu/libXcursor.so.1
    rt m
)

# ---- 复制资源 ----
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_CURRENT_SOURCE_DIR}/Resources
    ${EXECUTABLE_OUTPUT_PATH}/Resources
)
