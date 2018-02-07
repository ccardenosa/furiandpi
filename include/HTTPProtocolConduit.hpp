#ifndef __HTTPPROTOCOL_CONDUIT__HPP__
#define __HTTPPROTOCOL_CONDUIT__HPP__

#include "Message.hpp"
#include "ConduitCommons.hpp"

namespace furian_dpi {

class HTTPProtocol
{
public:

    constexpr auto accept(auto&& msg)
    {
        auto& emsg = msg.get();
        emsg.append( "HTTPProtocol" );
        return emsg.isUpLink() ? conduits::NextSide::b : conduits::NextSide::a;
    }
};

}

#endif  // __HTTPPROTOCOL_CONDUIT__HPP__
