enable_testing()

include(FetchContent)

FetchContent_Declare(
    googletest
    SOURCE_DIR ${CMAKE_SOURCE_DIR}/thirdparty/googletest
    # GIT_REPOSITORY https://github.com/google/googletest.git
    # GIT_TAG        v1.15.2
)
FetchContent_MakeAvailable(googletest)



add_executable(unit_test
    unit/test_threadpool.cpp
)

target_link_libraries(unit_test 
    gtest 
    gtest_main
    dagflow
    nlohmann_json::nlohmann_json
)