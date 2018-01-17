#ifndef __UDPCONNECTION_CONDUIT__HPP__
#define __UDPCONNECTION_CONDUIT__HPP__

#include <iostream>

namespace furian_dpi::conduits {

class Conduit;
class Command;

class UDPConnectionFactory
{
public:

    constexpr auto accept(auto&& msg)
    {
        std::cout << "UDPConnection.-  [" << this << "] " << __func__ << std::endl;
        msg.append( "UDPConnectionFactory" );
        is_next_side_a_ = msg.isUpLink();
    }

    Conduit* create(const Command& cmd, Conduit* a, Conduit* b);

    constexpr auto nextConduit() const { return next_conduit_; }


private:

    Conduit* next_conduit_ = nullptr;
    bool is_next_side_a_   = false;
};

}

#endif  // __UDPCONNECTION_CONDUIT__HPP__
