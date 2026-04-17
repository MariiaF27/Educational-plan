cmake_minimum_required(VERSION 3.10)
project(educational_system)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
        cpp/main.cpp
        cpp/component.cpp
        cpp/createComponent.cpp
        cpp/discipline.cpp
        cpp/job_with_file.cpp
        cpp/labs.cpp
        cpp/lecture.cpp
        cpp/sclHashTable.cpp
        cpp/seminar.cpp
        cpp/controller.cpp
)

set(HEADERS
        include/discipline.h
        include/component.h
        include/lecture.h
        include/seminar.h
        include/labs.h
        include/sclHashTable.h
        include/createComponent.h
        include/job_with_file.h
        include/input_utils.h
        include/my_unordered_map.h
        include/vector.h
        include/controller.h
        include/c
)

set(TEST_SOURCES
        tests/test.cpp
)

add_library(model STATIC ${SOURCES})
target_include_directories(model PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(model PRIVATE -Wall -Wextra -Werror)

add_executable(${PROJECT_NAME} cpp/main.cpp)
target_link_libraries(${PROJECT_NAME} model)

option(BUILD_TESTS "Build tests" ON)

if(BUILD_TESTS)
    add_executable(tests_runner ${TEST_SOURCES})
    target_link_libraries(tests_runner PRIVATE model)
    target_include_directories(tests_runner PUBLIC
            ${CMAKE_CURRENT_SOURCE_DIR}
            ${CMAKE_CURRENT_SOURCE_DIR}/include
            ${CMAKE_CURRENT_SOURCE_DIR}/tests
    )
    include(CTest)
    add_test(NAME educational_system_tests COMMAND tests_runner)
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -O0")
endif()