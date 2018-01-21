#ifndef __TCPPROTOCOL_CONDUIT__HPP__
#define __TCPPROTOCOL_CONDUIT__HPP__

#include <iostream>

namespace furian_dpi {

class TCPProtocol
{
public:

    constexpr auto accept(auto&& msg)
    {
        std::cout << "TCPProtocol.-  [" << this << "] " << __func__ << std::endl;
        msg.append( "TCPProtocol" );
        return msg.isUpLink() ? conduits::NextSide::b : conduits::NextSide::a;
    }

private:
};

}

#endif  // __TCPPROTOCOL_CONDUIT__HPP__
