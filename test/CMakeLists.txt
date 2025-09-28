enable_testing()


set(_SAVED_CXX_STANDARD ${CMAKE_CXX_STANDARD})
set(CMAKE_CXX_STANDARD 17)
include(FetchContent)

FetchContent_Declare(
    googletest
    SOURCE_DIR ${CMAKE_SOURCE_DIR}/thirdparty/googletest-1.17.0
    # GIT_REPOSITORY https://github.com/google/googletest.git
    # GIT_TAG        v1.15.2
)
FetchContent_MakeAvailable(googletest)

set(CMAKE_CXX_STANDARD ${_SAVED_CXX_STANDARD})



add_executable(unit_test
    unit/test_threadpool.cpp
)

target_link_libraries(unit_test 
    gtest 
    gtest_main
    dagflow
    nlohmann_json::nlohmann_json
)