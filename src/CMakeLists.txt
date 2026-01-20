set(LIB_SOURCES
    sib9_parser.cpp
    ptp_multicast_sender.cpp
)

set(LIB_HEADERS
    ../include/sib9_parser.h
    ../include/ptp_multicast_sender.h
)

set(MAIN_SOURCES
    main.cpp
)

# 主可执行文件
add_executable(${PROJECT_NAME} ${MAIN_SOURCES} ${LIB_SOURCES} ${LIB_HEADERS})

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include)

# 链接网络库（Windows和Unix系统不同）
if(WIN32)
    target_link_libraries(${PROJECT_NAME} ws2_32)
else()
    target_link_libraries(${PROJECT_NAME} Threads::Threads)
endif()

# 静态库（仅包含库代码，不包含main）
add_library(${PROJECT_NAME}_lib STATIC ${LIB_SOURCES} ${LIB_HEADERS})
target_include_directories(${PROJECT_NAME}_lib PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include)

if(WIN32)
    target_link_libraries(${PROJECT_NAME}_lib ws2_32)
else()
    target_link_libraries(${PROJECT_NAME}_lib Threads::Threads)
endif()