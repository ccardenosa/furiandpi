#ifndef __IPPROTOCOL_CONDUIT__HPP__
#define __IPPROTOCOL_CONDUIT__HPP__

#include "Message.hpp"
#include "ConduitFwd.hpp"

namespace furian_dpi {

class IPProtocol
{
public:

    constexpr auto accept(auto&& msg)
    {
        auto& emsg = msg.get();
        emsg.append( "IPProtocol" );
        return std::pair{ (emsg.isUpLink() ? conduits::NextSide::b : conduits::NextSide::a), &msg };
    }
};

}

#endif  // __IPPROTOCOL_CONDUIT__HPP__
