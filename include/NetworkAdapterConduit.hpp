#ifndef __NETWORK_ADAPTER_CONDUIT__HPP__
#define __NETWORK_ADAPTER_CONDUIT__HPP__

#include "Message.hpp"

namespace furian_dpi {

class NetworkAdapter
{
public:

    constexpr auto accept(auto&& msg)
    {
        auto& emsg = msg.get();
        emsg.append( "NetworkAdapter" );
        return emsg.isUpLink() ? conduits::NextSide::a : conduits::NextSide::done;
    }
};

}

#endif  // __NETWORK_ADAPTER_CONDUIT__HPP__
