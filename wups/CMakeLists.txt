# CMakeの最小バージョンを指定
cmake_minimum_required(VERSION 3.10)

# プロジェクト名を設定
project(OpenDiamondWUPS)

# C++20標準を使用
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# コンパイルフラグを追加
add_compile_options(-D__WUPS__ -D__COMPILE_WUPS__ -fshort-wchar -Wno-invalid-offsetof)

# ソースファイルを検索
file(GLOB_RECURSE WUPS_SOURCES "src/*.cpp" "src/*.c" "src/*.s")
file(GLOB_RECURSE COMMON_SOURCES "../src/*.cpp" "../src/*.c" "../src/*.s")
list(FILTER COMMON_SOURCES EXCLUDE REGEX ".*/wut/.*")


# 実行可能ファイルを作成
add_executable(${PROJECT_NAME} ${WUPS_SOURCES} ${COMMON_SOURCES})
set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "${PROJECT_NAME}" RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

# プロジェクト固有のインクルードディレクトリを設定
target_include_directories(${PROJECT_NAME} PRIVATE
    "$ENV{DEVKITPRO}/libogc/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${CMAKE_CURRENT_SOURCE_DIR}/../src"
    "${CMAKE_CURRENT_SOURCE_DIR}/../src/tcpgecko/libs/kernel"
    "$ENV{DEVKITPRO}/wups/include"
    "$ENV{DEVKITPRO}/portlibs/wiiu/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

# リンカーフラグとライブラリを設定
set(WUPS_ROOT "$ENV{DEVKITPRO}/wups")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,-Map,${PROJECT_NAME}.map -T${WUPS_ROOT}/share/wups.ld -specs=${WUPS_ROOT}/share/wups.specs")

# リンクするライブラリとディレクトリを設定
target_link_directories(${PROJECT_NAME} PRIVATE
    "$ENV{DEVKITPRO}/wups/lib"
    "$ENV{DEVKITPRO}/wums/lib"
    "$ENV{DEVKITPRO}/portlibs/wiiu/lib"
)
target_link_libraries(${PROJECT_NAME} PRIVATE wups wut)

# wpsファイルを作成するカスタムコマンド
set(STRIP_COMMAND $ENV{DEVKITPRO}/devkitPPC/bin/powerpc-eabi-strip)
set(ELF2RPL_COMMAND $ENV{DEVKITPRO}/tools/bin/elf2rpl)
set(DD_COMMAND $ENV{DEVKITPRO}/msys2/usr/bin/dd.exe)

# Create a temporary file with "PL" content to avoid pipe issues in cmd.exe
set(PL_CONTENT "PL")
file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/pl.dat ${PL_CONTENT})

add_custom_command(
    TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:${PROJECT_NAME}> ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.strip.elf
    COMMAND ${STRIP_COMMAND} -g ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.strip.elf
    COMMAND ${ELF2RPL_COMMAND} ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.strip.elf ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.wps
    COMMAND ${DD_COMMAND} if=${CMAKE_CURRENT_BINARY_DIR}/pl.dat of=${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.wps bs=1 seek=9 count=2 conv=notrunc status=none
    COMMAND ${ELF2RPL_COMMAND} ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.strip.elf ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}_dbg.wps
    COMMAND ${DD_COMMAND} if=${CMAKE_CURRENT_BINARY_DIR}/pl.dat of=${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}_dbg.wps bs=1 seek=9 count=2 conv=notrunc status=none
    COMMAND ${CMAKE_COMMAND} -E remove ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.strip.elf
    COMMAND ${CMAKE_COMMAND} -E remove ${CMAKE_CURRENT_BINARY_DIR}/pl.dat
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.elf ${CMAKE_CURRENT_SOURCE_DIR}/OpenDiamond.elf
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.wps ${CMAKE_CURRENT_SOURCE_DIR}/OpenDiamond.wps
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}_dbg.wps ${CMAKE_CURRENT_SOURCE_DIR}/OpenDiamond_dbg.wps
    COMMENT "Creating and copying WUPS files"
    VERBATIM
)
