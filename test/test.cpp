#include "gtest/gtest.h"
#include "nlohmann/json.hpp"



import std;


TEST(TestEngine, TestEngine){

    nlohmann::json j = {{"key", "value"}};
    auto a = j.dump();
    std::println("test! {}", a);
}

    