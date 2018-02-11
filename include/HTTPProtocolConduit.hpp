#ifndef __HTTPPROTOCOL_CONDUIT__HPP__
#define __HTTPPROTOCOL_CONDUIT__HPP__

#include "Message.hpp"
#include "ConduitFwd.hpp"

namespace furian_dpi {

class HTTPProtocol
{
public:

    constexpr auto accept(auto&& msg)
    {
        auto& emsg = msg.get();
        emsg.append( "HTTPProtocol" );
        return std::pair{ (emsg.isUpLink() ? conduits::NextSide::b : conduits::NextSide::a), &msg };
    }
};

}

#endif  // __HTTPPROTOCOL_CONDUIT__HPP__
