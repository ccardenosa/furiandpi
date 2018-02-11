#ifndef __TCPPROTOCOL_CONDUIT__HPP__
#define __TCPPROTOCOL_CONDUIT__HPP__

#include "Message.hpp"
#include "ConduitFwd.hpp"

namespace furian_dpi {

class TCPProtocol
{
public:

    constexpr auto accept(auto&& msg)
    {
        auto& emsg = msg.get();
        emsg.append( "TCPProtocol" );
        return std::pair{ (emsg.isUpLink() ? conduits::NextSide::b : conduits::NextSide::a), &msg };
    }
};

}

#endif  // __TCPPROTOCOL_CONDUIT__HPP__
