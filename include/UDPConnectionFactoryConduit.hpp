#ifndef __UDPCONNECTION_CONDUIT__HPP__
#define __UDPCONNECTION_CONDUIT__HPP__

#include <iostream>

namespace furian_dpi {

namespace conduits { class Conduit; }

class UDPConnectionFactory
{
public:

    constexpr auto accept(auto&& msg)
    {
        std::cout << "UDPConnection.-  [" << this << "] " << __func__ << std::endl;
        msg.append( "UDPConnectionFactory" );
    }

    conduits::Conduit* create(conduits::Conduit* a, conduits::Conduit* b);
};

}

#endif  // __UDPCONNECTION_CONDUIT__HPP__
