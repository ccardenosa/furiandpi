#ifndef __TCPCONNECTION_CONDUIT__HPP__
#define __TCPCONNECTION_CONDUIT__HPP__

#include <iostream>

namespace furian_dpi {

namespace conduits { class Conduit; }

class TCPConnectionFactory
{
public:

    constexpr auto accept(auto&& msg)
    {
        std::cout << "TCPConnection.-  [" << this << "] " << __func__ << std::endl;
        msg.append( "TCPConnectionFactory" );
    }

    conduits::Conduit* create(conduits::Conduit* a, conduits::Conduit* b);
};

}

#endif  // __TCPCONNECTION_CONDUIT__HPP__
