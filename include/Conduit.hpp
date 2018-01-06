#ifndef __CONDUIT__HPP__
#define __CONDUIT__HPP__

#include "ProtocolConduit.hpp"
#include "MuxConduit.hpp"
#include "AdapterConduit.hpp"
#include "FactoryConduit.hpp"

#include "Message.hpp"

//#include <variant>
#include <functional>
#include <unordered_map>
#include <type_traits>

//#include "visitor.hpp"

namespace furian_dpi::conduits {

template<typename T>
class PrintType;

//template<class T> struct always_false : std::false_type {};
//template<class... Ts> struct overloaded : Ts... { using Ts::operator()...; };
//template<class... Ts> overloaded(Ts...) -> overloaded<Ts...>;

/*
using conduit_variant_type = std::variant<Conduit<Protocol>, Conduit<Mux>, Conduit<Adapter>, Conduit<Factory>>;

constexpr auto dispach(auto&& msg, conduit_variant_type v)
{
    std::visit([ msg ](auto&& conduit) {
        using T = std::decay_t<decltype(conduit)>;
        if      constexpr (std::is_same_v<T, Protocol>) conduit.accept(msg);
        else if constexpr (std::is_same_v<T, Mux>)      conduit.accept(msg);
        else if constexpr (std::is_same_v<T, Adapter>)  conduit.accept(msg);
        else if constexpr (std::is_same_v<T, Factory>)  conduit.accept(msg);
        else static_assert(always_false<T>::value, "non-exhaustive visitor!");
    }, v);
}
*/

using to_next_side_func_type = std::function<void(Message&)>;

template<typename...>
class Conduit;

template<>
class Conduit<Adapter>
{
public:

    using conduit_type = Adapter;

    void setSideA(auto&& a) { to_side_a_func = a; }

    void operator()(auto&& msg)
    {
        accept( msg );
    }

    constexpr void accept(auto&& msg)
    {
        conduit_.accept( msg );
        to_side_a_func( msg );
    }

private:

    to_next_side_func_type to_side_a_func;
    conduit_type conduit_;
};

template<>
class Conduit<Protocol>
{
public:

    using conduit_type = Protocol;

    void setSideA(auto&& a) { to_side_a_func = a; }
    void setSideB(auto&& b) { to_side_b_func = b; }

    void operator()(auto&& msg)
    {
        accept( msg );
    }
    
    constexpr void accept(auto&& msg)
    {
        conduit_.accept( msg );
        switch( conduit_.next_conduit() )
        {
            case Protocol::side_a:
                to_side_a_func( msg );
                break;
            case Protocol::side_b:
                to_side_b_func( msg );
                break;
            default:
                // done
                break;
        }
    }

private:

    to_next_side_func_type to_side_a_func;
    to_next_side_func_type to_side_b_func;
    conduit_type conduit_;
};

template<typename ID>
class Conduit<ID, Mux>
{
public:

    using id_type = ID;
    using conduit_type = Mux;

    void setSideA(auto&& a) { to_side_a_func = a; }
    void setSideB(id_type id, auto&& b)
    {
        auto it = to_side_b_func.find( id );
        if( it == to_side_b_func.end() ) to_side_b_func.insert(it, std::pair{id, b});
    }

    void operator()(auto&& msg)
    {
        accept( msg );
    }

    constexpr void accept(auto&& msg)
    {
        conduit_.accept( msg );
    }

private:

    to_next_side_func_type to_side_a_func;
    std::unordered_map<id_type, to_next_side_func_type> to_side_b_func;
    conduit_type conduit_;
};

template<>
class Conduit<Factory>
{
public:

    using conduit_type = Factory;

    void setSideA(auto&& a) { to_side_a_func = a; }
    void setSideB(auto&& b) { to_side_b_func = b; }

    void operator()(auto&& msg)
    {
        accept( msg );
    }
    
    constexpr void accept(auto&& msg)
    {
        conduit_.accept( msg );
    }

private:

    to_next_side_func_type to_side_a_func;
    to_next_side_func_type to_side_b_func;
    conduit_type conduit_;
};

}

#endif  // __CONDUIT__HPP__
