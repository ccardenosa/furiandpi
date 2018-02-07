#ifndef __UDPPPROTOCOL_CONDUIT__HPP__
#define __UDPPPROTOCOL_CONDUIT__HPP__

#include "Message.hpp"
#include "ConduitCommons.hpp"

namespace furian_dpi {

class UDPProtocol
{
public:

    constexpr auto accept(auto&& msg)
    {
        auto& emsg = msg.get();
        emsg.append( "UDPProtocol" );
        return emsg.isUpLink() ? conduits::NextSide::b : conduits::NextSide::a;
    }
};

}

#endif  // __UDPPPROTOCOL_CONDUIT__HPP__
