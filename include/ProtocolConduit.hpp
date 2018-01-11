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

    explicit Protocol(auto&& p)
    {
        using T = std::decay_t<decltype(p)>;
        if constexpr ( ! std::is_same_v<T, Protocol> )
            protocol_ = new std::decay_t<decltype(p)>( p );
    }
    ~Protocol()
    {
        auto delete_protocol = [](auto&& protocol_ptr) { delete protocol_ptr; };
        dispach(protocol_, delete_protocol);
    }

    Protocol(const Protocol& rhs)        = delete;
    Protocol& operator=(const Protocol&) = delete;
    Protocol& operator=(Protocol&&)      = delete;
    Protocol(Protocol&& rhs)             = default;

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
        auto accept = [ &msg ](auto&& protocol_ptr) { protocol_ptr->accept( msg ); };
        dispach(protocol_, accept);

        return conduit_to_side_b_;
    }

private:

    constexpr void dispach(protocol_type v, auto&& f)
    {
        std::visit([ &f ](auto&& protocol_ptr) { f( protocol_ptr ); }, v);
    }

    Conduit* conduit_to_side_a_ = nullptr;
    Conduit* conduit_to_side_b_ = nullptr;
    protocol_type protocol_;
};

}

#endif  // __PROTOCOL_CONDUIT__HPP__
