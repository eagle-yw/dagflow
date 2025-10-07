

include(FetchContent)
FetchContent_Declare(
    json
    SOURCE_DIR ${CMAKE_SOURCE_DIR}/thirdparty/json
    # GIT_REPOSITORY https://github.com/nlohmann/json.git
    # GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(json)



add_library(dagflow)

file(GLOB_RECURSE DAGFLOW_COMMON_MODULES LIST_DIRECTORIES false CONFIGURE_DEPENDS common/*.cppm)

target_sources(dagflow 
    PUBLIC FILE_SET CXX_MODULES FILES
    
    dagflow.cppm
    pipeline.cppm
    node.cppm
    context.cppm
    executor/executor.cppm
    executor/threadpool.cppm
    ${DAGFLOW_COMMON_MODULES}

)

target_link_libraries(dagflow PRIVATE
    nlohmann_json::nlohmann_json
)