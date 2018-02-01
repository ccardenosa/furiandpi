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

struct NestedElem
{
    int* i_;
    inline static furian_dpi::conduits::ConduitsPool<sizeof(int)> nested_pool;
    NestedElem(int i) : i_{ new ( nested_pool.get() ) int( i ) } {}
    ~NestedElem() { nested_pool.put( i_ ); }
    NestedElem(const NestedElem&) = delete;
    NestedElem(NestedElem&& rhs) : i_{ rhs.i_ } { rhs.i_ = nullptr; }
};

class Elem {
    inline static int counter_ = 0;
    inline static furian_dpi::conduits::ConduitsPool<sizeof(NestedElem)> pool_;
    int i_;
    char c_;
    void* p_;
    NestedElem* n_;
public:
    Elem(int i, char c)
        : i_{ i }
        , c_{ c }
        , p_{ std::malloc( 256 ) }
        , n_{ new ( pool_.get() ) NestedElem( i ) }
    { ++counter_; }
    Elem(const Elem&) = delete;
    Elem(Elem&& rhs)
        : i_{ rhs.i_ }
        , c_{ rhs.c_ }
        , p_{ rhs.p_ }
        , n_{ rhs.n_ }
    { ++counter_; rhs.p_ = nullptr; rhs.n_ = nullptr; }
    ~Elem()
    {
        --counter_;
        if( p_ ) std::free( p_ );
        n_->~NestedElem();
        pool_.put( n_ );
    }
    auto counter() const { return counter_; }
    auto i() const { return i_; }
    auto c() const { return c_; }
};

TEST(ConduitTest, Pool) {
    //spdlog::set_level(spdlog::level::debug);
    using namespace furian_dpi::conduits;
    const auto num_elem = 2;
    std::vector<Elem*> ve;
    ConduitsPool<sizeof(Elem)> pool{ num_elem };
    for( auto i = 0; i < 2*num_elem; ++i) {
        auto e1 = new ( pool.get() ) Elem{ i, 'a' };
        EXPECT_EQ( e1->counter(), i + 1 );
        auto e2 = new ( pool.get() ) Elem{ 2*i, 'b' };
        EXPECT_EQ( e2->counter(), i + 2 );
        EXPECT_EQ( e1->i(), i );
        EXPECT_EQ( e1->c(), 'a' );
        EXPECT_EQ( e2->i(), 2*i );
        EXPECT_EQ( e2->c(), 'b' );
        e1->~Elem();
        pool.put( e1 );
        EXPECT_EQ( e2->counter(), i + 1 );
        EXPECT_EQ( e2->i(), 2*i );
        EXPECT_EQ( e2->c(), 'b' );
        ve.push_back( e2 );
    }

    for( auto e2 : ve ) {
        e2->~Elem();
        //pool.put( e2 );
    }
}

}
