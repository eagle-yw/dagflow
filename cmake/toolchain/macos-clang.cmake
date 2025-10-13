# 设置mac sdk
set(CMAKE_OSX_SYSROOT "/Library/Developer/CommandLineTools/SDKs/MacOSX.sdk")
# 设置编译器路径
set(LLVM_DIR "/opt/homebrew/opt/llvm")

set(CMAKE_C_COMPILER "${LLVM_DIR}/bin/clang")
set(CMAKE_CXX_COMPILER "${LLVM_DIR}/bin/clang++")


set(CMAKE_EXE_LINKER_FLAGS
    "${CMAKE_EXE_LINKER_FLAGS} -L${LLVM_DIR}/lib/c++"
)
# set(CMAKE_SHARED_LINKER_FLAGS
#     "${CMAKE_SHARED_LINKER_FLAGS} -L${LLVM_DIR}/lib/c++ -Wl,-rpath,${LLVM_DIR}/lib/c++"
# )
# set(CMAKE_MODULE_LINKER_FLAGS
#     "${CMAKE_MODULE_LINKER_FLAGS} -L${LLVM_DIR}/lib/c++ -Wl,-rpath,${LLVM_DIR}/lib/c++"
# )
# 设置LLVM的bin、include和lib路径

# set(CMAKE_PREFIX_PATH "${LLVM_DIR}")
# 设置头文件路径
# include_directories(${LLVM_DIR}/include)
# 设置库路径
# link_directories(${LLVM_DIR}/lib/c++)

# 设置链接时优先使用LLVM的库而不是系统库
# set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -stdlib=libc++")
