#ifndef __MUX_CONDUIT__HPP__
#define __MUX_CONDUIT__HPP__

#include "MuxConduitTypes.hpp"

#include <iostream>
#include <type_traits>

namespace furian_dpi::conduits {

class Conduit;

class Mux
{
public:

    template<typename T, typename = std::enable_if_t< ! std::is_same_v<std::decay_t<T>, Mux> > >
    explicit Mux(T&& m)
        : conduit_to_side_a_{ nullptr }
        , conduit_to_side_b0_{ nullptr }
#if 0
        , mux_{ new std::decay_t<T>{ std::move( m ) } }
    {}
#else
    {
        auto m_ptr = new std::decay_t<T>{ std::move( m ) };
        mux_ = m_ptr;
        std::cout << "Mux.- Cto -> [" << m_ptr << "] conduit_to_ -> [" << conduit_to_side_a_ << ", " << conduit_to_side_b0_ << "] " << __func__ << std::endl;
    }
#endif

    Mux(Mux&& rhs)
        : conduit_to_side_a_{ std::move( conduit_to_side_a_ ) }
        , conduit_to_side_b0_{ std::move( conduit_to_side_b0_ ) }
        , mux_{ std::move( rhs.mux_ ) }
    {
        rhs.conduit_to_side_a_ = rhs.conduit_to_side_b0_ = nullptr;
        auto move_mux = [ &rhs ](auto&& mux_ptr)
        {
            rhs.mux_ = static_cast<std::decay_t<decltype(mux_ptr)>>( nullptr );
        };
        dispach(rhs.mux_, move_mux);
    }

    ~Mux()
    {
        auto delete_mux = [ & ](auto&& mux_ptr)
        {
            std::cout << "Mux.- Delete -> [" << mux_ptr << "] conduit_to_ -> [" << conduit_to_side_a_ << ", " << conduit_to_side_b0_ << "] " << __func__ << std::endl;
            delete mux_ptr;
        };
        dispach(mux_, delete_mux);
    }

    Mux(const Mux& rhs)        = delete;
    Mux& operator=(const Mux&) = delete;
    Mux& operator=(Mux&&)      = delete;

private:

    friend Conduit;

    constexpr void setSideA(auto&& a)  { conduit_to_side_a_  = &a; }
    constexpr void setSideB(auto&& b0) { conduit_to_side_b0_ = &b0; }
    constexpr auto insertInSideB(auto&& key, auto&& b)
    {
        Conduit* next;
        auto insert = [ & ](auto&& mux_ptr) { next = mux_ptr->insert(key, b); };
        dispach(mux_, insert);
        return next;
    }

    constexpr auto accept(auto&& msg, Conduit* ctx_conduit)
    {
        NextSide next;
        auto accept = [ &msg, &next ](auto&& mux_ptr) { next = mux_ptr->accept( msg ); };
        dispach(mux_, accept);
        if( next == NextSide::a ) return conduit_to_side_a_;

        Conduit* next_conduit;
        bool found;
        auto find = [ &next_conduit, &found ](auto&& mux_ptr)
        {
            auto [nx, f] = mux_ptr->find();
            next_conduit = nx; found = f;
        };
        dispach(mux_, find);
        if( found ) {
            std::cout << "Mux.- [" << this << "] conduit_to_ -> [" << conduit_to_side_a_ << ", " << next_conduit << "] FOUND " << __func__ << std::endl;
            return next_conduit;
        } else {
            std::cout << "Mux.- [" << this << "] conduit_to_ -> [" << conduit_to_side_a_ << ", " << conduit_to_side_b0_ << "] NO FOUND " << __func__ << std::endl;
            Command cmd;
            auto create = [ & ](auto&& mux_ptr) { cmd = mux_ptr->create(ctx_conduit, msg); };
            dispach(mux_, create);
            return conduit_to_side_b0_->apply( cmd );
        }
    }

    constexpr auto apply(auto&& cmd)
    {
        return nullptr;
    }

    constexpr void dispach(mux_type v, auto&& f)
    {
        std::visit([ &f ](auto&& mux_ptr) { f( mux_ptr ); }, v);
    }

    Conduit* conduit_to_side_a_;
    Conduit* conduit_to_side_b0_;
    mux_type mux_;
};

}

#endif  // __MUX_CONDUIT__HPP__
