
set(_SAVED_CXX_STANDARD ${CMAKE_CXX_STANDARD})
set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(
    json
    SOURCE_DIR ${CMAKE_SOURCE_DIR}/thirdparty/json-3.12.0
    # GIT_REPOSITORY https://github.com/nlohmann/json.git
    # GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(json)


set(CMAKE_CXX_STANDARD ${_SAVED_CXX_STANDARD})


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
    # nlohmann_json::nlohmann_json
)