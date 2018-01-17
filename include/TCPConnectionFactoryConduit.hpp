#ifndef __TCPCONNECTION_CONDUIT__HPP__
#define __TCPCONNECTION_CONDUIT__HPP__

#include <iostream>

namespace furian_dpi::conduits {

class Conduit;
class Command;

class TCPConnectionFactory
{
public:

    constexpr auto accept(auto&& msg)
    {
        std::cout << "TCPConnection.-  [" << this << "] " << __func__ << std::endl;
        msg.append( "TCPConnectionFactory" );
    }

    Conduit* create(const Command& cmd, Conduit* a, Conduit* b);
};

}

#endif  // __TCPCONNECTION_CONDUIT__HPP__
