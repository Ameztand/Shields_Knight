# tests/CMakeLists.txt —— 独立测试构建，不依赖 SFML
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    cmake_minimum_required(VERSION 3.21)
    project(Shields_Knight_tests LANGUAGES CXX)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

get_filename_component(SK_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)

file(GLOB_RECURSE SK_PUGAME_LOGIC_SOURCES CONFIGURE_DEPENDS
    "${SK_ROOT}/src/logic/gameState/puGame/logic/*.cpp"
)

file(GLOB_RECURSE SK_BEHAVIOR_TREE_SOURCES CONFIGURE_DEPENDS
    "${SK_ROOT}/src/logic/behaviorTree/*.cpp"
)

file(GLOB_RECURSE SK_CARD_SETTLE_RULE_SOURCES CONFIGURE_DEPENDS
    "${SK_ROOT}/src/logic/cardSettleRule/*.cpp"
)

add_executable(sk_test
    sk_test.cpp
    ${SK_PUGAME_LOGIC_SOURCES}
    ${SK_BEHAVIOR_TREE_SOURCES}
    ${SK_CARD_SETTLE_RULE_SOURCES}
    ${SK_ROOT}/src/logic/entity/entityStore.cpp
    ${SK_ROOT}/src/logic/battle/buffPool.cpp
)

target_include_directories(sk_test PRIVATE
    ${SK_ROOT}/src
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# 与根 CMakeLists 同一套字符集口径：源码 UTF-8(无BOM)，执行字符集 GBK(936)
if(MSVC)
    target_compile_options(sk_test PRIVATE /source-charset:utf-8 /execution-charset:.936)
else()
    target_compile_options(sk_test PRIVATE -fexec-charset=GBK)
endif()

enable_testing()
add_test(NAME sk_test COMMAND sk_test)