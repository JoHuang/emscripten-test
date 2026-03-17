cmake_minimum_required(VERSION 3.15)
project(emscripten_fetch_demo C)

set(CMAKE_C_STANDARD 11)

add_executable(demo src/main.c)

# Emscripten 專用設定
if(EMSCRIPTEN)
    # 啟用 Fetch API 支援
    # 輸出 HTML 方便直接在瀏覽器開啟
    set_target_properties(demo PROPERTIES
        OUTPUT_NAME "demo"
        SUFFIX ".html"
    )

    target_link_options(demo PRIVATE
        -sFETCH=1                          # 啟用 emscripten_fetch
        -sASYNCIFY=1                       # 支援非同步操作
        -sALLOW_MEMORY_GROWTH=1
        -sENVIRONMENT=web,worker
        --shell-file ${CMAKE_SOURCE_DIR}/shell.html  # 自訂 HTML 外殼
    )
else()
    message(FATAL_ERROR "請使用 emcmake 來設定 CMake：emcmake cmake ..")
endif()
