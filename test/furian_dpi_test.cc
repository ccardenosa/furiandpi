#include "gtest/gtest.h"

#include <iomanip>
#include <iostream>
#include <string>
#include <type_traits>
#include <variant>
#include <vector>

using var_t = std::variant<int, long, double, std::string>;

template<class... Ts> struct overloaded : Ts... { using Ts::operator()...; };
template<class... Ts> overloaded(Ts...) -> overloaded<Ts...>;

auto transform(var_t v)
{
    return std::visit(overloaded {
        [](auto&& arg) -> var_t { return arg + arg; },
        [](const std::string arg) -> var_t { return arg + " world!!!"; },
    }, v);
}

/////////////////////////////////////////////////////

namespace {

TEST(VariantTest, Visitor) {

    std::vector<var_t> vec = {10, 15l, 1.5, "hello"};
    EXPECT_EQ(std::get<0>(transform( vec[0] )), std::get<0>(vec[0]) * 2 );
    EXPECT_EQ(std::get<1>(transform( vec[1] )), std::get<1>(vec[1]) * 2 );
    EXPECT_EQ(std::get<2>(transform( vec[2] )), std::get<2>(vec[2]) * 2 );
    EXPECT_EQ(std::get<3>(transform( vec[3] )), std::get<3>(vec[3]) + " world!!!");

}

}
