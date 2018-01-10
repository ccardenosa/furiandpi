#ifndef __PROTOCOL_CONDUIT__HPP__
#define __PROTOCOL_CONDUIT__HPP__

#include <iostream>
//#include "ConduitCommon.hpp"

namespace furian_dpi::conduits {

class Conduit;

class Protocol
{
public:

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
        return conduit_to_side_b_;
    }

private:

    Conduit* conduit_to_side_a_ = nullptr;
    Conduit* conduit_to_side_b_ = nullptr;
};

}

#endif  // __PROTOCOL_CONDUIT__HPP__
