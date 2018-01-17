#ifndef __ADAPTER_CONDUIT__HPP__
#define __ADAPTER_CONDUIT__HPP__

#include "AdapterConduitTypes.hpp"
#include "ConduitVisitors.hpp"

#include <type_traits>
#include <iostream>

namespace furian_dpi::conduits {

template<typename T> class PrintType;

class Conduit;

class Adapter
{
public:

    template<typename T, typename = std::enable_if_t< ! std::is_same_v<std::decay_t<T>, Adapter> > >
    Adapter(T&& a)
        : conduit_to_side_a_{ nullptr }
#if 0
        , adapter_{ new std::decay_t<T>{ std::move( a ) } } {}
#else
    {
        auto a_ptr = new std::decay_t<T>{ std::move( a ) };
        adapter_ = a_ptr;
        std::cout << "Adapter.- Ctor -> [" << this << "] adapter_ptr -> [" << a_ptr << "] " << __func__ << std::endl;
    }
#endif

    Adapter(Adapter&& rhs)
        : conduit_to_side_a_{ std::move( rhs.conduit_to_side_a_ ) }
        , adapter_{ std::move( rhs.adapter_ ) }
    {
        rhs.conduit_to_side_a_ = nullptr;
        //auto move_adapter = [ & ](auto&& adapter_ptr)
        auto move_adapter = [ &rhs ](auto&& adapter_ptr)
        {
            //std::cout << "Adapter.- Move -> [" << this << "] adapter_ptr -> [" << adapter_ptr << "] to [ 0 ]" << __func__ << std::endl;
            rhs.adapter_ = static_cast<std::decay_t<decltype(adapter_ptr)>>( nullptr );
        };
        dispatch(rhs.adapter_, move_adapter);
    }

    ~Adapter()
    {
        auto delete_adapter = [ & ](auto&& adapter_ptr)
        {
            //std::cout << "Adapter.- Dtor -> [" << this << "] adapter_ptr -> [" << adapter_ptr << "] " << __func__ << std::endl;
            delete adapter_ptr;
        };
        dispatch(adapter_, delete_adapter);
    }

    Adapter(const Adapter& rhs)        = delete;
    Adapter& operator=(const Adapter&) = delete;
    Adapter& operator=(Adapter&&)      = delete;

private:

    friend Conduit;

    constexpr void setSideA(auto&& a) { conduit_to_side_a_ = &a; }
    constexpr void setSideB(auto&&  ) {}

    constexpr auto accept(auto&& msg, Conduit* ctx_conduit)
    {
        std::cout << "Adapter.- [" << this << "] conduit_to_ -> [" << conduit_to_side_a_ << "] " << __func__ << std::endl;
        NextSide next;
        auto accept = [ &msg, &next ](auto&& adapter_ptr) { next = adapter_ptr->accept( msg ); };
        dispatch(adapter_, accept);
        return next == NextSide::a ? conduit_to_side_a_ : nullptr;
    }

    constexpr auto apply(auto&& cmd)
    {
        return nullptr;
    }

    Conduit* conduit_to_side_a_;
    adapter_type adapter_;
};

}

#endif  // __ADAPTER_CONDUIT__HPP__
