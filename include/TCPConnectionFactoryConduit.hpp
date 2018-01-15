#ifndef __TCPCONNECTION_CONDUIT__HPP__
#define __TCPCONNECTION_CONDUIT__HPP__

#include <iostream>

namespace furian_dpi::conduits {

class Conduit;

class TCPConnectionFactory
{
public:

    constexpr auto accept(auto&& msg)
    {
        std::cout << "TCPConnection.-  [" << this << "] " << __func__ << std::endl;
        msg.append( "TCPConnectionFactory" );
        is_next_side_a_ = msg.isUpLink();
    }

    void create(Conduit* a, Conduit* b);

    constexpr auto nextConduit() const { return next_conduit_; }

private:

    Conduit* next_conduit_ = nullptr;
    bool is_next_side_a_   = false;
};

}

#endif  // __TCPCONNECTION_CONDUIT__HPP__
