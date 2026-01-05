cmake_minimum_required(VERSION 3.10)
project(MySciterApp)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. 获取绝对路径
get_filename_component(SCITER_SDK_ABS "${CMAKE_CURRENT_SOURCE_DIR}/sdks/sciter-js-sdk" ABSOLUTE)
set(SCITER_SDK "${SCITER_SDK_ABS}")

# 2. macOS 特定设置
if(APPLE)
    # 设置 macOS 部署目标
    set(CMAKE_OSX_DEPLOYMENT_TARGET "10.13" CACHE STRING "Minimum OS X version")
    
    # 启用 PIC (Position Independent Code)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fPIC")
endif(APPLE)

# 3. 包含头文件
include_directories(${SCITER_SDK}/include)

# 4. 添加源文件
add_executable(${PROJECT_NAME} src/main.cpp ${SCITER_SDK}/include/sciter-main.cpp)

# 5. 平台差异化配置
if(WIN32)
    # Windows 链接库
    target_link_libraries(${PROJECT_NAME} ${SCITER_SDK}/bin/windows/x64/sciter.lib)
    # 自动拷贝 dll 到 exe 目录
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy "${SCITER_SDK}/bin/windows/x64/sciter.dll" $<TARGET_FILE_DIR:${PROJECT_NAME}>)
        
elseif(APPLE)
    # macOS 链接库
    target_link_libraries(${PROJECT_NAME} ${SCITER_SDK}/bin/macosx/libsciter.dylib)
    
    # 自动拷贝 dylib 到 app 目录并修复 install name
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy "${SCITER_SDK}/bin/macosx/libsciter.dylib" $<TARGET_FILE_DIR:${PROJECT_NAME}>
        COMMAND install_name_tool -change /usr/local/lib/libsciter.dylib @loader_path/libsciter.dylib $<TARGET_FILE:${PROJECT_NAME}>
        COMMAND install_name_tool -id @loader_path/libsciter.dylib $<TARGET_FILE_DIR:${PROJECT_NAME}>/libsciter.dylib
        # 复制 UI 文件到 build 目录
        COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:${PROJECT_NAME}>/ui
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/ui" $<TARGET_FILE_DIR:${PROJECT_NAME}>/ui
        # 剥离调试符号以减小文件大小
        COMMAND strip -x $<TARGET_FILE_DIR:${PROJECT_NAME}>/libsciter.dylib || true
        COMMAND strip -x $<TARGET_FILE:${PROJECT_NAME}> || true
        # 代码签名
        COMMAND codesign -s - -f $<TARGET_FILE_DIR:${PROJECT_NAME}>/libsciter.dylib || true
        COMMAND codesign -s - -f $<TARGET_FILE:${PROJECT_NAME}> || true
        COMMENT "Deploying UI files, stripping symbols, and code signing..."
    )
    
    # 设置 RPATH 以便找到 dylib - 只使用 @loader_path
    set_target_properties(${PROJECT_NAME} PROPERTIES
        BUILD_RPATH "@loader_path"
        INSTALL_RPATH "@loader_path"
        SKIP_BUILD_RPATH FALSE
        BUILD_WITH_INSTALL_RPATH TRUE
    )
else()
    # Linux 和其他平台
    target_link_libraries(${PROJECT_NAME} ${SCITER_SDK}/bin/linux/x64/sciter.so)
endif()