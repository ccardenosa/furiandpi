#ifndef __CONDUIT_DISPACHER__HPP__
#define __CONDUIT_DISPACHER__HPP__

#include "ConduitVisitors.hpp"

#include <type_traits>
#include <iostream>

namespace furian_dpi::conduits {

template<typename T> class PrintType;

enum class NextSide { done, a, b };

class Conduit
{
public:

    Conduit(const Conduit&)            = delete;
    Conduit& operator=(const Conduit&) = delete;
    Conduit(Conduit&&)                 = delete;
    Conduit& operator=(Conduit&&)      = delete;

    template<typename T, typename = std::enable_if_t< ! std::is_same_v<std::decay_t<T>, Conduit> > >
    explicit Conduit(T&& c)
#if 0
        : conduit_{ new std::decay_t<T>{ std::move( c ) } } {}
#else
    {
        auto p = new std::decay_t<T>{ std::move( c ) };
        std::cout << "Conduit Cto.- [" << this << "] variant_ptr -> ["<< p << "] " << __func__ << ":" << __LINE__ << std::endl;
        conduit_ = p;
    }
#endif

    ~Conduit()
    {
        auto delete_conduit = [ & ](auto&& conduit_ptr)
        {
            std::cout << "Conduit Dtor -> [" << this << "] variant_ptr -> ["<< conduit_ptr << "] " << __func__ << ":" << __LINE__ << std::endl;
            delete conduit_ptr;
        };
        dispatch(conduit_, delete_conduit);
    }

    void setSideA(auto&& a)
    {
        auto set_a = [ &a ](auto&& conduit_ptr) { conduit_ptr->setSideA( a ); };
        dispatch(conduit_, set_a);
    }
    void setSideB(auto&& b)
    {
        auto set_b = [ &b ](auto&& conduit_ptr) { conduit_ptr->setSideB( b ); };
        dispatch(conduit_, set_b);
    }

    constexpr bool insertInSideB(auto&& key, auto&& b)
    {
        Conduit* next;
        auto insert_b = [ & ](auto&& conduit_ptr) { next = conduit_ptr->insertInSideB(key, b); };
        dispatchFor<Mux*>(conduit_, insert_b);
        return next;
    }

    constexpr void accept(auto&& msg)
    {
        auto v_msg = message_type<embedded_t<decltype(msg)>>{ &msg };
        Conduit* next;
        auto accept = [ & ](auto&& conduit_ptr) { next = conduit_ptr->accept(v_msg, this); };
        dispatch(conduit_, accept);
        if( next ) next->accept( msg );
    }

private:

    conduit_type conduit_;
};

}

#endif  // __CONDUIT_DISPACHER__HPP__
