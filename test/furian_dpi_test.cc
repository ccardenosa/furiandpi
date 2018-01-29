#include "gtest/gtest.h"

#include "ConduitPool.hpp"

#include <iomanip>
#include <iostream>
#include <string>
#include <type_traits>
#include <variant>
#include <vector>

namespace {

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

TEST(VariantTest, Visitor) {

    std::vector<var_t> vec = {10, 15l, 1.5, "hello"};
    EXPECT_EQ(std::get<0>(transform( vec[0] )), std::get<0>(vec[0]) * 2 );
    EXPECT_EQ(std::get<1>(transform( vec[1] )), std::get<1>(vec[1]) * 2 );
    EXPECT_EQ(std::get<2>(transform( vec[2] )), std::get<2>(vec[2]) * 2 );
    EXPECT_EQ(std::get<3>(transform( vec[3] )), std::get<3>(vec[3]) + " world!!!");

}

/////////////////////////////////////////////////////

class Elem {
    inline static int counter_ = 0;
    int i_;
    char c_;
public:
    Elem(int i, char c)
        : i_{ i }
        , c_{ c } { ++counter_; }
    Elem(const Elem&) = delete;
    Elem(Elem&& rhs)
        : i_{ rhs.i_ }
        , c_{ rhs.c_ } { ++counter_; }
    ~Elem() { --counter_; }
    auto counter() const { return counter_; }
    auto i() const { return i_; }
    auto c() const { return c_; }
};

TEST(ConduitTest, Pool) {
    using namespace furian_dpi::conduits;
    const auto num_elem = 1000;
    ConduitsPool<Elem> pool{ num_elem };
    for( auto i = 0; i < 2*num_elem; ++i) {
        auto& e1 = pool.get( Elem{ i, 'a' } );
        EXPECT_EQ( e1.counter(), i + 1 );
        auto& e2 = pool.get( Elem{ 2*i, 'b' } );
        EXPECT_EQ( e2.counter(), i + 2 );
        EXPECT_EQ( e1.i(), i );
        EXPECT_EQ( e1.c(), 'a' );
        EXPECT_EQ( e2.i(), 2*i );
        EXPECT_EQ( e2.c(), 'b' );
        pool.put( e1 );
        EXPECT_EQ( e2.counter(), i + 1 );
        EXPECT_EQ( e2.i(), 2*i );
        EXPECT_EQ( e2.c(), 'b' );
    }
}

}
