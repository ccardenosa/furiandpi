#ifndef __PROTOCOL_CONDUIT__HPP__
#define __PROTOCOL_CONDUIT__HPP__

#include "ProtocolConduitTypes.hpp"

#include <iostream>
#include <type_traits>

namespace furian_dpi::conduits {

template<typename T> class PrintType;

class Conduit;

class Protocol
{
public:

    template<typename T, typename = std::enable_if_t< ! std::is_same_v<std::decay_t<T>, Protocol> > >
    explicit Protocol(T&& p) 
        : conduit_to_side_a_{ nullptr }
        , conduit_to_side_b_{ nullptr }
        , protocol_{ new std::decay_t<T>{ std::move( p ) } }
    {}

    Protocol(Protocol&& rhs)
        : conduit_to_side_a_{ std::move( rhs.conduit_to_side_a_ ) }
        , conduit_to_side_b_{ std::move( rhs.conduit_to_side_b_ ) }
        , protocol_{ std::move( rhs.protocol_ ) }
    {
        rhs.conduit_to_side_a_ = rhs.conduit_to_side_b_ = nullptr;
        auto move_protocol = [ &rhs ](auto&& protocol_ptr)
        {
            rhs.protocol_ = static_cast<std::decay_t<decltype(protocol_ptr)>>( nullptr );
        };
        dispach(rhs.protocol_, move_protocol);
    }

    ~Protocol()
    {
        auto delete_protocol = [](auto&& protocol_ptr) { delete protocol_ptr; };
        dispach(protocol_, delete_protocol);
    }

    Protocol(const Protocol& rhs)        = delete;
    Protocol& operator=(const Protocol&) = delete;
    Protocol& operator=(Protocol&&)      = delete;

private:

    friend Conduit;

    constexpr void setSideA(auto&& a) { conduit_to_side_a_ = &a; }
    constexpr void setSideB(auto&& b) { conduit_to_side_b_ = &b; }

    constexpr auto install_a(Conduit* a)
    {
        setSideA( *a );
        return nullptr;
    }

    constexpr auto install_b(Conduit* b)
    {
        setSideB( *b );
        return nullptr;
    }

    constexpr auto accept(auto&& msg)
    {
        std::cout << "Protocol.-  [" << this << "] conduit_to_ -> [" << conduit_to_side_a_ << ", " << conduit_to_side_b_ << "] " << __func__ << std::endl;
        NextSide next;
        auto accept = [ &msg, &next ](auto&& protocol_ptr) { next = protocol_ptr->accept( msg ); };
        dispach(protocol_, accept);

        switch( next )
        {
            case NextSide::a: return conduit_to_side_a_;
            case NextSide::b: return conduit_to_side_b_;
            default:          return static_cast<Conduit*>( nullptr );
        }
    }

private:

    constexpr void dispach(protocol_type v, auto&& f)
    {
        std::visit([ &f ](auto&& protocol_ptr) { f( protocol_ptr ); }, v);
    }

    Conduit* conduit_to_side_a_;
    Conduit* conduit_to_side_b_;
    protocol_type protocol_;
};

}

#endif  // __PROTOCOL_CONDUIT__HPP__
